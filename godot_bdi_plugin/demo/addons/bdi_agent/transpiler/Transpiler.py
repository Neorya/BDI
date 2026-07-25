"""
@file Transpiler.py
@brief Pipeline di traspilazione da sorgenti AgentSpeak (.asl) a codice C++ nativo per Godot e Standalone.

Questo script rappresenta il cuore del traspilatore Python. Utilizza la libreria Lark per analizzare 
la grammatica di AgentSpeak, trasformare il codice sorgente .asl in un albero sintattico (AST) 
ed infine generare il codice C++ corrispondente mediante i template Jinja2.
"""

import os
import sys

# Assicura che la directory corrente del traspilatore sia inclusa 
# nel percorso di ricerca dei moduli sys.path per poter importare le dipendenze
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from jinja2 import Template
from lark import Lark, Transformer

from Cpp_template import cpp_main_template, cpp_plan_template_logic, gd_agent_template, gd_register_template
from Grammar import agentspeak_grammar
from AgentSpeakToData import AgentSpeakToData


def normalize_logic_expr(expr):
    """
    @brief Converte i letterali usati come condizioni booleane in controlli espliciti sulle credenze (`belief_check`).
    
    Naviga l'albero delle espressioni logiche e trasforma ogni letterale in un nodo di tipo 
    belief_check, gestendo ricorsivamente le congiunzioni (AND), disgiunzioni (OR) e negazioni (NOT).
    @param expr L'espressione logica da normalizzare.
    @return L'espressione logica normalizzata.
    """
    # Se l'espressione non è un dizionario (es. booleano primario), la restituisce così com'è
    if not isinstance(expr, dict):
        return expr

    t = expr.get("type")
    
    # Se il nodo è un letterale, lo converte in un controllo esplicito di credenza (belief_check)
    if t == "literal":
        return {"type": "belief_check", **{k: v for k, v in expr.items() if k != "type"}}
        
    # Se il nodo è un operatore logico AND oppure OR, normalizza ricorsivamente i rami sinistro e destro
    if t in ("logical_and", "logical_or"):
        expr["left"]  = normalize_logic_expr(expr["left"])
        expr["right"] = normalize_logic_expr(expr["right"])
    elif t == "logical_not":
        # Se è una negazione logica, normalizza il sotto-obiettivo contenuto
        expr["expr"] = normalize_logic_expr(expr["expr"])
    return expr


def link_logic_nodes(expr, parent_and=None):
    """
    @brief Aggiunge il riferimento al nodo padre per gestire correttamente il backtracking.
    
    Collega ricorsivamente i nodi dell'albero delle espressioni logiche salvando il riferimento 
    al nodo padre AND, consentendo l'esecuzione corretta della valutazione dei contesti C++.
    @param expr L'espressione logica corrente.
    @param parent_and Riferimento al nodo `logical_and` padre, se presente.
    """
    # Se l'espressione non è un dizionario, interrompe la navigazione
    if not isinstance(expr, dict):
        return

    # Inserisce il riferimento al nodo padre AND
    expr["_parent_and"] = parent_and

    # Se il nodo corrente è un AND, collega i figli sinistro e destro
    if expr["type"] == "logical_and":
        link_logic_nodes(expr["left"],  expr)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_or":
        # Se è un OR, passa il padre AND a entrambi i rami
        link_logic_nodes(expr["left"],  parent_and)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_not":
        # Per la negazione logica, isola il contesto del sotto-nodo
        link_logic_nodes(expr["expr"], None)


def compile_mas(file_paths, output_dir="generated_cpp_file", mode="standalone"):
    """
    @brief Compila i file sorgenti AgentSpeak (.asl) generandone l'implementazione C++.
    
    Esegue il parsing dei file .asl tramite Lark, estrae fatti, regole e piani di ciascun agente, 
    normalizza i contesti logici e renderizza i sorgenti C++ e le intestazioni per Godot.
    @param file_paths Lista dei percorsi dei file `.asl` da compilare.
    @param output_dir Cartella di destinazione per i file C++ generati (default: "generated_cpp_file").
    @param mode Modalità di output ("standalone" oppure "godot").
    """
    # Inizializza il parser Lark LALR con la grammatica AgentSpeak ed il transformer C++
    parser      = Lark(agentspeak_grammar, parser="lalr")
    transformer = AgentSpeakToData()
    agents      = []

    # Cicla su tutti i percorsi dei file .asl passati come argomento
    for path in file_paths:

        # Verifica che il file .asl esista sul disco
        if not os.path.exists(path):
            print(f"[ERROR] File non trovato: {path}")
            continue

        # Estrae il nome dell'agente rimuovendo l'estensione dal file
        agent_name = os.path.splitext(os.path.basename(path))[0]
        with open(path, "r", encoding="utf-8") as f:
            asl_code = f.read()

        # Esegue il parsing ed il trasformatore sintattico per produrre l'AST dei dati dell'agente
        extracted = transformer.transform(parser.parse(asl_code))

        # Normalizza le espressioni logiche nei contesti di tutti i piani trovati
        for node in extracted:
            if node["type"] == "plan" and node["context"]["type"] != "true":
                node["context"] = normalize_logic_expr(node["context"])
                link_logic_nodes(node["context"])

        # Funzione helper interna per appiattire la struttura del corpo delle regole logiche di Horn
        def flatten_rule_body(body_node):
            if not isinstance(body_node, dict): return []
            if body_node.get("type") == "logical_and":
                return flatten_rule_body(body_node["left"]) + flatten_rule_body(body_node["right"])
            elif body_node.get("type") == "belief_check":
                lit = body_node.get("literal", body_node)
                return [{"type": "literal", "functor": lit.get("functor", ""), "args": lit.get("args", []), "annotations": lit.get("annotations", [])}]
            elif body_node.get("type") == "literal":
                return [body_node]
            elif body_node.get("type") == "logical_not":
                inner = body_node["expr"]
                if inner.get("type") == "belief_check":
                    inner = inner.get("literal", inner)
                inner_lit = {"type": "literal", "functor": inner.get("functor", ""), "args": inner.get("args", []), "annotations": inner.get("annotations", [])}
                return [{"type": "literal", "functor": "~not~", "args": [inner_lit], "annotations": []}]
            return []

        rules = []
        beliefs = []
        
        # Separa i fatti semplici dalle regole di Horn con condizioni nel contesto
        for d in extracted:
            if d["type"] == "belief":
                if d.get("context") is not None:
                    # Se ha un contesto, si tratta di una regola di Horn
                    head = {
                        "functor": d["functor"],
                        "args": d["args"],
                        "annotations": d["annotations"]
                    }
                    flat_body = flatten_rule_body(d["context"])
                    rules.append({"head": head, "body": flat_body})
                else:
                    # Altrimenti si tratta di un fatto semplice (credenza inziale)
                    beliefs.append(d)

        # Salva l'agente processato ed i relativi piani, fatti e regole
        agents.append({
            "name":    agent_name,
            "plans":   [d for d in extracted if d["type"] == "plan"],
            "beliefs": beliefs,
            "rules":   rules,
        })

    # Crea la directory di output se non esiste già
    os.makedirs(output_dir, exist_ok=True)

    # Inizializza il template Jinja2 per la logica dei piani C++
    plan_tpl = Template(cpp_plan_template_logic)

    # Genera il file generated_agent_plans.cpp contenente le funzioni dei piani compilati
    with open(os.path.join(output_dir, "generated_agent_plans.cpp"), "w", encoding="utf-8") as f:
        if mode == "godot":
            f.write('#include <iostream>\n#include "../../TRANSPILER/CPP_LIB/bdi_core.hpp"\n\n')
        else:
            f.write('#include <iostream>\n#include "../CPP_LIB/bdi_core.hpp"\n\n')
        for agent in agents:
            for i, plan in enumerate(agent["plans"]):
                f.write(plan_tpl.render(plan_id=f"{agent['name']}_{i}", data=plan))
                f.write("\n\n")

    # Genera le intestazioni per l'integrazione con Godot oppure il main.cpp standalone
    if mode == "godot":
        with open(os.path.join(output_dir, "generated_agent_setup.hpp"), "w", encoding="utf-8") as f:
            f.write(Template(gd_agent_template).render(agents=agents))
        with open(os.path.join(output_dir, "generated_bdi_register.hpp"), "w", encoding="utf-8") as f:
            f.write(Template(gd_register_template).render(agents=agents))
    else:
        with open(os.path.join(output_dir, "main.cpp"), "w", encoding="utf-8") as f:
            f.write(Template(cpp_main_template).render(agents=agents))

    print(f"[TRANSPILER] Generazione completata in '{output_dir}' ({len(agents)} agenti, mode={mode}).")


if __name__ == "__main__":
    # Gestione degli argomenti da riga di comando quando lo script viene eseguito direttamente
    if len(sys.argv) < 2:
        print("Utilizzo: python3 Transpiler.py [--godot] <file1.asl> [file2.asl ...]")
    else:
        args = sys.argv[1:]
        mode = "standalone"
        output_dir = "generated_cpp_file"
        
        # Se viene passato la flag --godot, imposta la modalità ed la cartella target del plugin Godot
        if "--godot" in args:
            mode = "godot"
            args.remove("--godot")
            addon_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
            target_gen = os.path.join(addon_dir, "generated")
            if os.path.exists(addon_dir) and (os.path.basename(addon_dir) == "bdi_agent" or os.path.exists(target_gen)):
                output_dir = target_gen
            else:
                output_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "godot_bdi_plugin", "generated")
        
        # Avvia la compilazione dei file AgentSpeak passati
        compile_mas(args, output_dir=output_dir, mode=mode)
