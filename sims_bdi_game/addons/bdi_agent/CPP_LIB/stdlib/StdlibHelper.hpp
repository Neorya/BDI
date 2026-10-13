#ifndef BDI_STDLIB_HELPER_HPP
#define BDI_STDLIB_HELPER_HPP

#include "../agent/AgentContext.hpp"
#include <vector>
#include <string>

namespace bdi {

/**
 * @brief Resolves a term to its numerical root value.
 * @param t The numerical term.
 * @param subst Current substitution to resolve variables.
 * @return Resolved double value.
 */
inline double resolve_num(const Term& t, Substitution& subst) {
    return find_root(t, subst).as_double();
}

/**
 * @brief Unifies an operation result with the destination target term.
 * @param args Vector of arguments (result is located at index res_idx).
 * @param res_idx Index at which to unify/bind the result.
 * @param res_val Computed value to bind.
 * @param subst Substitution to update when binding free variables.
 * @return true if unification succeeds or values match, false otherwise.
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
 * @brief Strips leading dot prefix from an action name, if present.
 * @param name Action name (e.g. ".print" or "print").
 * @return Normalized action name without leading dot.
 */
inline std::string normalize_op_name(const std::string& name) {
    if (name.empty()) return name;
    return (name[0] == '.') ? name.substr(1) : name;
}

/**
 * @brief Helper to safely extract elements of a list from a native Term.
 * @param list_term Term containing the list.
 * @param subst Current substitution to resolve variables.
 * @return Vector of Terms containing list elements.
 */
inline std::vector<Term> get_list_elements(const Term& list_term, Substitution& subst) {
    Term root = find_root(list_term, subst);
    if (root.is_list()) return root.as_list();
    return {};
}

/**
 * @brief Helper to create a list Term from a vector of Terms.
 * @param elements Vector of Terms.
 * @return Term of type list.
 */
inline Term make_list_term(const std::vector<Term>& elements) { 
    return Term::create_list(elements); 
}

}

#endif
