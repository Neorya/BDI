#ifndef BDI_RESOLUTION_HPP
#define BDI_RESOLUTION_HPP

#include "../types/Types.hpp"
#include <vector>
#include <string>
#include <functional>

/**
 * @namespace bdi
 * @brief Namespace per il framework Belief-Desire-Intention.
 */
namespace bdi {

/**
 * @struct Clause
 * @brief Rappresenta una regola o un fatto nel database di risoluzione Prolog.
 * * Una clausola è la forma logica `Testa :- Corpo`. 
 * Se il corpo è vuoto (nessuna condizione), la clausola rappresenta un **fatto** sempre vero.
 * Se il corpo contiene dei letterali, rappresenta una **regola**: la Testa è vera se e solo se 
 * tutti i letterali nel Corpo possono essere dimostrati.
 */
struct Clause {
    // La testa della clausola
    // head === functor (args) [annots]
    Literal head;   

    // Il corpo della clausola, lista di letterali congiunti
    // che devono essere tutti veri affinchè anche la clausola 
    // in testa sia vera
    std::vector<Literal> body;    

    /**
     * @brief Costruttore della struttura Clause.
     * @param h Il letterale di testa.
     * @param b Il vettore di letterali che compongono il corpo, 
     *          se vuoto la clausola è un fatto ed è sempre vera.
     */
    Clause(Literal h, std::vector<Literal> b = {});
};

/**
 * @class ResolutionEngine
 * @brief Motore di risoluzione logica Prolog-style.
 * Le clausole di horn sono clausole che hanno al massimo un letterale positivo:
 * Forma standard: A ^ B ^ C  
 * Forma implicita (quella usata in prolog): A v B v C -> F  
 * * Implementa un sistema di dimostrazione automatica dei teoremi tramite DFS (Depth-First Search) 
 * e unificazione. Utilizza il meccanismo di *Standardize Apart* per rinominare 
 * le variabili a ogni istanziazione di una regola, prevenendo collisioni.
 */
class ResolutionEngine {
private:
    /**
     * @brief Applica il meccanismo di 'Standardize Apart' a una clausola.
     * * Rinomina tutte le variabili della clausola usando un suffisso univoco 
     * per evitare collisioni di nomi durante l'unificazione.
     * @param clause La clausola originale da normalizzare.
     * @return Una nuova Clause con le variabili rinominate in modo univoco.
     */
    Clause standardize_apart(const Clause& clause);

    // Database delle clausole: contiene le regole logiche e i fatti. 
    // Corrisponde all'insieme di assiomi del sistema. 
    std::vector<Clause> database;
    
    /**
     * @brief Risolve ricorsivamente una lista di obiettivi tramite Depth-First Search e backtracking.
     * @param goals Il vettore degli obiettivi (subgoal) rimasti da dimostrare.
     * @param uf L'ambiente di sostituzione corrente (Union-Find) per il binding delle variabili.
     * @return true se tutti gli obiettivi sono dimostrati con successo, false altrimenti.
     */
    bool resolve_dfs(std::vector<Literal> goals, Substitution& uf);

    int variable_suffix_counter;

    // Callback opzionale per interrogare i fatti esterni (es. dalla BeliefBase)
    std::function<std::vector<Substitution>(const Literal&, const Substitution&)> fact_query_cb;
public:
    /**
     * @brief Costruttore di default del motore di risoluzione.
     */
    ResolutionEngine();

    /**
     * @brief Costruttore alternativo che permette di inizializzare 
     *  il motore di risoluzione con un insieme di regole e fatti predefiniti.
    */
    ResolutionEngine(std::vector<Clause> base): database(base) {}

    /**
     * @brief Carica una nuova regola o un fatto nel database di risoluzione.
     * @param clause L'oggetto Clause da inserire (fatto o regola).
     */
    void add_clause(Clause clause);

    /**
     * @brief Interroga il sistema per dimostrare un goal logico iniziale.
     * * Il motore cercherà nel database una clausola la cui testa unifica con la query.
     * Se la clausola è una regola, proverà ricorsivamente a risolvere tutti i subgoal
     * presenti nel corpo della regola (DFS). Gestisce il backtracking in caso di vicoli ciechi.
     * * @param query Il letterale da dimostrare (es. `nonno(X, "andrea")`).
     * @param uf Struttura `UnionFind` passata per riferimento che conterrà i binding finali in caso di successo.
     * @return true se il goal può essere dimostrato, false altrimenti.
     */
    bool query(const Literal& query, Substitution& uf);

    /**
     * @brief Imposta la callback per l'interrogazione dei fatti esterni.
     */
    void set_fact_query_cb(std::function<std::vector<Substitution>(const Literal&, const Substitution&)> cb) {
        fact_query_cb = std::move(cb);
    }
};

/**
 * @brief Rinomina ricorsivamente le variabili all'interno di un termine logico.
 * @param t Il termine di partenza da analizzare e rinominare.
 * @param suffix Il valore numerico da appendere come suffisso alle variabili trovate.
 * @return Un nuovo Term con le variabili modificate.
 */
Term rename_term_vars(const Term& t, int suffix);

/**
 * @brief Rinomina le variabili all'interno di un letterale (argomenti ed annotazioni).
 * @param lit Il letterale di partenza.
 * @param suffix Il valore numerico da appendere come suffisso alle variabili trovate.
 * @return Un nuovo Literal con le variabili modificate.
 */
Literal rename_literal_vars(const Literal& lit, int suffix);

/**
 * @brief Implementazione inline del costruttore di Clause.
 */
inline Clause::Clause(Literal h, std::vector<Literal> b) 
    : head(std::move(h)), body(std::move(b)) {}

/**
 * @brief Implementazione inline di rename_term_vars.
 */
inline Term rename_term_vars(const Term& t, int suffix) {
    // Se il termine t è una variabile allora viene rinominata aggiungendo un suffisso
    if (t.is_variable()) {
        return Term::create_variable(t.get_name() + "_" + std::to_string(suffix));
    }
    // Se il termine t è una lista, allora viene rinominata aggiungendo un suffisso ad ogni elemento
    if (t.is_list()) {
        // Viene creata una nuova lista di termini
        std::vector<Term> new_list;
        // Viene riservata memoria per la nuova lista per ottimizzare l'allocazione
        new_list.reserve(t.get_list().size());
        // Per ogni elemento della lista viene richiamata la funzione ricorsivamente
        for (const auto& item : t.get_list()) {
            new_list.push_back(rename_term_vars(item, suffix));
        }
        // Viene restituito un nuovo termine lista con le variabili rinominate
        return Term::create_list(new_list);
    }
    // Se il termine t è un termine composto, allora viene rinominata aggiungendo un suffisso ad ogni argomento
    if (t.is_compound()) {
        // Cast o conversione in vista Letterale del termine composto
        const auto& lit = t.as_literal();
        // Vettore di supporto per memorizzare i nuovi argomenti del termine composto
        std::vector<Term> new_args;
        new_args.reserve(lit.args.size());
        // Rinomina ricorsiva di ciascun argomento logico
        for (const auto& arg : lit.args) {
            new_args.push_back(rename_term_vars(arg, suffix));
        }
        // Vettore di supporto per memorizzare le nuove annotazioni tipiche degli agenti BDI
        std::vector<Term> new_anns;
        new_anns.reserve(lit.annotations.size());
        // Rinomina ricorsiva di ciascuna annotazione logica
        for (const auto& ann : lit.annotations) {
            new_anns.push_back(rename_term_vars(ann, suffix));
        }
        // Restituisce un nuovo termine composto assemblato con i nuovi argomenti e annotazioni
        return Term(Literal(lit.functor, new_args, new_anns));
    }
    // Stringhe e Numeri rimangono invariati (costanti atomiche)
    return t; 
}

/**
 * @brief Implementazione inline di rename_literal_vars.
 */
inline Literal rename_literal_vars(const Literal& lit, int suffix) {
    // Vettore per i nuovi argomenti del letterale
    std::vector<Term> new_args;
    new_args.reserve(lit.args.size());
    // Scansione e rinomina di tutti gli argomenti del letterale
    for (const auto& arg : lit.args) {
        new_args.push_back(rename_term_vars(arg, suffix));
    }
    // Vettore per le nuove annotazioni del letterale
    std::vector<Term> new_anns;
    new_anns.reserve(lit.annotations.size());
    // Scansione e rinomina di tutte le annotazioni del letterale
    for (const auto& ann : lit.annotations) {
        new_anns.push_back(rename_term_vars(ann, suffix));
    }
    // Restituisce il nuovo oggetto Literal finale
    return Literal(lit.functor, new_args, new_anns);
}

/**
 * @brief Costruttore della classe ResolutionEngine, inizializza il contatore dei suffissi a 0.
 */
inline ResolutionEngine::ResolutionEngine() : variable_suffix_counter(0) {}

/**
 * @brief Implementazione inline di standardize_apart per isolare lo scope delle variabili delle regole.
 */
inline Clause ResolutionEngine::standardize_apart(const Clause& clause) {
    // Incrementa il contatore per ottenere un ID di scope unico per questa istanziazione
    int suffix = ++variable_suffix_counter;
    // Rinomina la testa della clausola
    Literal new_head = rename_literal_vars(clause.head, suffix);
    // Alloca lo spazio per memorizzare il nuovo corpo della clausola normalizzata
    std::vector<Literal> new_body;
    new_body.reserve(clause.body.size());
    // Itera su ogni letterale del corpo per rinominarne le variabili internamente
    for (const auto& body_lit : clause.body) {
        new_body.push_back(rename_literal_vars(body_lit, suffix));
    }
    // Ritorna la nuova clausola completamente isolata dal punto di vista dello scope
    return Clause(new_head, new_body);
}

/**
 * @brief Core del motore: risoluzione SLD basata su DFS e backtracking.
 */
inline bool ResolutionEngine::resolve_dfs(std::vector<Literal> goals, Substitution& uf) {
    // Caso base: se non ci sono più obiettivi da dimostrare, la dimostrazione ha avuto successo
    if (goals.empty()) return true; 
    
    // Estrae il primo obiettivo correntemente in cima alla coda (strategia Prolog standard)
    Literal current_goal = goals.front();

    // Separa i restanti obiettivi da valutare successivamente in caso di successo
    std::vector<Literal> remaining_goals(goals.begin() + 1, goals.end());

    // Gestione nativa del Negation as Failure (NOT logico)
    if (current_goal.functor == "~not~" && !current_goal.args.empty()) {
        Literal inner_goal("", {});
        if (current_goal.args[0].is_compound()) {
            inner_goal = current_goal.args[0].as_literal();
        } else if (current_goal.args[0].is_string()) {
            inner_goal = Literal(current_goal.args[0].as_string(), {});
        } else {
            return false; // Errore di tipo
        }
        
        Substitution temp_uf = uf; // Esegue la sub-query in un ambiente isolato
        std::vector<Literal> inner_goals = { inner_goal };
        
        if (resolve_dfs(inner_goals, temp_uf)) {
            // Se l'obiettivo interno ha successo, il NOT fallisce
            return false;
        } else {
            // Se l'obiettivo interno fallisce, il NOT ha successo.
            // Si procede con i restanti goal mantenendo l'ambiente di sostituzione inalterato
            return resolve_dfs(remaining_goals, uf);
        }
    }

    // 1. Cerca una corrispondenza nei fatti esterni (es. BeliefBase) tramite la callback
    if (fact_query_cb) {
        std::vector<Substitution> fact_solutions = fact_query_cb(current_goal, uf);
        for (const auto& fact_subst : fact_solutions) {
            Substitution next_uf = fact_subst;
            // Se il fatto unifica, procedi con i restanti goal usando l'ambiente aggiornato
            if (resolve_dfs(remaining_goals, next_uf)) {
                uf = std::move(next_uf);
                return true;
            }
        }
    }

    // 2. Cerca una corrispondenza provando a scorrere ogni clausola (regola) presente nel database
    for (const auto& clause : database) {
        // Esegue una copia locale dello stato delle sostituzioni (ambiente di unificazione corrente)
        Substitution uf_copy = uf;

        // Applica lo standardize_apart per istanziare la regola corrente con variabili fresche
        Clause fresh_clause = standardize_apart(clause);

        // Tenta l'unificazione tra l'obiettivo corrente e la testa della clausola fresca
        if (current_goal.unify_with(fresh_clause.head, uf_copy)) {
            // Se l'unificazione riesce, i sotto-obiettivi del corpo della regola diventano i nuovi goal primari
            std::vector<Literal> next_goals = fresh_clause.body;
            // Accoda i vecchi obiettivi rimanenti subito dopo i nuovi sotto-obiettivi (strategia DFS)
            next_goals.insert(next_goals.end(), remaining_goals.begin(), remaining_goals.end());

            // Chiamata ricorsiva per tentare di risolvere la nuova lista combinata di obiettivi
            if (resolve_dfs(next_goals, uf_copy)) {
                // Se la sotto-catena ha successo, consolida e propaga le unificazioni trovate all'esterno
                uf = std::move(uf_copy);
                return true;
            }
        }
        // Se l'unificazione o i sotto-obiettivi falliscono, il ciclo prosegue (Backtracking implicito)
    }
    // Se nessuna clausola nel database riesce a soddisfare l'obiettivo, ritorna fallimento
    return false;
}

/**
 * @brief Inserisce una clausola (fatto o regola) alla fine del database del motore.
 */
inline void ResolutionEngine::add_clause(Clause clause) {
    database.push_back(std::move(clause));
}

/**
 * @brief Avvia il processo di dimostrazione logica a partire da un singolo letterale di query.
 */
inline bool ResolutionEngine::query(const Literal& query_lit, Substitution& uf) {
    // Converte la singola query nel vettore iniziale contenente l'unico goal di partenza
    std::vector<Literal> goals = { query_lit };
    // Avvia l'algoritmo DFS ricorsivo
    return resolve_dfs(goals, uf);
}

} 

#endif 