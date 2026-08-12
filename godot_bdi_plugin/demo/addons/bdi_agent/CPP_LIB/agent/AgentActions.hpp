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
 * @brief Esegue l'azione interna `.send` per la comunicazione punto-a-punto tra agenti.
 */
inline bool action_send(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst);

/**
 * @brief Esegue l'azione interna `.broadcast` per inviare un messaggio a tutti gli agenti attivi.
 */
inline bool action_broadcast(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst);

}

#endif
