#ifndef BDI_STDLIB_HELPER_HPP
#define BDI_STDLIB_HELPER_HPP

#include "../agent/AgentContext.hpp"
#include <vector>
#include <string>

namespace bdi {

/**
 * @brief Risolve un termine fino al suo valore radice.
 * @param t Il termine numerico.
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

/**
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

/**
 * @brief Helper interno per generare un termine di tipo lista a partire da un vettore di Term
 * @param elements Vettore di Term da convertire in lista
 * @return Un Term di tipo lista contenente gli elementi passati
 */
inline Term make_list_term(const std::vector<Term>& elements) { 
    return Term::create_list(elements); 
}

}

#endif
