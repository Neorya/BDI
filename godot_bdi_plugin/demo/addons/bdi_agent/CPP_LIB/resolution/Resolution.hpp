#ifndef BDI_RESOLUTION_HPP
#define BDI_RESOLUTION_HPP

#include "../types/Types.hpp"
#include <vector>
#include <string>
#include <functional>

/**
 * @namespace bdi
 * @brief Namespace che racchiude tutte le classi e strutture del framework BDI.
 */
namespace bdi {

/**
 * @struct Clause
 * @brief Rappresenta una clausola logica (fatto o regola di Horn) nel motore Prolog.
 * 
 * Una clausola esprime una relazione logica nella forma: `Testa :- Corpo`. 
 * Se il corpo è vuoto (nessun antecedente), la clausola rappresenta un **fatto** sempre vero. 
 * Se il corpo contiene dei letterali, rappresenta una **regola**: la Testa è considerata 
 * vera solo se tutti i letterali contenuti nel Corpo vengono dimostrati con successo.
 * head :- body
 */
struct Clause {
    
    /** 
     * @var head
     * @brief La testa della clausola logica (es. "sporco(cucina)" oppure "pulisci(X)")
     * È composta da un letterale avente funtore, argomenti ed eventuali annotazioni
     */
    Literal head;   

    /** 
     * @var body
     * @brief Il corpo della clausola, ovvero la lista di letterali messi in congiunzione (AND) 
     * che devono essere tutti verificati affinché la testa sia considerata valida
     */
    std::vector<Literal> body;    

    /**
     * @brief Costruttore della struttura Clause.
     * @param h Il letterale di testa della clausola.
     * @param b Il vettore dei letterali che formano il corpo (se omesso, la clausola è un fatto).
     */
    Clause(Literal h, std::vector<Literal> b = {});
};

/**
 * @class ResolutionEngine
 * @brief Motore di risoluzione logica Prolog-style basato sull'algoritmo SLD con backtracking.
 * 
 * Questa classe rappresenta il motore inferenziale dell'agente. Riceve in ingresso clausole 
 * e regole di Horn, e permette di eseguire query logiche. Implementa la risoluzione SLD 
 * (Selective Linear Definite clause resolution) in modo iterativo per garantire alte prestazioni, 
 * gestendo il backtracking mediante uno stack di punti di scelta (ChoicePoint) e rinominando 
 * le variabili a ogni istanziazione per isolare gli scope (Standardize Apart).
 */
class ResolutionEngine {
public:
    /**
     * @struct ChoicePoint
     * @brief Memorizza uno stato di scelta alternativo nello stack di backtracking.
     * 
     * Quando il motore trova più regole o fatti unificabili con un obiettivo, ne sceglie 
     * uno ed inserisce un ChoicePoint nello stack per memorizzare dove riprendere 
     * la ricerca nel caso in cui il ramo corrente dovesse fallire.
     */
    struct ChoicePoint {
        /** 
         * @var next_clause_idx
         * @brief L'indice della prossima clausola del database da esaminare se si fa backtracking
        */
        size_t next_clause_idx;    
        
        /** 
         * @var goals
         * @brief La lista degli obiettivi rimasti da dimostrare a questo punto di scelta
        */
        std::vector<Literal> goals; 
        
        /** 
         * @var subst
         * @brief Lo stato delle sostituzioni e dei legami delle variabili in questo momento
        */
        Substitution subst;        
    };

private:
    /**
     * @brief Applica la trasformazione Standardize Apart ad una clausola logica.
     * Per evitare collisioni di nome tra variabili con lo stesso nome presenti in regole 
     * diverse (es. la variabile 'X' nella Regola 1 e la variabile 'X' nella Regola 2), 
     * questa funzione crea una copia della clausola rinominando tutte le variabili 
     * con un suffisso numerico univoco e progressivo.
     * @param clause La clausola originale da normalizzare.
     * @return Una nuova clausola con le variabili rinfrescate e collegate a uno scope univoco.
     */
    Clause standardize_apart(const Clause& clause);

    /** 
     * @var database
     * @brief Vettore contenente il database di tutte le clausole (regole e fatti) caricate nel motore
    */
    std::vector<Clause> database;
    
    /**
     * @brief Risolve in modo iterativo la lista degli obiettivi correnti tramite backtracking.
     * 
     * È il cuore algoritmico del motore inferenziale. Prende un elenco di obiettivi e tenta 
     * di dimostrarli uno ad uno. Se un obiettivo fallisce, recupera l'ultimo ChoicePoint 
     * dallo stack e riprende la ricerca da una regola alternativa (backtracking).
     * @param goals Il vettore degli obiettivi da dimostrare.
     * @param uf L'ambiente delle sostituzioni (UnionFind) aggiornato in caso di successo.
     * @return true se tutti gli obiettivi sono stati dimostrati, false altrimenti.
     */
    bool resolve_dfs(std::vector<Literal> goals, Substitution& uf);

    /** 
     * @var variable_suffix_counter
     * @brief Contatore progressivo utilizzato per generare suffissi univoci per le variabili
    */
    int variable_suffix_counter;

    /** 
     * @var fact_query_cb
     * @brief Callback opzionale usata per interrogare direttamente i fatti memorizzati nella BeliefBase dell'agente
    */
    std::function<std::vector<Substitution>(const Literal&, const Substitution&)> fact_query_cb;

public:
    /**
     * @brief Costruttore di default della classe ResolutionEngine.
     * Inizializza il contatore delle variabili a zero.
     */
    ResolutionEngine();

    /**
     * @brief Costruttore alternativo per inizializzare il motore con un database di clausole preesistente.
     * @param base Vettore di clausole iniziali da caricare nel database.
    */
    ResolutionEngine(std::vector<Clause> base): database(base) {}

    /**
     * @brief Inserisce una nuova regola o fatto nel database di risoluzione.
     * @param clause La clausola da aggiungere.
     */
    void add_clause(Clause clause);

    /**
     * @brief Esegue una interrogazione logica (query) per dimostrare un obiettivo iniziale.
     * 
     * Inserisce il letterale di query come primo obiettivo ed avvia l'algoritmo di risoluzione SLD.
     * @param query Il letterale che rappresenta l'ipotesi o l'obiettivo da dimostrare.
     * @param uf Struttura passato per riferimento che conterrà le sostituzioni finali delle variabili.
     * @return true se l'obiettivo è stato dimostrato con successo, false altrimenti.
     */
    bool query(const Literal& query, Substitution& uf);

    /**
     * @brief Imposta la callback di collegamento con la BeliefBase per la risoluzione dei fatti.
     * @param cb La funzione callback da registrare.
     */
    void set_fact_query_cb(std::function<std::vector<Substitution>(const Literal&, const Substitution&)> cb) {
        fact_query_cb = std::move(cb);
    }
};

/**
 * @brief Rinomina le variabili all'interno di un termine logico aggiungendo un suffisso.
 * 
 * Naviga la struttura del termine (sia esso semplice, lista o composto) e sostituisce 
 * ogni variabile trovata con una nuova variabile avente il nome modificato.
 * @param t Il termine logico da analizzare.
 * @param suffix Il valore numerico univoco da appendere al nome delle variabili.
 * @return Un nuovo Term con le variabili rinominate.
 */
Term rename_term_vars(const Term& t, int suffix);

/**
 * @brief Rinomina le variabili presenti negli argomenti e nelle annotazioni di un letterale.
 * @param lit Il letterale di partenza.
 * @param suffix Il valore numerico univoco da appendere al nome delle variabili.
 * @return Un nuovo Literal con le variabili rinominate.
 */
Literal rename_literal_vars(const Literal& lit, int suffix);

/**
 * @brief Implementazione inline del costruttore della struttura Clause.
 * @param h Head della clausola.
 * @param b Body della clausola.
 */
inline Clause::Clause(Literal h, std::vector<Literal> b) 
    : head(std::move(h)), body(std::move(b)) {}

/**
 * @brief Implementazione inline della funzione ricorsiva rename_term_vars.
 * @param t Termine da rinominare.
 * @param suffix Suffisso da aggiungere al nome delle variabili.
 * @return Termine rinominato.
 */
inline Term rename_term_vars(const Term& t, int suffix) {
    
    // Se il termine t è una variabile (es. "X"), viene creata una nuova variabile 
    // il cui nome è la concatenazione del nome originale e del suffisso univoco (es. "X_1")
    if (t.is_variable()) {
        return Term::create_variable(t.get_name() + "_" + std::to_string(suffix));
    }
    
    // Se il termine t è una lista, viene creata una nuova lista ed ogni suo elemento 
    // viene rinominato invocando ricorsivamente la funzione rename_term_vars
    if (t.is_list()) {
        
        // Crea il contenitore per la nuova lista di termini
        std::vector<Term> new_list;
        
        // Riserva la memoria necessaria per evitare riallocazioni dinamiche durante l'inserimento
        new_list.reserve(t.get_list().size());
        
        // Scansiona tutti gli elementi della lista originale e rinomina le variabili contenute
        for (const auto& item : t.get_list()) {
            new_list.push_back(rename_term_vars(item, suffix));
        }
        
        // Restituisce il nuovo termine lista aggiornato
        return Term::create_list(new_list);
    }
    
    // Se il termine t è un termine composto (es. "funtore(X, Y)"), 
    // vengono rinominati sia tutti i suoi argomenti sia le sue eventuali annotazioni
    if (t.is_compound()) {
        
        // Estrae il letterale sottostante dal termine composto
        const auto& lit = t.as_literal();
        
        // Vettore di supporto per memorizzare i nuovi argomenti del termine composto
        std::vector<Term> new_args;
        new_args.reserve(lit.args.size());
        
        // Rinomina ricorsivamente ciascun argomento del letterale
        for (const auto& arg : lit.args) {
            new_args.push_back(rename_term_vars(arg, suffix));
        }
        
        // Vettore di supporto per memorizzare le nuove annotazioni logiche
        std::vector<Term> new_anns;
        new_anns.reserve(lit.annotations.size());
        
        // Rinomina ricorsivamente ciascuna annotazione del letterale
        for (const auto& ann : lit.annotations) {
            new_anns.push_back(rename_term_vars(ann, suffix));
        }
        
        // Ricostruisce e restituisce il termine composto aggiornato con i nuovi argomenti ed annotazioni
        return Term(Literal(lit.functor, new_args, new_anns));
    }
    
    // Se il termine è un valore atomico costante (come una stringa o un numero), 
    // non contiene variabili e viene restituito inalterato
    return t; 
}

/**
 * @brief Implementazione inline della funzione rename_literal_vars per i letterali.
 * @param lit Letterale da rinominare.
 * @param suffix Suffisso da aggiungere al nome delle variabili.
 * @return Literal rinominato.
 */
inline Literal rename_literal_vars(const Literal& lit, int suffix) {
    
    // Vettore per memorizzare i nuovi argomenti del letterale
    std::vector<Term> new_args;
    new_args.reserve(lit.args.size());
    
    // Itera su tutti gli argomenti del letterale e rinomina le variabili presenti
    for (const auto& arg : lit.args) {
        new_args.push_back(rename_term_vars(arg, suffix));
    }
    
    // Vettore per memorizzare le nuove annotazioni del letterale
    std::vector<Term> new_anns;
    new_anns.reserve(lit.annotations.size());
    
    // Itera su tutte le annotazioni del letterale e rinomina le variabili presenti
    for (const auto& ann : lit.annotations) {
        new_anns.push_back(rename_term_vars(ann, suffix));
    }
    
    // Restituisce l'oggetto Literal aggiornato con lo stesso funtore ma con argomenti ed annotazioni rinominati
    return Literal(lit.functor, new_args, new_anns);
}

/**
 * @brief Costruttore della classe ResolutionEngine, azzera il contatore del suffisso delle variabili.
 */
inline ResolutionEngine::ResolutionEngine() : variable_suffix_counter(0) {}

/**
 * @brief Implementazione inline di standardize_apart per l'isolamento dello scope delle variabili.
 * @param clause Clausola da standardizzare.
 * @return Clausola standardizzata.
 */
inline Clause ResolutionEngine::standardize_apart(const Clause& clause) {
    
    // Incrementa il contatore globale per generare un ID univoco per questo passo di risoluzione
    int suffix = ++variable_suffix_counter;
    
    // Rinomina tutte le variabili presenti nella testa della clausola
    Literal new_head = rename_literal_vars(clause.head, suffix);
    
    // Prepara il vettore per memorizzare il nuovo corpo della clausola
    std::vector<Literal> new_body;
    new_body.reserve(clause.body.size());
    
    // Rinomina le variabili di ogni singolo letterale presente nel corpo della clausola
    for (const auto& body_lit : clause.body) { 
        new_body.push_back(rename_literal_vars(body_lit, suffix)); 
    }
    
    // Restituisce la clausola clonata con tutte le variabili rinominate in modo univoco
    return Clause(new_head, new_body);
}

/**
 * @brief Algoritmo di risoluzione SLD iterativo con gestione dello stack di backtracking (ChoicePoints).
 */
inline bool ResolutionEngine::resolve_dfs(std::vector<Literal> initial_goals, Substitution& uf) {
    
    // Se la lista degli obiettivi iniziali passata è vuota, significa che non c'è nulla da dimostrare 
    // e la query ha successo immediatamente ritornando true
    if (initial_goals.empty()) return true;

    // Stack esplicito di punti di scelta (ChoicePoints) utilizzato per gestire il backtracking 
    // in modo iterativo senza rischiare di saturare il call-stack di sistema con la ricorsione
    std::vector<ChoicePoint> choice_stack;
    choice_stack.reserve(64);

    // Inizializza la lista degli obiettivi correnti ed imposta lo stato di sostituzione delle variabili
    std::vector<Literal> current_goals = std::move(initial_goals);
    Substitution current_subst = uf;
    size_t clause_start_idx = 0;

    // Ciclo principale di risoluzione logica
    while (true) {
        
        // Se la lista degli obiettivi da dimostrare è diventata vuota, 
        // significa che tutti i subgoal sono stati verificati con successo!
        // Vengono salvate le sostituzioni finali delle variabili e si ritorna true
        if (current_goals.empty()) {
            uf = std::move(current_subst);
            return true;
        }

        // Si estrae il primo obiettivo della lista da dimostrare (current_goal) 
        // e si salvano gli obiettivi rimanenti (remaining_goals) per i passi successivi
        Literal current_goal = current_goals.front();
        std::vector<Literal> remaining_goals(current_goals.begin() + 1, current_goals.end());

        // Gestione speciale della negazione per fallimento (NOT logico rappresentato come ~not~)
        if (current_goal.functor == "~not~" && !current_goal.args.empty()) {
            
            // Estrae il sotto-obiettivo annidato all'interno della negazione
            Literal inner_goal("", {});
            if (current_goal.args[0].is_compound()) {
                inner_goal = current_goal.args[0].as_literal();
            } else if (current_goal.args[0].is_string()) {
                inner_goal = Literal(current_goal.args[0].as_string(), {});
            }

            // Tenta di dimostrare in modo ricorsivo il sotto-obiettivo annidato
            Substitution temp_uf = current_subst;
            std::vector<Literal> inner_goals = { inner_goal };
            bool inner_success = resolve_dfs(inner_goals, temp_uf);

            // Se il sotto-obiettivo annidato ha avuto successo, allora il NOT logico FALLISCE 
            // Si esegue il backtracking ripristinando l'ultimo ChoicePoint dallo stack
            if (inner_success) {

                // se lo stack è vuoto, non c'è nulla da ripristinare e quindi il NOT logico fallisce
                // dato che non ci sono più opzioni da esplorare
                if (choice_stack.empty()) return false;

                // Ripristina l'ultimo punto di scelta salvato e continua la dimostrazione dei rimanenti obiettivi
                ChoicePoint cp = std::move(choice_stack.back());
                choice_stack.pop_back();
                current_goals = std::move(cp.goals);
                current_subst = std::move(cp.subst);
                clause_start_idx = cp.next_clause_idx;
                continue;
            } else {
                // Se il sotto-obiettivo annidato è fallito, allora il NOT logico HA SUCCESSO 
                // Si rimuove la negazione e si prosegue la dimostrazione dei rimanenti obiettivi
                current_goals = std::move(remaining_goals);
                clause_start_idx = 0;
                continue;
            }
        }

        // Variabile di stato per tracciare se l'obiettivo corrente ha trovato una regola unificabile
        bool matched = false;

        // Tenta prima di risolvere l'obiettivo interrogando i fatti della memoria (BeliefBase) tramite la callback
        // che serve principalmente per quando si hanno dei goal che dipendono da fatti che l'agente ha appreso
        if (clause_start_idx == 0 && fact_query_cb) {
            std::vector<Substitution> fact_solutions = fact_query_cb(current_goal, current_subst);
            if (!fact_solutions.empty()) {
                
                // Se la memoria restituisce più soluzioni valide per lo stesso fatto, 
                // si salvano le soluzioni alternative nello stack di ChoicePoint per il backtracking
                for (size_t k = 1; k < fact_solutions.size(); ++k) {
                    ChoicePoint cp;
                    cp.next_clause_idx = database.size();
                    cp.goals = current_goals;
                    cp.subst = fact_solutions[k];
                    choice_stack.push_back(std::move(cp));
                }
                
                // Applica la prima soluzione trovata, aggiorna gli obiettivi ed avanza al passo successivo
                current_subst = fact_solutions[0];
                current_goals = std::move(remaining_goals);
                clause_start_idx = 0;
                matched = true;
                continue;
            }
        }

        // Se non è un fatto puro della BeliefBase, cerca una corrispondenza tra le regole del database
        for (size_t i = clause_start_idx; i < database.size(); ++i) {
            Substitution uf_copy = current_subst;
            
            // Applica lo Standardize Apart per rinominare le variabili della regola ed evitare collisioni
            Clause fresh_clause = standardize_apart(database[i]);

            // Tenta di unificare l'obiettivo corrente con la testa della regola
            if (current_goal.unify_with(fresh_clause.head, uf_copy)) {
                
                // Se esistono altre regole nel database dopo questa che potrebbero unificare in seguito, 
                // salva un punto di scelta nello stack per poter fare backtracking se necessario
                if (i + 1 < database.size()) {
                    ChoicePoint cp;
                    cp.next_clause_idx = i + 1;
                    cp.goals = current_goals;
                    cp.subst = current_subst;
                    choice_stack.push_back(std::move(cp));
                }

                // Costruisce la nuova lista di obiettivi inserendo il corpo della regola prima degli obiettivi rimanenti
                std::vector<Literal> next_goals;
                next_goals.reserve(fresh_clause.body.size() + remaining_goals.size());
                next_goals.insert(next_goals.end(), fresh_clause.body.begin(), fresh_clause.body.end());
                next_goals.insert(next_goals.end(), remaining_goals.begin(), remaining_goals.end());

                // Aggiorna gli obiettivi correnti, la sostituzione ed azzera l'indice di partenza delle clausole
                current_goals = std::move(next_goals);
                current_subst = std::move(uf_copy);
                clause_start_idx = 0;
                matched = true;
                break;
            }
        }

        // Se l'obiettivo corrente non ha trovato alcuna corrispondenza e non è unificabile, si attiva il BACKTRACKING
        if (!matched) {
            
            // Se lo stack dei punti di scelta è vuoto, significa che sono state provate tutte le strade 
            // e l'obiettivo non è dimostrabile, quindi la query fallisce ritornando false
            if (choice_stack.empty()) {
                return false; 
            }
            
            // Ripristina l'ultimo punto di scelta salvato nello stack per provare una strada alternativa
            ChoicePoint cp = std::move(choice_stack.back());
            choice_stack.pop_back();

            // Aggiorna gli obiettivi correnti, la sostituzione ed azzera l'indice di partenza delle clausole
            // in modo da riprovare ad unificare con le clausole successive del database
            current_goals = std::move(cp.goals);
            current_subst = std::move(cp.subst);
            clause_start_idx = cp.next_clause_idx;
        }
    }
}

/**
 * @brief Inserisce una nuova clausola (fatto o regola) nel database del motore di risoluzione.
 * @param clause La clausola da aggiungere in fondo al vettore database.
 */
inline void ResolutionEngine::add_clause(Clause clause) {
    database.push_back(std::move(clause));
}

/**
 * @brief Inizia la dimostrazione logica di un singolo letterale di query.
 * @param query_lit Il letterale da dimostrare.
 * @param uf Struttura delle sostituzioni da riempire con i risultati in caso di successo.
 * @return true se il letterale è stato dimostrato, false altrimenti.
 */
inline bool ResolutionEngine::query(const Literal& query_lit, Substitution& uf) {
    
    // Converte la singola query in un vettore di obiettivi di partenza contenente il solo letterale
    std::vector<Literal> goals = { query_lit };
    
    // Esegue l'algoritmo di risoluzione SLD
    return resolve_dfs(goals, uf);
}

} // namespace bdi

#endif // BDI_RESOLUTION_HPP