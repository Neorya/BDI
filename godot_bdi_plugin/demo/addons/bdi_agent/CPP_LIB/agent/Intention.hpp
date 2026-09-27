/**
 * @file Intention.hpp
 * @brief Intention management in the BDI system.
 */

#ifndef BDI_INTENTION_HPP
#define BDI_INTENTION_HPP

#include "AgentContext.hpp"
#include "Plan.hpp"
#include <memory>
#include <iostream>
#include <chrono>
#include <vector>

namespace bdi {

class Agent; // Forward declaration to avoid circular inclusion

/**
 * @class Intention
 * @brief Represents an active instance of a plan in the execution phase.
 * 
 * When the agent chooses to execute a plan in response to an event,
 * it creates an Intention. The Intention stores the local execution context,
 * such as the program counter (current step) and the unified logical variables (Substitution).
 * 
 * It implements the AgentContext interface to provide the executing plan
 * with protected and limited access to interact with the owner agent
 * (e.g., querying the Belief Base or executing actions on the environment).
 */
class Intention : public AgentContext {
private:
    /** 
     * @var agent_name 
     * @brief Name of the intention's owner agent
    */
    std::string agent_name;        

    /** 
     * @var plan_stack 
     * @brief Stack of plan instances currently being executed
    */
    std::vector<std::unique_ptr<Plan>> plan_stack;    

    /** 
     * @var owner 
     * @brief Pointer to the owner agent for access to BB and event queue
    */
    Agent* owner;                  

    /** 
     * @var action_started 
     * @brief Indicates if an action has been started
    */
    bool action_started = false;   

    /** 
     * @var action_completed 
     * @brief Indicates if an action has been completed
    */
    bool action_completed = false; 

    /** 
     * @var action_failed 
     * @brief Indicates if an action has failed
    */
    bool action_failed = false;

    /** 
     * @var wake_up_time 
     * @brief Time when the intention should be woken up
    */
    long long wake_up_time = 0;    

public:
    /** 
     * @var subst 
     * @brief Stack of local variables for this intention
    */
    Substitution subst;
    
    /** 
     * @var triggering_event 
     * @brief The event that triggered this plan
    */
    Event triggering_event;

    /**
     * @brief Constructor of the intention.
     * @param name Name of the agent.
     * @param p Unique pointer to the plan to execute.
     * @param s Initial substitutions (from trigger match).
     * @param a Pointer to the owning agent.
     * @param trig The original triggering event (used for -!goal).
     */
    Intention(std::string name, std::unique_ptr<Plan> p, Substitution s, Agent* a, Event trig) 
        : agent_name(std::move(name)), owner(a), subst(std::move(s)), triggering_event(std::move(trig)) {
            plan_stack.push_back(p);
        }

    
    /**
     * @brief Pushes a sub-plan onto the execution stack.
     * @param sub_plan The sub-plan to add to the stack.
     */
    void push_subgoal(std::unique_ptr<Plan> sub_plan) { plan_stack.push_back(sub_plan); }

    /** @brief Executes the current step of the plan. */
    ExecutionStatus run_step() {
        // If the intention is suspended, check if it's time to wake it up
        // If it's time to wake it up, wake it up and return RUNNING
        // If it's not time to wake it up, keep suspending it and return SUSPENDED
        // If the intention is not suspended, execute the current step of the plan and return the result
        if (wake_up_time > 0) {
            auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
            if (now < wake_up_time) return ExecutionStatus::SUSPENDED;
            wake_up_time = 0;
        }
        
        // If the plan stack is empty, terminate with success
        if (plan_stack.empty()) return ExecutionStatus::SUCCESS;
        
        // Execute the current plan at the top of the stack
        ExecutionStatus status = plan_stack.back()->execute_step(subst, *this);
        
        // If the current plan finished, pop it from the stack
        if (status == ExecutionStatus::SUCCESS || status == ExecutionStatus::FAILED) {
            plan_stack.pop_back();
            
            // If the plan stack is now empty, intention succeeded; otherwise parent plan resumes
            if (plan_stack.empty()) return ExecutionStatus::SUCCESS;
            else return ExecutionStatus::RUNNING;

        } else if (status == ExecutionStatus::FAILED) {
            plan_stack.pop_back();
            return ExecutionStatus::FAILED;
        }

        return status;
    }

    /**
     * @brief Returns the name of the owner agent.
     * @return The name of the owner agent.
     */
    std::string get_agent_name() const override { return agent_name; }
    
    /**
     * @brief Executes an action on the environment.
     * @param action The action to execute.
     * @param args The arguments of the action.
     */
    void act_on_environment(const std::string& action, const std::vector<Term>& args) override;

    /** 
     * @brief Checks if an action has been started. 
     * @return True if an action has been started, false otherwise.
     */
    bool is_action_started() const override { return action_started; }
    
    /** 
     * @brief Checks if an action has been completed. 
     * @return True if an action has been completed, false otherwise.
     */
    bool is_action_completed() const override { return action_completed; }
    
    /** 
     * @brief Checks if an action has failed. 
     * @return True if an action has failed, false otherwise.
     */
    bool environment_action_failed() const override { return action_failed; }
    
    /** @brief Resets the action status.  */
    void reset_action_status() override { action_started = false; action_completed = false; action_failed = false; }

    /** @brief Sets the action started status. */
    void set_action_started(bool val) { action_started = val; }

    /** @brief Sets the action completed status. */
    void set_action_completed(bool val) { action_completed = val; }
    
    /** @brief Sets the action failed status. */
    void set_action_failed(bool val) { action_failed = val; }
    
    /** 
     * @brief Suspends the intention for a given time period.
     * @param ms The time period in milliseconds. 
     */
    void suspend_for(long long ms) override {
        auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        wake_up_time = now + ms;
    }

    // All of the following methods of the Intention class have been 
    // defined in "Agent.hpp" using "override".

    /** 
     * @brief Forwards the post_event request to the owner agent. 
     * @param e The event to post.
    */
    void post_event(const Event& e) override;

    /** 
     * @brief Queries the owner agent's Belief Base. 
     * @param query The query to execute on the Belief Base.
     * @return True if the query is satisfied, false otherwise.
     */
    bool check_belief(const Literal& query) const override;
    
    /** 
     * @brief Queries the owner agent's Belief Base. 
     * @param query The query to execute on the Belief Base.
     * @return std::vector<Substitution> List of all solutions found.
    */
    std::vector<Substitution> query_beliefs(const Literal& query) const override;

    /** 
     * @brief Adds a belief to the owner agent. 
     * @param functor The name of the fact.
     * @param args The arguments of the fact.
    */
    void add_belief(const std::string& functor, const std::vector<Term>& args) override;
    
    /** 
     * @brief Removes a belief from the owner agent. 
     * @param functor The name of the fact.
     * @param args The arguments of the fact.
    */
    void remove_belief(const std::string& functor, const std::vector<Term>& args) override;

    /** 
     * @brief Executes a custom function through the owner agent. 
     * @param name The name of the function.
     * @param args The arguments of the function.
     * @param subst The substitutions to apply to the function.
     * @return True if the function was executed successfully, false otherwise.
    */
    bool execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) override;

    /** 
     * @brief Removes an event from the owner agent's queue.
     * @param functor The name of the event functor to remove.
     * @return True if the event was removed.
    */
    bool drop_event(const std::string& functor) override;

    /** 
     * @brief Removes a goal/desire and cancels its active intentions.
     * @param functor The name of the goal to cancel.
     * @return True if the goal was removed.
    */
    bool drop_desire(const std::string& functor) override;

    /**
     * @brief Checks if there is an active goal with the given functor.
     * @param functor The functor to search for.
     * @param self Pointer to the self term (optional).
     * @return True if there is at least one active goal with the given functor.
    */
    bool has_active_goal(const std::string& functor, const void* self = nullptr) const override;

    /**
     * @brief Checks if there is a failed goal with the given functor.
     * @param functor The functor to search for.
     * @return True if there is at least one failed goal with the given functor.
    */
    bool has_failed_goal(const std::string& functor) const override;
};

} 

#endif
