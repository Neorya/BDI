"""
@file transpiler.py
@brief Pipeline AgentSpeak (.asl) → codice C++ via Lark + Jinja2.
"""

import os
import sys

# Assicura che la directory del transpiler sia nel percorso di ricerca dei moduli Python
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from jinja2 import Template
from lark import Lark, Transformer

from Cpp_template import cpp_main_template, cpp_plan_template_logic, gd_agent_template, gd_register_template
from Grammar import agentspeak_grammar
from AgentSpeakToData import AgentSpeakToData

def normalize_logic_expr(expr):
    """
    @brief Converte i letterali usati come condizioni booleane in controlli espliciti sulle credenze (`belief_check`).
    @param expr L'espressione logica da normalizzare.
    @return L'espressione logica normalizzata.
    """
    if not isinstance(expr, dict):
        return expr

    t = expr.get("type")
    if t == "literal":
        return {"type": "belief_check", **{k: v for k, v in expr.items() if k != "type"}}
    if t in ("logical_and", "logical_or"):
        expr["left"]  = normalize_logic_expr(expr["left"])
        expr["right"] = normalize_logic_expr(expr["right"])
    elif t == "logical_not":
        expr["expr"] = normalize_logic_expr(expr["expr"])
    return expr


def link_logic_nodes(expr, parent_and=None):
    """
    @brief Aggiunge il riferimento al nodo padre per gestire correttamente il backtracking.
    @param expr L'espressione logica corrente.
    @param parent_and Riferimento al nodo `logical_and` padre, se presente.
    """
    if not isinstance(expr, dict):
        return

    expr["_parent_and"] = parent_and

    if expr["type"] == "logical_and":
        link_logic_nodes(expr["left"],  expr)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_or":
        link_logic_nodes(expr["left"],  parent_and)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_not":
        link_logic_nodes(expr["expr"], None)


def compile_mas(file_paths, output_dir="generated_cpp_file", mode="standalone"):
    """
    @brief Compila i file sorgenti AgentSpeak in codice C++.
    @param file_paths Lista dei percorsi dei file `.asl` da compilare. Valore di default: []
    @param output_dir Cartella di destinazione per i file C++ generati. Valore di default: "generated_cpp_file"
    @param mode Modalità di output ("standalone" o "godot"). Valore di default: "standalone"
    """
    parser      = Lark(agentspeak_grammar, parser="lalr")
    transformer = AgentSpeakToData()
    agents      = []

    ## Cicla sui file da compilare path Percorso del file .asl
    for path in file_paths:

        ## Verificha che il file esista stampando un errore se non esiste
        if not os.path.exists(path):
            print(f"[ERROR] File non trovato: {path}")
            continue

        ## Estrae il nome dell'agente dal percorso del file
        agent_name = os.path.splitext(os.path.basename(path))[0]
        with open(path, "r", encoding="utf-8") as f:
            asl_code = f.read()

        ## Trasforma il codice sorgente in un Abstract Syntax Tree (AST)
        extracted = transformer.transform(parser.parse(asl_code))

        ## Normalizza le espressioni logiche e aggiunge i riferimenti ai nodi padre
        for node in extracted:
            if node["type"] == "plan" and node["context"]["type"] != "true":
                node["context"] = normalize_logic_expr(node["context"])
                link_logic_nodes(node["context"])

        # Funzione helper ricorsiva per appiattire (appiattimento/flattening) l'albero sintattico (AST) 
        # del corpo di una regola logica (es: "A & not B & C") in una lista lineare di singoli letterali.
        # Questo è necessario perché il motore di risoluzione C++ si aspetta una lista piatta di sotto-obiettivi.
        def flatten_rule_body(body_node):
            # Se il nodo non è un dizionario valido, ritorna una lista vuota
            if not isinstance(body_node, dict): return []
            
            # Divide ricorsivamente il ramo sinistro e destro ed unisce i risultati in una sola lista piatta
            if body_node.get("type") == "logical_and":
                return flatten_rule_body(body_node["left"]) + flatten_rule_body(body_node["right"])
            
            # Estrae l'oggetto letterale interno e lo restituisce normalizzato
            elif body_node.get("type") == "belief_check":
                lit = body_node.get("literal", body_node)
                return [{"type": "literal", "functor": lit.get("functor", ""), "args": lit.get("args", []), "annotations": lit.get("annotations", [])}]
            
            elif body_node.get("type") == "literal":
                return [body_node]
           
            # Estrae l'espressione negata ed incapsula il letterale risultante sotto un funtore speciale "~not~"
            # che segnala al motore C++ che la credenza deve essere assente/falsa affinché la regola sia valida
            elif body_node.get("type") == "logical_not":
                inner = body_node["expr"]
                # Gestisce l'eventuale presenza di un belief_check all'interno della negazione
                if inner.get("type") == "belief_check":
                    inner = inner.get("literal", inner)
                inner_lit = {"type": "literal", "functor": inner.get("functor", ""), "args": inner.get("args", []), "annotations": inner.get("annotations", [])}
                return [{"type": "literal", "functor": "~not~", "args": [inner_lit], "annotations": []}]
            
            return []

        # Liste per contenere separatamente le regole logiche (deduzioni) e i fatti semplici (credenze)
        rules = []
        beliefs = []
        for d in extracted:
            if d["type"] == "belief":
                # Se la credenza ha un "context" (condizioni collegate con :-), è una regola deduttiva
                if d.get("context") is not None:
                    # Estrae la testa della regola (il fatto dedotto)
                    head = {
                        "functor": d["functor"],
                        "args": d["args"],
                        "annotations": d["annotations"]
                    }
                    # Appiattisce le condizioni logiche nel corpo della regola
                    flat_body = flatten_rule_body(d["context"])
                    rules.append({"head": head, "body": flat_body})
                else:
                    # Se non ha un contesto logico, è una credenza di base semplice (un fatto certo iniziale)
                    beliefs.append(d)



        ## Aggiunge l'agente e tutti i suoi elementi estratti alla lista globale degli agenti da generare
        agents.append({
            "name":    agent_name,
            "plans":   [d for d in extracted if d["type"] == "plan"], # Filtra solo i piani (+!obiettivo <- ...)
            "beliefs": beliefs,
            "rules":   rules,
        })

    # Crea la cartella di output se non esiste (dove verranno salvati i file C++ generati)
    os.makedirs(output_dir, exist_ok=True)

    # Inizializza il template Jinja2 per la generazione del codice C++ dei piani
    plan_tpl = Template(cpp_plan_template_logic)

    # 1. GENERAZIONE DEL FILE: generated_agent_plans.cpp
    # Questo file conterrà l'implementazione C++ delle macchine a stati finiti di tutti i piani BDI di ogni agente
    with open(os.path.join(output_dir, "generated_agent_plans.cpp"), "w", encoding="utf-8") as f:
        # Include la libreria BDI CORE con il percorso corretto a seconda della modalità (Godot o Standalone)
        if mode == "godot":
            f.write('#include <iostream>\n#include "../../TRANSPILER/CPP_LIB/bdi_core.hpp"\n\n')
        else:
            f.write('#include <iostream>\n#include "../CPP_LIB/bdi_core.hpp"\n\n')
        # Renderizza ed scrive ogni piano di ciascun agente usando il template dei piani
        for agent in agents:
            for i, plan in enumerate(agent["plans"]):
                f.write(plan_tpl.render(plan_id=f"{agent['name']}_{i}", data=plan))
                f.write("\n\n")

    # 2. GENERAZIONE DEI FILE DI SETUP / REGISTRAZIONE
    if mode == "godot":
        # In modalità Godot, genera due header specifici:
        # - generated_agent_setup.hpp: per istanziare ed inizializzare le credenze e le regole dell'agente
        with open(os.path.join(output_dir, "generated_agent_setup.hpp"), "w", encoding="utf-8") as f:
            f.write(Template(gd_agent_template).render(agents=agents))
        # - generated_bdi_register.hpp: per registrare gli agenti disponibili nella GDExtension
        with open(os.path.join(output_dir, "generated_bdi_register.hpp"), "w", encoding="utf-8") as f:
            f.write(Template(gd_register_template).render(agents=agents))
    else:
        # In modalità Standalone (C++ nativo da terminale), genera direttamente un main.cpp di test
        with open(os.path.join(output_dir, "main.cpp"), "w", encoding="utf-8") as f:
            f.write(Template(cpp_main_template).render(agents=agents))

    print(f"[TRANSPILER] Generazione completata in '{output_dir}' ({len(agents)} agenti, mode={mode}).")


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Utilizzo: python3 Transpiler.py [--godot] <file1.asl> [file2.asl ...]")
    else:
        args = sys.argv[1:]
        mode = "standalone"
        output_dir = "generated_cpp_file"
        if "--godot" in args:
            mode = "godot"
            args.remove("--godot")
            # Posiziona i file generati nella cartella 'generated' dell'addon o del plugin
            addon_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
            target_gen = os.path.join(addon_dir, "generated")
            if os.path.exists(addon_dir) and (os.path.basename(addon_dir) == "bdi_agent" or os.path.exists(target_gen)):
                output_dir = target_gen
            else:
                output_dir = os.path.join(os.path.dirname(addon_dir), "godot_bdi_plugin", "generated")
        
        compile_mas(args, output_dir=output_dir, mode=mode)
