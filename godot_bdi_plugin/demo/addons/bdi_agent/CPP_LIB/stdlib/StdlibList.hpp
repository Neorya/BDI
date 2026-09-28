#ifndef BDI_STDLIB_LIST_HPP
#define BDI_STDLIB_LIST_HPP

#include "StdlibHelper.hpp"
#include <algorithm>

namespace bdi {

/**
 * AgentSpeak internal action: .list_length(List, Length)
 */
inline bool list_length(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    auto l = get_list_elements(args[0], subst);
    return unify_result(args, 1, Term::create_number(static_cast<double>(l.size())), subst);
}

/**
 * AgentSpeak internal action: .list_nth(Index, List, Element)
 */
inline bool list_nth(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    size_t idx = static_cast<size_t>(resolve_num(args[0], subst));
    auto l = get_list_elements(args[1], subst);
    if (idx >= l.size()) return false;
    return unify_result(args, 2, l[idx], subst);
}

/**
 * AgentSpeak internal action: .list_append(List, Element, ResultList)
 */
inline bool list_append(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    auto l = get_list_elements(args[0], subst);
    Term to_add = find_root(args[1], subst);
    l.push_back(to_add);
    return unify_result(args, 2, make_list_term(l), subst);
}

/**
 * AgentSpeak internal action: .member(Element, List)
 */
inline bool list_member(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    Term elem = find_root(args[0], subst);
    auto l = get_list_elements(args[1], subst);
    auto it = std::find(l.begin(), l.end(), elem);
    return it != l.end();
}

/**
 * AgentSpeak internal action: .delete(ElementToRemove, OriginalList, ResultList)
 */
inline bool list_delete(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    Term target = find_root(args[0], subst);
    auto l = get_list_elements(args[1], subst);
    l.erase(std::remove(l.begin(), l.end(), target), l.end());
    return unify_result(args, 2, make_list_term(l), subst);
}

/**
 * AgentSpeak internal action: .reverse(OriginalList, ReversedList)
 */
inline bool list_reverse(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    auto l = get_list_elements(args[0], subst);
    std::reverse(l.begin(), l.end());
    return unify_result(args, 1, make_list_term(l), subst);
}

/**
 * AgentSpeak internal action: .empty(List)
 */
inline bool list_empty(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    auto l = get_list_elements(args[0], subst);
    return l.empty();
}

/**
 * AgentSpeak internal action: .sort(OriginalList, SortedList)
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
 * AgentSpeak internal action: .union(List1, List2, ResultList)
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
 * AgentSpeak internal action: .intersection(List1, List2, ResultList)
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
