#ifndef BDI_STDLIB_BELIEF_HPP
#define BDI_STDLIB_BELIEF_HPP

#include "StdlibHelper.hpp"

namespace bdi {

/**
 * AgentSpeak internal action: .findall(Template, Query, List)
 * @brief Finds all facts unifiable with the query and collects the results into a list.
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
 * AgentSpeak internal action: .abolish(Pattern)
 * @brief Removes all beliefs from the agent's belief base that match the given literal pattern.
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
 * AgentSpeak internal action: .count(Pattern, Counter)
 * @brief Counts the number of facts in the belief base unifiable with the query pattern.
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

}

#endif
