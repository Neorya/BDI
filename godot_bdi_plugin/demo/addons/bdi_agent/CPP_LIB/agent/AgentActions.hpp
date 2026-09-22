/*
 * @file AgentActions.hpp
 * @brief This file contains the inline definitions of the internal 
 * actions `.send` and `.broadcast`
*/
#ifndef BDI_AGENT_ACTIONS_HPP
#define BDI_AGENT_ACTIONS_HPP

#include "AgentContext.hpp"
#include "Message.hpp"
#include <iostream>
#include <vector>

namespace bdi {

// Forward declaration di Agent
class Agent;

/**
 * @brief Executes the internal action `.send` for point-to-point communication between agents
 * @param ctx AgentContext
 * @param args vector of Terms
 * @param subst Substitution
 */
inline bool action_send(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst);

/**
 * @brief Executes the internal action `.broadcast` for sending a message to all active agents
 * @param ctx AgentContext
 * @param args vector of Terms
 * @param subst Substitution
 */
inline bool action_broadcast(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst);

}

#endif
