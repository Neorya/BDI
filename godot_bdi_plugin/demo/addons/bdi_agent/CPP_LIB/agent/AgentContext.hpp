/**
 * @file AgentContext.hpp
 * @brief Defines the execution interface for agent plans.
 * 
 * Defines the communication protocol between the execution of a plan (Intention)
 * and the internal state of the agent (Belief Base, Event Queue).
 */

#ifndef BDI_AGENT_CONTEXT_HPP
#define BDI_AGENT_CONTEXT_HPP

#include "../types/Types.hpp"
#include "Event.hpp"
#include <functional>
#include <mutex>

namespace bdi {

inline static std::mutex global_io_mutex;

/** 
 * @enum ExecutionStatus Represents the status of an intention.
 * @details RUNNING: The plan is still executing its steps.
 *          SUCCESS: The plan has completed successfully.
 *          FAILED: The plan has failed.
 *          SUSPENDED: The intention is suspended.
*/
enum class ExecutionStatus {
    RUNNING,  
    SUCCESS,  
    FAILED,   
    SUSPENDED 
};

class AgentContext;

/** 
 * @brief Definition of a custom action for the user. 
 * @param ctx AgentContext
 * @param args vector of Terms
 * @param subst Substitution
*/
using CustomAction = std::function<bool(AgentContext&, const std::vector<Term>&, Substitution&)>;

/**
 * @class AgentContext
 * @brief Abstract interface that provides 
 * access to the internal state of the agent and to the environment.
 */
class AgentContext {
public:
    virtual ~AgentContext() = default;

    /** 
     * @brief Executes an action in the external environment. 
     * @param action Name of the action to execute.
     * @param args Arguments of the action.
    */
    virtual void act_on_environment(const std::string& action, const std::vector<Term>& args) = 0;
    
    /** 
     * @brief Checks if the current action has been started. 
     * @return True if the current action has been started, False otherwise.
    */
    virtual bool is_action_started() const = 0;
    
    /** 
     * @brief Checks if the current action has been completed. 
     * @return True if the current action has been completed, False otherwise.
    */
    virtual bool is_action_completed() const = 0;
    
    /** 
     * @brief Checks if the last action in the environment has failed. 
     * @return True if the last action in the environment has failed, False otherwise.
    */
    virtual bool environment_action_failed() const = 0;

    /** 
     * @brief Resets the action status for the next step. 
    */
    virtual void reset_action_status() = 0;
    
    /** 
     * @brief Returns the identifying name of the agent. 
     * @return Identifying name of the agent.
    */
    virtual std::string get_agent_name() const = 0;
    
    /** 
     * @brief Posts a new event into the agent's queue (e.g., sub-goals). 
     * @param e Event to be posted into the queue.
    */
    virtual void post_event(const Event& e) = 0;

    /** 
     * @brief Checks if a belief exists in the Belief Base. 
     * @param query Belief to be checked.
     * @return True if the belief exists, False otherwise.
    */
    virtual bool check_belief(const Literal& query) const = 0;

    /** 
     * @brief Executes a complex query and returns all possible unifications.
     * @param query Query to execute.
     * @return Vector of substitution maps (one for each unifying fact).
    */
    virtual std::vector<Substitution> query_beliefs(const Literal& query) const = 0;

    /** 
     * @brief Internally adds a new belief.
     * @param functor Functor of the belief.
     * @param args Arguments of the belief.
    */
    virtual void add_belief(const std::string& functor, const std::vector<Term>& args) = 0;
    
    /** 
     * @brief Internally removes an existing belief.
     * @param functor Functor of the belief.
     * @param args Arguments of the belief.
    */
    virtual void remove_belief(const std::string& functor, const std::vector<Term>& args) = 0;
    
    /** 
     * @brief Executes a custom action registered by the programmer.
     * @param name Name of the custom action.
     * @param args Arguments of the custom action.
     * @param subst Substitution map.
     * @return True if the custom action was executed successfully, False otherwise.
    */
    virtual bool execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) = 0;
    
    /** 
     * @brief Suspends the current intention for a specified number of milliseconds.
     * @param ms Number of milliseconds to suspend.
    */
    virtual void suspend_for(long long ms) = 0;

    /** 
     * @brief Removes a specific event from the event queue.
     * @param functor The name of the event functor to remove.
    */
    virtual bool drop_event(const std::string& functor) = 0;

    /** 
     * @brief Removes a desire/goal from the queue and cancels the relative plans.
     * @param functor The name of the goal functor to cancel.
    */
    virtual bool drop_desire(const std::string& functor) = 0;

    /**
     * @brief Checks if an active goal with the specified functor exists.
     * @param functor Name of the goal functor.
     * @return True if the goal is currently executing or queued.
     */
    virtual bool has_active_goal(const std::string& functor, const void* self = nullptr) const = 0;

    /**
     * @brief Checks if the last attempt for the specified goal has failed.
     * @param functor Name of the goal functor.
     * @return True if the goal has failed.
     */
    virtual bool has_failed_goal(const std::string& functor) const = 0;
};

} 

#endif
