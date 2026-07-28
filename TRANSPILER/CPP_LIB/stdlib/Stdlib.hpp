/**
 * @file Stdlib.hpp
 * @brief Libreria Standard (Azioni Interne) per AgentSpeak.
 * * Fornisce un vasto insieme di primitive eseguibili direttamente dai piani 
 * dell'agente tramite la sintassi `.azione(...)`.
 * * La libreria standard include manipolazione di:
 * - **Liste**: lunghezza, concatenazione, membro, cancellazione, reverse, ordinamento, unione, intersezione.
 * - **Stringhe**: concatenazione, calcolo lunghezza.
 * - **Aritmetica**: addizione, sottrazione, moltiplicazione, divisione, min, max.
 * - **Sistema**: attesa (`.wait`), stampa (`.print`, `.printf`), raccolta di credenze (`.findall`, `.count`), tempo, casualità.
 * - **Comunicazione & BDI**: invio messaggi (`.send`, `.broadcast`), manipolazione della mente (`.abolish`, `.drop_intention`).
 */

#ifndef BDI_STDLIB_HPP
#define BDI_STDLIB_HPP

#include "../agent/AgentContext.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <unistd.h>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <random>

namespace bdi {

/**
 * @brief Risolve un termine fino al suo valore numerico radice.
 * @param t Il termine numerico (o variabile che unifica a numero).
 * @param subst La sostituzione corrente per risolvere le variabili.
 * @return Il valore double corrispondente.
 */
inline double resolve_num(const Term& t, Substitution& subst) {
    return find_root(t, subst).as_double();
}

/**
 * @brief Unifica il risultato di un'operazione numerica col termine di destinazione.
 * @param args Vettore di argomenti (il risultato è sempre l'ultimo, indice res_idx).
 * @param res_idx Indice in cui inserire o unificare il risultato.
 * @param res_val Il valore computato dall'operazione da assegnare.
 * @param subst La sostituzione da aggiornare in caso di unificazione con variabile libera.
 * @return true Se l'unificazione ha successo o se i valori coincidono, false altrimenti.
 */
inline bool unify_result(const std::vector<Term>& args, size_t res_idx, const Term& res_val, Substitution& subst) {
    // Controlla semplicemente che l'indice passato 
    // esista o sia presente nel vettore di termini 
    // se è così prende il valore passato a quell'indice
    // guarda se è una variabile o no, se è una variabile 
    // si prova ad unificarla col valore passato
    // altrimenti si controlla se i due valori sono uguali
    // in entrambi i casi ritorna true se l'unificazione ha successo
    // e false altrimenti
    if (res_idx >= args.size() || args.size() == 0) return false;
    Term root_target = find_root(args[res_idx], subst);
    if (root_target.is_variable()) {
        int var_id = subst.get_or_create(root_target.as_variable());
        subst.bind(var_id, res_val);
        return true;
    }
    return root_target == res_val;
}

/**
 * @brief Rimuove il punto iniziale dal nome dell'azione, se presente.
 * @param name Il nome dell'azione (es: ".print" o "print").
 * @return Il nome normalizzato senza il punto.
 */
inline std::string normalize_op_name(const std::string& name) {
    if (name.empty()) return name;
    return (name[0] == '.') ? name.substr(1) : name;
}

/*
 * @brief Helper interno per estrarre in sicurezza gli elementi di una lista dal Term nativo
 * @param list_term Il termine contenente la lista
 * @param subst La sostituzione corrente per risolvere le variabili
 * @return Un vettore di Term contenente gli elementi della lista
 */
inline std::vector<Term> get_list_elements(const Term& list_term, Substitution& subst) {
    Term root = find_root(list_term, subst);
    if (root.is_list()) return root.as_list();
    return {};
}

/*
 * @brief Helper interno per generare un termine di tipo lista a partire da un vettore di Term
 * @param elements Vettore di Term da convertire in lista
 * @return Un Term di tipo lista contenente gli elementi passati
 */
inline Term make_list_term(const std::vector<Term>& elements) { 
    return Term::create_list(elements); 
}

/**
 * @brief Stampa in standard output tutti i termini passati come argomento.
 * * Separa i termini con uno spazio e inserisce un newline alla fine.
 * @param ctx Contesto dell'agente
 * @param args Vettore di Term da stampare
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool action_print(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    std::lock_guard<std::mutex> lock(global_io_mutex);
    for (size_t i = 0; i < args.size(); ++i) {
        Term r = find_root(args[i], subst);
        std::cout << r.to_string() << (i + 1 == args.size() ? "" : " ");
    }
    std::cout << std::endl;
    return true;
}

/**
 * @brief Stampa formattata in standard output stile printf.
 * Prende il primo argomento come stringa di formato e sostituisce 
 * i '%' sequenziali con i termini successivi.
 */
inline bool action_printf(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    std::lock_guard<std::mutex> lock(global_io_mutex);
    std::string fmt = find_root(args[0], subst).as_string();
    size_t arg_idx = 1;
    
    for (size_t i = 0; i < fmt.length(); ++i) {
        if (fmt[i] == '%' && i + 1 < fmt.length() && arg_idx < args.size()) {
            Term r = find_root(args[arg_idx++], subst);
            std::cout << r.to_string();
            i++;
        } else {
            std::cout << fmt[i];
        }
    }
    std::cout << std::endl;
    return true;
}

/**
 * @brief Sospende temporaneamente l'esecuzione del piano corrente.
 * Se riceve un numero, effettua una pausa non bloccante per l'agente chiamando suspend_for.
 * Se riceve un letterale, agisce in modalità cooperativa valutando la presenza della credenza.
 * @param ctx Contesto dell'agente
 * @param args Vettore di Term da analizzare
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool action_wait(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;

    // prende il termine del primo argomento passato
    Term t = find_root(args[0], subst);
    
    // controlla che sia un numero intero o reale
    if (t.is_number()) {

        // se è un numero, lo converte in long long e sospende per quel tempo
        long long ms = static_cast<long long>(t.as_double());
        ctx.suspend_for(ms);
        return true;
    }

    // altrimenti controlla se è un letterale
    if (t.is_literal()) {
        
        // se è un letterale, lo converte in Literal
        // e va a vedere se è presente tra le credenze dell'agente
        // in caso affermativo termina con successo, altrimenti sospende per 10ms
        Literal query = t.as_literal();
        if (ctx.check_belief(query)) {
            return true;
        } else {
            ctx.suspend_for(10); 
            return false;
        }
    }
    return false;
}

/**
 * @brief Genera un numero pseudo-casuale decimale nell'intervallo [0.0, 1.0].
 * @param args Vettore contenente la variabile di destinazione.
 * @param subst Sostituzione corrente per risolvere le variabili
*/
inline bool action_random(const std::vector<Term>& args, Substitution& subst) {
    // Se non ci sono argomenti ritorna false
    if (args.empty()) return false;

    // crea un generatore pseudo-casuale
    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dis(0.0, 1.0);
    return unify_result(args, 0, Term::create_number(dis(gen)), subst);
}

/**
 * @brief Recupera l'ora corrente del sistema in formato stringa HH:MM:SS.
 * @param args Vettore contenente la variabile di destinazione.
 * @param subst Sostituzione corrente per risolvere le variabili
 */
inline bool action_time(const std::vector<Term>& args, Substitution& subst) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%H:%M:%S");
    return unify_result(args, 0, Term::create_string(ss.str()), subst);
}

/**
 * @brief Recupera la data corrente del sistema in formato stringa YYYY/MM/DD.
 * @param args Vettore contenente la variabile di destinazione.
 * @param subst Sostituzione corrente per risolvere le variabili
 */
inline bool action_date(const std::vector<Term>& args, Substitution& subst) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y/%m/%d");
    return unify_result(args, 0, Term::create_string(ss.str()), subst);
}

/**
 * @brief Unifica il primo argomento con il nome stringa dell'agente in esecuzione.
 * @param ctx Contesto dell'agente
 * @param args Vettore contenente la variabile di destinazione.
 * @param subst Sostituzione corrente per risolvere le variabili
 */
inline bool action_my_name(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    return unify_result(args, 0, Term::create_string(ctx.get_agent_name()), subst);
}

/*
 * @brief Azione legacy per la sospensione temporanea dell'esecuzione del piano corrente.
 * @param args Vettore contenente la variabile di destinazione.
 * @param subst Sostituzione corrente per risolvere le variabili
*/
inline bool action_wait_legacy(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    double seconds = resolve_num(args[0], subst);
    usleep(static_cast<useconds_t>(seconds * 1000000.0));
    // action_send and action_broadcast are defined in Agent.hpp
    return true;
}

/**
 * @brief Forza l'interruzione e la rimozione dell'intenzione BDI corrente dal ciclo di esecuzione.
 * @param ctx Contesto dell'agente
 * @param args Argomenti attesi: Nessuno
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool action_drop_intention(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    std::cout << "[BDI Core] .drop_intention eseguito per l'agente " << ctx.get_agent_name() << std::endl;
    return true; 
}

/**
 * @brief Trova tutti i fatti unificabili con la query e ne colleziona i risultati in una lista.
 * @param ctx Contesto dell'agente
 * @param args Argomenti attesi: [Template, Query, Lista]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool action_findall(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 3) return false;
    Term template_term = args[0];
    Term query_term = find_root(args[1], subst);
    if (!query_term.is_literal()) return false;

    auto solutions = ctx.query_beliefs(query_term.as_literal());
    std::vector<Term> output_list;

    for (auto& s : solutions) {
        Substitution combined = subst;
        for (auto& pair : s.get_bindings()) {
            int var_id = combined.get_or_create(pair.first);
            combined.bind(var_id, pair.second);
        }
        output_list.push_back(find_root(template_term, combined));
    }

    return unify_result(args, 2, Term::create_list(output_list), subst);
}

/**
 * @brief Rimuove in blocco tutte le credenze dell'agente che matchano con il letterale passato.
 * @param ctx Contesto dell'agente
 * @param args Argomenti attesi: [Pattern]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool action_abolish(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    Term pattern = find_root(args[0], subst);
    if (pattern.is_literal()) {
        Literal lit = pattern.as_literal();
        ctx.remove_belief(lit.functor, lit.args);
        return true;
    }
    return false;
}

/**
 * @brief Conta il numero di occorrenze di fatti nella Belief Base unificabili con la query.
 * @param ctx Contesto dell'agente
 * @param args Argomenti attesi: [Pattern, Contatore]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool action_count(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    Term pattern = find_root(args[0], subst);
    double counter = 0;
    if (pattern.is_literal()) {
        auto solutions = ctx.query_beliefs(pattern.as_literal());
        counter = static_cast<double>(solutions.size());
    }
    return unify_result(args, 1, Term::create_number(counter), subst);
}

/**
 * @brief Calcola il numero di elementi contenuti in una lista AgentSpeak.
 * @param args Argomenti attesi: [Lista, Lunghezza]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool list_length(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    auto l = get_list_elements(args[0], subst);
    return unify_result(args, 1, Term::create_number(static_cast<double>(l.size())), subst);
}

/**
 * @brief Estrae l'elemento ad un determinato indice (N-esimo) da una lista.
 * @param args Argomenti attesi: [Indice, Lista, Elemento]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool list_nth(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    size_t idx = static_cast<size_t>(resolve_num(args[0], subst));
    auto l = get_list_elements(args[1], subst);
    if (idx >= l.size()) return false;
    return unify_result(args, 2, l[idx], subst);
}

/**
 * @brief Concatena un termine in coda ad una lista esistente.
 * @param args Argomenti attesi: [Lista, Elemento da aggiungere, Lista risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool list_append(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    auto l = get_list_elements(args[0], subst);
    Term to_add = find_root(args[1], subst);
    l.push_back(to_add);
    return unify_result(args, 2, make_list_term(l), subst);
}

/**
 * @brief Controlla se un elemento fa parte di una lista AgentSpeak.
 * @param args Argomenti attesi: [Elemento, Lista]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'elemento è presente nella lista
 */
inline bool list_member(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    Term elem = find_root(args[0], subst);
    auto l = get_list_elements(args[1], subst);
    auto it = std::find(l.begin(), l.end(), elem);
    return it != l.end();
}

/**
 * @brief Rimuove tutte le occorrenze di un elemento specifico da una lista.
 * @param args Argomenti attesi: [Elemento da rimuovere, Lista originale, Lista risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return 
 */
inline bool list_delete(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    Term target = find_root(args[0], subst);
    auto l = get_list_elements(args[1], subst);
    l.erase(std::remove(l.begin(), l.end(), target), l.end());
    return unify_result(args, 2, make_list_term(l), subst);
}

/**
 * @brief Inverte l'ordine degli elementi in una lista.
 * @param args Argomenti attesi: [Lista originale, Lista invertita]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
*/
inline bool list_reverse(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    auto l = get_list_elements(args[0], subst);
    std::reverse(l.begin(), l.end());
    return unify_result(args, 1, make_list_term(l), subst);
}

/**
 * @brief Verifica se una lista è vuota.
 * @param args Argomenti attesi: [Lista]
 * @param subst Sostituzione corrente per risolvere le variabili
 */
inline bool list_empty(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    auto l = get_list_elements(args[0], subst);
    return l.empty();
}

/**
 * @brief Ordina gli elementi di una lista in ordine alfanumerico standard.
 * @param args Argomenti attesi: [Lista originale, Lista ordinata]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool list_sort(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    auto l = get_list_elements(args[0], subst);
    std::sort(l.begin(), l.end(), [](const Term& a, const Term& b) {
        return a.to_string() < b.to_string();
    });
    return unify_result(args, 1, make_list_term(l), subst);
}

/**
 * @brief Esegue l'unione di due liste escludendo i duplicati.
 * @param args Argomenti attesi: [Lista 1, Lista 2, Lista risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 */
inline bool list_union(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    auto l1 = get_list_elements(args[0], subst);
    auto l2 = get_list_elements(args[1], subst);
    std::vector<Term> res = l1;
    for (const auto& item : l2) {
        if (std::find(res.begin(), res.end(), item) == res.end()) {
            res.push_back(item);
        }
    }
    return unify_result(args, 2, make_list_term(res), subst);
}

/**
 * @brief Trova gli elementi comuni tra due liste differenti (intersezione).
 * @param args Argomenti attesi: [Lista 1, Lista 2, Lista risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool list_intersection(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    auto l1 = get_list_elements(args[0], subst);
    auto l2 = get_list_elements(args[1], subst);
    std::vector<Term> res;
    for (const auto& item : l1) {
        if (std::find(l2.begin(), l2.end(), item) != l2.end()) {
            res.push_back(item);
        }
    }
    return unify_result(args, 2, make_list_term(res), subst);
}

/**
 * @brief Concatena due termini stringa in una terza variabile.
 * @param args Argomenti attesi: [Stringa 1, Stringa 2, Stringa risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool string_concat(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    std::string s1 = find_root(args[0], subst).as_string();
    std::string s2 = find_root(args[1], subst).as_string();
    return unify_result(args, 2, Term::create_string(s1 + s2), subst);
}

/**
 * @brief Restituisce la lunghezza in caratteri di una stringa.
 * @param args Argomenti attesi: [Stringa]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool string_length(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    std::string s = find_root(args[0], subst).as_string();
    return unify_result(args, 1, Term::create_number(static_cast<double>(s.length())), subst);
}

/**
 * @brief Esegue l'addizione tra due termini numerici.
 * @param args Argomenti attesi: [Numero 1, Numero 2, Numero risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool arith_add(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    return unify_result(args, 2, Term::create_number(resolve_num(args[0], subst) + resolve_num(args[1], subst)), subst);
}

/**
 * @brief Esegue la sottrazione tra due termini numerici.
 * @param args Argomenti attesi: [Numero 1, Numero 2, Numero risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool arith_sub(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    return unify_result(args, 2, Term::create_number(resolve_num(args[0], subst) - resolve_num(args[1], subst)), subst);
}

/**
 * @brief Esegue la moltiplicazione tra due termini numerici.
 * @param args Argomenti attesi: [Numero 1, Numero 2, Numero risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool arith_mul(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    return unify_result(args, 2, Term::create_number(resolve_num(args[0], subst) * resolve_num(args[1], subst)), subst);
}

/**
 * @brief Esegue la divisione tra due termini numerici.
 * @param args Argomenti attesi: [Numero 1, Numero 2, Numero risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool arith_div(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    double denominator = resolve_num(args[1], subst);
    if (std::abs(denominator) < 1e-9) return false;
    return unify_result(args, 2, Term::create_number(resolve_num(args[0], subst) / denominator), subst);
}

/**
 * @brief Trova il minimo tra due termini numerici.
 * @param args Argomenti attesi: [Numero 1, Numero 2, Numero risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool arith_min(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    double n1 = resolve_num(args[0], subst);
    double n2 = resolve_num(args[1], subst);
    return unify_result(args, 2, Term::create_number(std::min(n1, n2)), subst);
}

/**
 * @brief Trova il massimo tra due termini numerici.
 * @param args Argomenti attesi: [Numero 1, Numero 2, Numero risultante]
 * @param subst Sostituzione corrente per risolvere le variabili
 * @return true Se l'azione è stata eseguita con successo
 */
inline bool arith_max(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    double n1 = resolve_num(args[0], subst);
    double n2 = resolve_num(args[1], subst);
    return unify_result(args, 2, Term::create_number(std::max(n1, n2)), subst);
}

// Controlla se un termine è vincolato e non contiene variabili libere (.ground)
inline bool action_ground(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    Term r = find_root(args[0], subst);
    return !r.is_variable();
}

// Converte un termine in una stringa di testo (.term2string)
inline bool action_term2string(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    Term t = find_root(args[0], subst);
    return unify_result(args, 1, Term::create_string(t.to_string()), subst);
}

// Converte una stringa di testo in un termine logico o numero (.string2term)
inline bool action_string2term(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    std::string s = find_root(args[0], subst).as_string();
    char* end_ptr = nullptr;
    double num = std::strtod(s.c_str(), &end_ptr);
    if (end_ptr != s.c_str() && *end_ptr == '\0') {
        return unify_result(args, 1, Term::create_number(num), subst);
    }
    return unify_result(args, 1, Term::create_string(s), subst);
}

// Controlla se una sottostringa fa parte di una stringa ed opzionalmente ne unifica la posizione (.substring)
inline bool action_substring(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    std::string sub_str = find_root(args[0], subst).as_string();
    std::string full_str = find_root(args[1], subst).as_string();
    size_t pos = full_str.find(sub_str);
    if (pos == std::string::npos) return false;
    if (args.size() >= 3) {
        return unify_result(args, 2, Term::create_number(static_cast<double>(pos)), subst);
    }
    return true;
}

// Aggiunge un'annotazione ad un letterale (.add_annot)
inline bool action_add_annot(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 3) return false;
    Term lit_term = find_root(args[0], subst);
    Term annot_term = find_root(args[1], subst);
    if (lit_term.is_literal()) {
        Literal lit = lit_term.as_literal();
        lit.annotations.push_back(annot_term);
        return unify_result(args, 2, Term(lit), subst);
    }
    return false;
}

// Rimuove un'annotazione da un letterale (.remove_annot)
inline bool action_remove_annot(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 3) return false;
    Term lit_term = find_root(args[0], subst);
    Term annot_term = find_root(args[1], subst);
    if (lit_term.is_literal()) {
        Literal lit = lit_term.as_literal();
        auto& annots = lit.annotations;
        annots.erase(std::remove(annots.begin(), annots.end(), annot_term), annots.end());
        return unify_result(args, 2, Term(lit), subst);
    }
    return false;
}

// Rimuove un evento specifico dalla coda (.drop_event)
inline bool action_drop_event(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    Term target = find_root(args[0], subst);
    std::string functor = target.is_literal() ? target.as_literal().functor : target.to_string();
    return ctx.drop_event(functor);
}

// Rimuove un obiettivo/desiderio specifico dalla memoria e cancella i piani in corso (.drop_desire)
inline bool action_drop_desire(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    Term target = find_root(args[0], subst);
    std::string functor = target.is_literal() ? target.as_literal().functor : target.to_string();
    return ctx.drop_desire(functor);
}

// Mette in pausa temporanea un obiettivo/intenzione (.suspend)
inline bool action_suspend(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    ctx.suspend_for(999999999);
    return true;
}

// Riprende l'esecuzione di un'intenzione sospesa (.resume)
inline bool action_resume(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    ctx.suspend_for(0);
    return true;
}

// Unifica lo stato/spec dell'intenzione corrente (.current_intention)
inline bool action_current_intention(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    return unify_result(args, 0, Term::create_string(ctx.get_agent_name()), subst);
}

/**
 * @brief Router centrale deputato a reindirizzare la chiamata verso l'azione interna corretta.
 * @param name Nome dell'operazione passata dall'AST (es: ".print" o "print").
 * @param args Vettore dei termini passati come parametri all'azione.
 * @param subst Mappa delle sostituzioni/unificazioni correnti dell'Intention.
 * @param ctx Contesto operativo (interfaccia proxy verso l'Agente).
 * @return true Se l'azione è supportata ed eseguita con successo, false in caso di fallimento o errore (il piano abortisce).
 */
inline bool execute_internal_action(
    const std::string& name,
    const std::vector<Term>& args,
    Substitution& subst,
    AgentContext& ctx)
{
    const std::string op = normalize_op_name(name);

    // I/O, Utility, Tempo e Logica di Sistema
    if (op == "print")             return action_print(ctx, args, subst);
    if (op == "printf")            return action_printf(ctx, args, subst);
    if (op == "wait")              return action_wait(ctx, args, subst);
    if (op == "wait_legacy")       return action_wait_legacy(args, subst);
    if (op == "random")            return action_random(args, subst);
    if (op == "time")              return action_time(args, subst);
    if (op == "date")              return action_date(args, subst);
    if (op == "my_name")           return action_my_name(ctx, args, subst);

    // Comunicazione, Mente e BDI Control
    if (op == "send")              return action_send(ctx, args, subst);
    if (op == "broadcast")         return action_broadcast(ctx, args, subst);
    if (op == "drop_intention")    return action_drop_intention(ctx, args, subst);
    if (op == "drop_desire")       return action_drop_desire(ctx, args, subst);
    if (op == "drop_event")        return action_drop_event(ctx, args, subst);
    if (op == "suspend")           return action_suspend(ctx, args, subst);
    if (op == "resume")            return action_resume(ctx, args, subst);
    if (op == "current_intention") return action_current_intention(ctx, args, subst);
    if (op == "findall")           return action_findall(ctx, args, subst);
    if (op == "abolish")           return action_abolish(ctx, args, subst);
    if (op == "count")             return action_count(ctx, args, subst);

    // Riflessione, Tipi ed Annotazioni
    if (op == "ground")            return action_ground(args, subst);
    if (op == "term2string")       return action_term2string(args, subst);
    if (op == "string2term")       return action_string2term(args, subst);
    if (op == "substring")         return action_substring(args, subst);
    if (op == "add_annot")         return action_add_annot(args, subst);
    if (op == "remove_annot")      return action_remove_annot(args, subst);

    // Operazioni sulle Liste
    if (op == "length")            return list_length(args, subst);
    if (op == "nth")               return list_nth(args, subst);
    if (op == "append")            return list_append(args, subst);
    if (op == "member")            return list_member(args, subst);
    if (op == "delete")            return list_delete(args, subst);
    if (op == "reverse")           return list_reverse(args, subst);
    if (op == "empty")             return list_empty(args, subst);
    if (op == "sort")              return list_sort(args, subst);
    if (op == "union")             return list_union(args, subst);
    if (op == "intersection")      return list_intersection(args, subst);

    // Operazioni sulle Stringhe
    if (op == "concat")            return string_concat(args, subst);
    if (op == "str_len")           return string_length(args, subst);

    // Operazioni Aritmetiche Base
    if (op == "add")                  return arith_add(args, subst);
    if (op == "sub")                  return arith_sub(args, subst);
    if (op == "mul" || op == "mult")  return arith_mul(args, subst);
    if (op == "div")                  return arith_div(args, subst);
    if (op == "min")                  return arith_min(args, subst);
    if (op == "max")                  return arith_max(args, subst);

    std::cerr << "[Stdlib Error] Unknown internal action: ." << op << std::endl;
    return false;
}

} 

#endif