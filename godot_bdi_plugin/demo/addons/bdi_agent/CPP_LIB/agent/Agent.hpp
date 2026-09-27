/** 
 * @file Agent.hpp
 * @brief Define the BDI Agent that is the core of the BDI system
 * 
 * This file contains the definition of the "Agent" class that is the core of the BDI system. 
 * It is responsible for managing the agent's beliefs, intentions, and plans. 
 * It also handles the communication between agents and the environment.
*/

#ifndef BDI_AGENT_HPP
#define BDI_AGENT_HPP

#include "Message.hpp"
#include "BeliefBase.hpp"
#include "Event.hpp"
#include "Intention.hpp"
#include "Plan.hpp"
#include "../resolution/Resolution.hpp"

#include <algorithm>
#include <deque>
#include <vector>
#include <set>
#include <mutex>
#include <shared_mutex>
#include <memory>
#include <iostream>
#include <unordered_map>
#include <functional>

namespace bdi {

class Agent {
    /* 
     * Agent is a friend class (a friend class is a class that has access to the 
     * private fields of another class) of Intention because it needs to access its 
     * private fields.
    */
    friend class Intention;

private:
    /*
     * @brief Agent name
    */
    std::string name;                   

    /*
     * @brief Agent's belief base, or agent memory
    */
    BeliefBase belief_base;             

    /*
     * @brief Agent's plan library
    */
    std::vector<std::unique_ptr<Plan>> plan_library;    
    
    /*
     * @brief Event queue, or agent working memory
    */
    std::deque<Event> event_queue;      

    /*
     * @brief mutex for the event queue
    */
    mutable std::mutex event_queue_mutex;
    
    /*
     * @brief vector of intentions
    */
    std::vector<std::unique_ptr<Intention>> intentions; 
    
    /*
     * @brief index of the next intention
    */
    size_t next_intention_idx = 0; 

    /*
     * @brief map of custom actions
    */
    std::unordered_map<std::string, CustomAction> custom_actions;       
    
    /*
     * @brief callback for environment actions
    */
    std::function<void(const std::string&, const std::vector<Term>&, Intention*)> env_action_callback; 
    
    /*
     * @brief resolution engine
    */
    ResolutionEngine resolution_engine; 
    
    /*
     * @brief set of failed goals
    */
    std::set<std::string> failed_goals;
    
    /*
     * @brief mailbox of the agent
    */
    std::deque<Message> mailbox;
    
    /*
     * @brief mutex for the mailbox
    */
    mutable std::mutex mailbox_mutex; 

    /*
     * @brief registry of all agents
    */
    static inline std::unordered_map<std::string, Agent*> directory;    
    
    /*
     * @brief mutex for the directory
    */
    static inline std::shared_mutex directory_mutex;                    

public:

    /*
     * @brief Agent constructor
     * @param n Agent name
    */
    Agent(std::string n) : name(std::move(n)) { 
        // Lock the directory to register the agent 
        {
            std::unique_lock<std::shared_mutex> lock(directory_mutex);
            directory[name] = this; 
        }

        // Set the resolution engine
        belief_base.setResolutionEngine(&resolution_engine);
        
        // Set the fact query callback 
        // The resolution engine needs a way to query the belief base
        resolution_engine.set_fact_query_cb([this](const Literal& lit, const Substitution& s) {
            return belief_base.query_facts(lit, s);
        });
    }

    /*
     * @brief Agent destructor
    */
    ~Agent() {
        // Lock the directory to remove the agent 
        std::unique_lock<std::shared_mutex> lock(directory_mutex);
        directory.erase(name);
    }

    /*
     * @brief Get an agent from the global directory by name
     * @param n Agent name
     * @return Agent pointer
    */
    static Agent* get_agent(const std::string& n) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        auto it = directory.find(n);
        return it != directory.end() ? it->second : nullptr;
    }

    /*
     * @brief Broadcast an event to all agents except the sender
     * @param e Event to broadcast
     * @param sender Sender name
    */
    static void broadcast_event(const Event& e, const std::string& sender) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        for (auto& pair : directory) {
            if (pair.first != sender) pair.second->postEvent(e);
        }
    }

    /*
     * @brief Get agent name
     * @return Agent name
    */
    std::string getName() const { return name; }
    
    /*
     * @brief Register a new plan in the plan library
     * @param p Plan to register
    */
    void registerPlan(Plan* p) { plan_library.emplace_back(p); }

    /*
     * @brief Post an event to the agent's event queue
     * @param e Event to post
    */
    void postEvent(const Event& e) {
        // If the event is a goal, clear the failed goals set 
        if (e.trigger_type == "+!" || e.trigger_type == "+?") {
            clearGoalFailed(e.literal.functor);
        }
        
        // Lock the event queue to add the event 
        std::lock_guard<std::mutex> lock(event_queue_mutex);
        event_queue.push_back(e);
    }

    /*
     * @brief Post a message to the agent's mailbox
     * @param msg Message to post
    */
    void postMessage(const Message& msg) {
        // Lock the mailbox to add the message 
        std::lock_guard<std::mutex> lock(mailbox_mutex);
        mailbox.push_back(msg);
    }

    /*
     * @brief Broadcast a message to all agents
     * @param msg Message to broadcast
    */
    static void broadcastMessage(const Message& msg) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        for (auto& pair : directory) {
            if (pair.first != msg.sender) pair.second->postMessage(msg);
        }
    }

    /*
     * @brief Check if the agent has an active goal
     * @param functor Goal functor
     * @param self Self pointer
     * @return True if the agent has an active goal, false otherwise
    */
    bool hasActiveGoal(const std::string& functor, const void* self = nullptr) const {
        {
            std::lock_guard<std::mutex> lock(const_cast<std::mutex&>(event_queue_mutex));
            for (const auto& e : event_queue) {
                if (e.literal.functor == functor) return true;
            }
        }
        for (const auto& intention : intentions) {
            if (intention.get() != self && intention->triggering_event.literal.functor == functor) return true;
        }
        return false;
    }

    /*
     * @brief Check if the agent has a failed goal
     * @param functor Goal functor
     * @return True if the agent has a failed goal, false otherwise
    */
    bool hasFailedGoal(const std::string& functor) const { return failed_goals.find(functor) != failed_goals.end(); }
    
    /*
     * @brief Mark a goal as failed
     * @param functor Goal functor
    */
    void markGoalFailed(const std::string& functor) { failed_goals.insert(functor); }

    /*
     * @brief Clear a failed goal
     * @param functor Goal functor
    */
    void clearGoalFailed(const std::string& functor) { failed_goals.erase(functor); }

    /*
     * @brief Get the agent's belief base
     * @return Belief base
    */
    BeliefBase& getBeliefBase() { return belief_base; }

    /*
     * @brief Get the agent's resolution engine
     * @return Resolution engine
    */
    ResolutionEngine& getResolutionEngine() { return resolution_engine; }

    /*
     * @brief Register a custom action
     * @param action_name Action name
     * @param action Action to register
    */
    void registerCustomAction(const std::string& action_name, CustomAction action) {
        custom_actions[action_name] = std::move(action);
    }

    /*
     * @brief Set the environment action callback
     * @param cb Callback to set
    */
    void setEnvActionCallback(std::function<void(const std::string&, const std::vector<Term>&, Intention*)> cb) {
        env_action_callback = std::move(cb);
    }

    /*
     * @brief Execute a custom action
     * @param action_name Action name
     * @param ctx Agent context
     * @param args Action arguments
     * @param subst Substitution
     * @return True if the action was executed, false otherwise
    */
    bool executeCustomAction(const std::string& action_name, AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
        auto it = custom_actions.find(action_name);
        if (it != custom_actions.end()) return it->second(ctx, args, subst); 
        std::cerr << "[Warning] Azione interna custom non trovata: " << action_name << std::endl;
        return false;
    }

    /*
     * @brief Execute a reasoning cycle
    */
    void reasoningCycle() {
        // Check the agent mailbox and look if 
        // there is something in it 
        Message msg;
        bool has_msg = false;
        {
            // Lock the mailbox to check if there is a message 
            // and move it to the belief base 
            std::lock_guard<std::mutex> lock(mailbox_mutex);
            if (!mailbox.empty()) {
                msg = std::move(mailbox.front());
                mailbox.pop_front();
                has_msg = true;
            }
        }

        // If there is a message, process it and set the message 
        // performative as the trigger type, or default to 
        // impossible to satisfy if not a valid performative 
        if (has_msg) {
            std::string trigger_type = "+!";
            if (msg.performative == "tell") trigger_type = "+";
            else if (msg.performative == "untell") trigger_type = "-";
            else if (msg.performative == "unachieve") trigger_type = "-!";
            else if (msg.performative == "askOne" || msg.performative == "askHow") trigger_type = "+?";

            // Update the belief base with the message content 
            // based on the message performative 
            if (msg.performative == "tell") {
                if (msg.content.is_literal()) {
                    Literal lit = msg.content.as_literal();
                    belief_base.add(lit.functor, lit.args);
                }
            } else if (msg.performative == "untell") {
                if (msg.content.is_literal()) {
                    Literal lit = msg.content.as_literal();
                    belief_base.remove(lit);
                }
            } else if (msg.performative == "askOne") {
                if (msg.content.is_literal()) {
                    Literal query_lit = msg.content.as_literal();
                    auto solutions = belief_base.query(query_lit);
                    for (auto sol : solutions) {
                        Literal result_lit = query_lit;
                        for (size_t i = 0; i < result_lit.args.size(); ++i) {
                            result_lit.args[i] = find_root(result_lit.args[i], sol);
                        }
                        Agent* sender_agent = Agent::get_agent(msg.sender);
                        if (sender_agent) {
                            sender_agent->postMessage(Message{ name, msg.sender, "tell", Term(result_lit) });
                        }
                    }
                }
            }

            if (msg.content.is_literal()) {
                Literal lit = msg.content.as_literal();
                postEvent(Event(trigger_type, lit.functor, lit.args));
            } else if (msg.content.is_string()) {
                postEvent(Event(trigger_type, msg.content.as_string(), {}));
            }
        }

        // 2. Event processing and plan selection
        Event e;
        bool has_event = false;
        {
            std::lock_guard<std::mutex> lock(event_queue_mutex);
            if (!event_queue.empty()) {
                e = std::move(event_queue.front());
                event_queue.pop_front();
                has_event = true;
            }
        }

        // If there is an event, we try to find a plan that matches it 
        // NB all the performative type of event (if we can consider it)
        // are in the format +!, -!, +?, -?, !? are already filtered when 
        // we match the plan with the event, so it's not necessary to 
        // filter them again like we do in the mailbox.
        if (has_event) {
            std::vector<std::pair<Plan*, Substitution>> rel_plans;
            
            // check if the plan_name with the trigger type 
            // exist inside the agent, if it so add to the relevant plan
            for (const auto& p : plan_library) {
                Substitution subst;
                if (p->match(e, subst)) {
                    rel_plans.push_back({p.get(), std::move(subst)});
                }
            }

            // check if the context is satisfied for the current event 
            // if it is, we create the intention and we break the loop
            // because we only need to trigger one plan for each event
            for (auto& pair : rel_plans) {
                Plan* p = pair.first;
                Substitution subst = pair.second;
                if (p->check_context(subst, belief_base)) {
                    {
                        std::lock_guard<std::mutex> lock(global_io_mutex);
                        std::cout << "[" << name << "] Triggered plan for: " << e.literal.functor << std::endl;
                    }
                    intentions.push_back(std::make_unique<Intention>(name, p->clone(), std::move(subst), this, e));
                    break;
                }
            }
        }

        // Execute intentions, if there are, in a round-robin fashion  
        // where we execute one step of an intention at a time 
        if (!intentions.empty()) {
            if (next_intention_idx >= intentions.size()) next_intention_idx = 0;
            auto& intention = intentions[next_intention_idx];
            
            ExecutionStatus status = intention->run_step();

            if (status == ExecutionStatus::SUCCESS || status == ExecutionStatus::FAILED) {
                if (status == ExecutionStatus::FAILED) {
                    markGoalFailed(intention->triggering_event.literal.functor);
                    if (intention->triggering_event.trigger_type == "+!") {
                        postEvent(Event("-!", intention->triggering_event.literal));
                    } else if (intention->triggering_event.trigger_type == "+?") {
                        postEvent(Event("-?", intention->triggering_event.literal));
                    }
                }
                intentions.erase(intentions.begin() + next_intention_idx);
            } else if (status == ExecutionStatus::RUNNING || status == ExecutionStatus::SUSPENDED) {
                next_intention_idx++;
            }
        }
    }

    /** 
     * @brief Delete an event with the given functor from the event queue.
     * @param functor The functor of the event to delete.
     */
    void dropEvent(const std::string& functor) {
        std::lock_guard<std::mutex> lock(event_queue_mutex);
        auto it = std::remove_if(event_queue.begin(), event_queue.end(), [&](const Event& e) {
            return e.literal.functor == functor;
        });
        event_queue.erase(it, event_queue.end());
    }

    /** 
     * @brief Drop a desire (goal) and eliminate its associated active intentions.
     * @param functor The functor of the desire to drop.
     */
    void dropDesire(const std::string& functor) {
        dropEvent(functor);
        belief_base.remove(Literal(functor, {}));
        auto it = std::remove_if(intentions.begin(), intentions.end(), [&](const std::unique_ptr<Intention>& inst) {
            return inst->triggering_event.literal.functor == functor;
        });
        intentions.erase(it, intentions.end());
    }
};

/*
 * @brief Posts an event to the agent's event queue
 * @param e event to be posted
*/
inline void Intention::post_event(const Event& e) { owner->postEvent(e); }

/*
 * @brief Checks if a belief exists in the agent's belief base
 * @param query query to be checked
*/
inline bool Intention::check_belief(const Literal& query) const { return owner->getBeliefBase().contains(query); }

/*
 * @brief Queries the agent's belief base
 * @param query query to be queried
*/
inline std::vector<Substitution> Intention::query_beliefs(const Literal& query) const { return owner->getBeliefBase().query(query); }

/*
 * @brief Adds a belief to the agent's belief base
 * @param functor functor of the belief
 * @param args arguments of the belief
*/
inline void Intention::add_belief(const std::string& functor, const std::vector<Term>& args) { 
    owner->getBeliefBase().add(functor, args); 
    owner->postEvent(Event("+", functor, args));
}

/*
 * @brief Removes a belief from the agent's belief base
 * @param functor functor of the belief
 * @param args arguments of the belief
*/
inline void Intention::remove_belief(const std::string& functor, const std::vector<Term>& args) { 
    owner->getBeliefBase().remove(Literal(functor, args)); 
    owner->postEvent(Event("-", functor, args));
}

/*
 * @brief Executes a custom action in the game world
 * @param name name of the action
 * @param args vector of Terms
 * @param subst Substitution
*/
inline bool Intention::execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) { 
    return owner->executeCustomAction(name, *this, args, subst); 
}

/*
 * @brief Drops an event from the agent's event queue
 * @param functor functor of the event
*/
inline bool Intention::drop_event(const std::string& functor) { 
    if (owner) { owner->dropEvent(functor); return true; } 
    return false; 
}

/*
 * @brief Drops a desire (goal) from the agent's desire set
 * @param functor functor of the desire
*/
inline bool Intention::drop_desire(const std::string& functor) { 
    if (owner) { owner->dropDesire(functor); return true; } 
    return false; 
}

/*
 * @brief Checks if an agent has an active goal
 * @param functor functor of the goal
 * @param self pointer to the intention
*/
inline bool Intention::has_active_goal(const std::string& functor, const void* self) const { 
    if (owner) return owner->hasActiveGoal(functor, self ? self : this); 
    return false; 
}

/*
 * @brief Checks if an agent has a failed goal
 * @param functor functor of the goal
*/
inline bool Intention::has_failed_goal(const std::string& functor) const { 
    if (owner) return owner->hasFailedGoal(functor); 
    return false; 
}

/**
 * @brief Executes a custom action in the game world
 * @param action name of the action
 * @param args vector of Terms
 */
inline void Intention::act_on_environment(const std::string& action, const std::vector<Term>& args) {
    if (owner && owner->env_action_callback) {
        action_started = true;
        action_completed = false;
        action_failed = false;
        owner->env_action_callback(action, args, this);
    } else {
        {
            std::lock_guard<std::mutex> lock(global_io_mutex);
            std::cout << "[" << agent_name << "] Executing external action: " << action << std::endl;
        }
        action_started = true;
        action_completed = true;
        action_failed = false;
    }
}

/*
 * @brief Sends a message to another agent 
 * @param ctx AgentContext
 * @param args vector of Terms 
 * @param subst Substitution 
*/
inline bool action_send(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Check if the args arguments have the following parts:
    // receiver: who receive the message
    // performative: what is the message's performative
    // content: what is the message's content
    if (args.size() < 3) return false;
    std::string receiver = find_root(args[0], subst).as_string();
    std::string performative = find_root(args[1], subst).as_string();
    Term content = find_root(args[2], subst);

    {
        // Lock the global io system to prvent two 
        // or more agents from writing in the console at the same time
        std::lock_guard<std::mutex> lock(global_io_mutex);
        std::cout << "[SEND] Da: " << ctx.get_agent_name() << " A: " << receiver 
                  << " Perf: " << performative << " Contenuto: " << content.to_string() << std::endl;
    }

    // Take the receiver agent
    Agent* target = Agent::get_agent(receiver);

    // If the target agent exists, post the message to its event queueb
    if (target) {
        Message msg{ ctx.get_agent_name(), receiver, performative, content };
        target->postMessage(msg);
    }
    return true;
}

/* 
 * @brief Sends a message to all other agents 
 * @param ctx AgentContext
 * @param args vector of Terms 
 * @param subst Substitution 
*/
inline bool action_broadcast(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    // Check if the args arguments have the following parts:
    // performative: what is the message's performative
    // content: what is the message's content
    if (args.size() < 2) return false;
    std::string performative = find_root(args[0], subst).as_string();
    Term content = find_root(args[1], subst);

    // Lock the global io system to prvent two 
    // or more agents from writing in the console at the same time
    {
        std::lock_guard<std::mutex> lock(global_io_mutex);
        std::cout << "[BROADCAST] Da: " << ctx.get_agent_name() << " Perf: " << performative 
                  << " Contenuto: " << content.to_string() << std::endl;
    }

    // Create the message and broadcast it to all agents
    Message msg{ ctx.get_agent_name(), "", performative, content };
    Agent::broadcastMessage(msg);

    return true;
}

} 

#endif
