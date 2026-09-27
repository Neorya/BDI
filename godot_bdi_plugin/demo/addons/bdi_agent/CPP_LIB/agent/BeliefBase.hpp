/**
 * @file BeliefBase.hpp
 * @brief Manages the agent's belief base (knowledge).
 * 
 * Implements an indexed memory to allow efficient searching of facts 
 * through functors and unification.
 */

#ifndef BDI_BELIEF_BASE_HPP
#define BDI_BELIEF_BASE_HPP

#include "../types/Types.hpp"
#include "../resolution/Resolution.hpp"
#include <map>

namespace bdi {

/**
 * @class BeliefBase
 * @brief Indexed database of the agent's beliefs.
 * 
 * Represents the memory or "knowledge of the world" of the agent.
 * Uses a `std::multimap` indexed by functor to speed up queries 
 * and avoid linear searches over the entire knowledge base.
 * 
 * Essential for BDI reasoning, it supports multiple queries: a single 
 * query can return different `Substitutions` (one for each possible way 
 * to match the query to the known facts), thus enabling logical backtracking.
 */
class BeliefBase {
private:
    /** 
     * @var facts 
     * @brief Indexed facts database (functor -> Literal)
    */
    std::multimap<std::string, Literal> facts;

    /** 
     * @var resolution_engine_ptr 
     * @brief Optional pointer to the resolution engine for logical rules
    */
    ResolutionEngine* resolution_engine_ptr = nullptr;

public:
    /**
     * @brief Links the resolution engine to the belief base.
     * @param re Pointer to the resolution engine.
     */
    void setResolutionEngine(ResolutionEngine* re) {
        resolution_engine_ptr = re;
    }

    /**
     * @brief Adds a new belief to the knowledge base.
     * @param functor The name of the fact.
     * @param args The arguments of the fact.
     * @param annots Optional annotations (e.g., data source).
     */
    void add(const std::string& functor, const std::vector<Term>& args, const std::vector<Term>& annots = {}) {
        // Simply adds the fact to the list associated with its functor using emplace().
        facts.emplace(functor, Literal(functor, args, annots));
    }

    /**
     * @brief Queries only the facts
     * @param q Query to execute.
     * @param initial_subst Existing variable bindings.
     * @return Vector of substitution maps (one for each fact that unifies).
     */
    std::vector<Substitution> query_facts(const Literal& q, const Substitution& initial_subst = {}) const {
        std::vector<Substitution> results;
        auto range = facts.equal_range(q.functor);

        // Iterates over all facts sharing the same functor 
        for (auto it = range.first; it != range.second; ++it) {
            Substitution s = initial_subst;
            if (q.unify_with(it->second, s)) results.push_back(s);
        }
        return results;
    }

    /**
     * @brief Finds all possible substitutions that satisfy a query (facts + rules).
     * 
     * Implements the core of logical reasoning. First looks among explicit facts.
     * If nothing is found (or to look for further logical paths), it tries to resolve
     * the query through the rules in the ResolutionEngine (if connected).
     * The fact that facts and rules are handled in BeliefBase, 
     * which was actually formulated only for facts, mainly serves 
     * to avoid calling a similar function multiple times and to simplify the 
     * process, facts are anyway only inside BeliefBase while rules 
     * are present inside the connected ResolutionEngine
     * 
     * @param q Literal to search (can contain variables).
     * @param initial_subst Existing variable bindings.
     * @return std::vector<Substitution> List of all solutions found.
     */
    std::vector<Substitution> query(const Literal& q, const Substitution& initial_subst = {}) const {
        std::vector<Substitution> results = query_facts(q, initial_subst);
        
        // If a ResolutionEngine is connected and the query has not found any facts,
        // or if we want to support logical rules, we try to resolve
        // the query through the rules in the ResolutionEngine (if connected).
        if (results.empty() && resolution_engine_ptr) {
            Substitution s = initial_subst;
            if (resolution_engine_ptr->query(q, s)) {
                results.push_back(s);
            }
        }
        
        return results;
    }

    /**
     * @brief Checks if at least one fact unifies with the query.
     * @param q Logical query.
     * @return true if at least one solution exists, false otherwise.
     */
    bool contains(const Literal& q) const { return !query(q).empty(); }

    /**
     * @brief Removes facts that exactly match the provided literal.
     * @param target_literal Literal to remove (specifies name and arguments).
     */
    void remove(const Literal& target_literal) {
        auto range = facts.equal_range(target_literal.functor);
        for (auto it = range.first; it != range.second; ) {

            // Creates and uses a temporary empty dictionary 
            // to allow unification with the literal given 
            // as input, in this way keep separate the literals 
            // previously unified 
            Substitution temp_subst;
            if (target_literal.unify_with(it->second, temp_subst)) it = facts.erase(it);
            else ++it;
        }
    }
};

} 

#endif
