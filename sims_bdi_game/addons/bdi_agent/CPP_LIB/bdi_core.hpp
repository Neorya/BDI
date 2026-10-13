/**
 * @file bdi_core.hpp
 * @brief Master header of the Core BDI Agent Library.
 * 
 * @mainpage BDI Agent Core Library
 * 
 * This collection of files provides a lightweight and efficient implementation of a
 * BDI (Belief-Desire-Intention) reasoning engine inspired by the AgentSpeak language.
 * 
 * @section features Main features:
 * - **Unification Engine**: Complete support for logical variables and lists.
 * - **Indexed Belief Base**: Efficient fact retrieval and logical backtracking.
 * - **Round-Robin Reasoning Cycle**: Fair scheduling of active intentions.
 * - **Modular Architecture**: Clean separation into reusable components.
 * 
 * @section components Components:
 * - @ref bdi::Agent : The core reasoning agent.
 * - @ref bdi::BeliefBase : Knowledge and belief management.
 * - @ref bdi::Intention : Execution of active plans.
 * - @ref bdi::Term : Logical data representation.
 */

#ifndef BDI_CORE_HPP
#define BDI_CORE_HPP

#include "types/Types.hpp"
#include "agent/AgentContext.hpp"
#include "agent/BeliefBase.hpp"
#include "agent/Plan.hpp"
#include "agent/Event.hpp"
#include "agent/Agent.hpp"
#include "agent/Intention.hpp"
#include "resolution/Resolution.hpp"
#include "stdlib/Stdlib.hpp"

#endif
