#ifndef BDI_STDLIB_LIST_HPP
#define BDI_STDLIB_LIST_HPP

#include "StdlibHelper.hpp"
#include <algorithm>

namespace bdi {

/**
 * Esempio azione interna AgentSpeak: .list_length(Lista, Lunghezza)
 */
inline bool list_length(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    auto l = get_list_elements(args[0], subst);
    return unify_result(args, 1, Term::create_number(static_cast<double>(l.size())), subst);
}

/**
 * Esempio azione interna AgentSpeak: .list_nth(Indice, Lista, Elemento)
 */
inline bool list_nth(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    size_t idx = static_cast<size_t>(resolve_num(args[0], subst));
    auto l = get_list_elements(args[1], subst);
    if (idx >= l.size()) return false;
    return unify_result(args, 2, l[idx], subst);
}

/**
 * Esempio azione interna AgentSpeak: .list_append(Lista, Elemento, Lista Risultante)
 */
inline bool list_append(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    auto l = get_list_elements(args[0], subst);
    Term to_add = find_root(args[1], subst);
    l.push_back(to_add);
    return unify_result(args, 2, make_list_term(l), subst);
}

/**
 * Esempio azione interna AgentSpeak: .member(Elemento, Lista)
 */
inline bool list_member(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    Term elem = find_root(args[0], subst);
    auto l = get_list_elements(args[1], subst);
    auto it = std::find(l.begin(), l.end(), elem);
    return it != l.end();
}

/**
 * Esempio azione interna AgentSpeak: .delete(Elemento da rimuovere, Lista originale, Lista risultante)
 */
inline bool list_delete(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    Term target = find_root(args[0], subst);
    auto l = get_list_elements(args[1], subst);
    l.erase(std::remove(l.begin(), l.end(), target), l.end());
    return unify_result(args, 2, make_list_term(l), subst);
}

/**
 * Esempio azione interna AgentSpeak: .reverse(Lista originale, Lista invertita)
 */
inline bool list_reverse(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    auto l = get_list_elements(args[0], subst);
    std::reverse(l.begin(), l.end());
    return unify_result(args, 1, make_list_term(l), subst);
}

/**
 * Esempio azione interna AgentSpeak: .empty(Lista)
 */
inline bool list_empty(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    auto l = get_list_elements(args[0], subst);
    return l.empty();
}

/**
 * Esempio azione interna AgentSpeak: .sort(Lista originale, Lista ordinata)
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
 * Esempio azione interna AgentSpeak: .union(Lista 1, Lista 2, Lista risultante)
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
 * Esempio azione interna AgentSpeak: .intersection(Lista 1, Lista 2, Lista risultante)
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

}

#endif
