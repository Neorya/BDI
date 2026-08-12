/**
 * @file Agent.hpp
 * @brief Definizione del motore principale dell'agente BDI.
 * 
 * Contiene la classe "Agent", il cervello dell'agente BDI che coordina 
 * BeliefBase, Plan Library, Event Queue e Intentions.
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

/**
 * @class Agent
 * @brief Rappresenta un agente BDI completo.
 * 
 * L'agente coordina tutti i sottosistemi principali dell'architettura BDI:
 * - **Credenze (Beliefs)**: Gestite dalla `BeliefBase`, memorizzano lo stato del mondo percepito.
 * - **Libreria dei Piani (Plan Library)**: Un catalogo di oggetti `Plan` (strategie per rispondere a eventi).
 * - **Coda degli Eventi (Event Queue)**: Gli stimoli interni o esterni, processati FIFO.
 * - **Intenzioni (Intentions)**: Lo stato di esecuzione attiva dei piani.
 * 
 * La responsabilità principale di `Agent` è eseguire il metodo `reasoningCycle()`.
 */
class Agent {
    friend class Intention;

private:
    std::string name;                                                   ///< Nome dell'agente
    BeliefBase belief_base;                                             ///< Database delle credenze/fatti dell'agente
    std::vector<std::unique_ptr<Plan>> plan_library;                    ///< Catalogo dei piani disponibili
    std::deque<Event> event_queue;                                      ///< Coda FIFO degli eventi da gestire
    mutable std::mutex event_queue_mutex;                               ///< Mutex per l'accesso thread-safe alla coda eventi
    std::vector<std::unique_ptr<Intention>> intentions;                 ///< Piani attivi in corso di esecuzione
    size_t next_intention_idx = 0;                                      ///< Indice per la selezione round-robin delle intenzioni
    std::unordered_map<std::string, CustomAction> custom_actions;       ///< Registro delle funzioni custom
    std::function<void(const std::string&, const std::vector<Term>&, Intention*)> env_action_callback; ///< Callback azioni ambientali
    ResolutionEngine resolution_engine;                                 ///< Motore di risoluzione logica Prolog-style
    std::set<std::string> failed_goals;                                 ///< Funtori dei goal falliti durante l'esecuzione
    std::deque<Message> mailbox;                                         ///< Coda FIFO dei messaggi ricevuti
    mutable std::mutex mailbox_mutex;                                   ///< Mutex per l'accesso thread-safe alla mailbox

    static inline std::unordered_map<std::string, Agent*> directory;    ///< Registro globale statico degli agenti
    static inline std::shared_mutex directory_mutex;                    ///< Mutex condiviso per la gestione del registro

public:
    // --- Lifecycle & Registry ---

    /**
     * @brief Costruttore dell'agente.
     * @param n Il nome dell'agente.
     */
    Agent(std::string n) : name(std::move(n)) { 
        {
            std::unique_lock<std::shared_mutex> lock(directory_mutex);
            directory[name] = this; 
        }
        belief_base.setResolutionEngine(&resolution_engine);
        resolution_engine.set_fact_query_cb([this](const Literal& lit, const Substitution& s) {
            return belief_base.query_facts(lit, s);
        });
    }

    ~Agent() {
        std::unique_lock<std::shared_mutex> lock(directory_mutex);
        directory.erase(name);
    }

    /** @brief Recupera un agente dal registro globale tramite nome. */
    static Agent* get_agent(const std::string& n) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        auto it = directory.find(n);
        return it != directory.end() ? it->second : nullptr;
    }

    /** @brief Invia un evento in broadcast a tutti gli agenti fuorché il mittente. */
    static void broadcast_event(const Event& e, const std::string& sender) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        for (auto& pair : directory) {
            if (pair.first != sender) pair.second->postEvent(e);
        }
    }

    /** @brief Restituisce il nome dell'agente. */
    std::string getName() const { return name; }
    
    /** @brief Registra un nuovo piano nella libreria dei piani. */
    void registerPlan(Plan* p) { plan_library.emplace_back(p); }
    
    // --- Messaging & Event Management ---

    /** @brief Inserisce un evento nella coda FIFO dell'agente. */
    void postEvent(const Event& e) {
        if (e.trigger_type == "+!" || e.trigger_type == "+?") {
            clearGoalFailed(e.literal.functor);
        }
        std::lock_guard<std::mutex> lock(event_queue_mutex);
        event_queue.push_back(e);
    }

    /** @brief Inserisce un messaggio nella mailbox dell'agente. */
    void postMessage(const Message& msg) {
        std::lock_guard<std::mutex> lock(mailbox_mutex);
        mailbox.push_back(msg);
    }

    /** @brief Invia un messaggio in broadcast a tutti gli agenti. */
    static void broadcastMessage(const Message& msg) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        for (auto& pair : directory) {
            if (pair.first != msg.sender) pair.second->postMessage(msg);
        }
    }

    /** @brief Verifica se l'agente ha un obiettivo attivo. */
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

    bool hasFailedGoal(const std::string& functor) const { return failed_goals.find(functor) != failed_goals.end(); }
    void markGoalFailed(const std::string& functor) { failed_goals.insert(functor); }
    void clearGoalFailed(const std::string& functor) { failed_goals.erase(functor); }

    // --- Core Accessors ---

    BeliefBase& getBeliefBase() { return belief_base; }
    ResolutionEngine& getResolutionEngine() { return resolution_engine; }

    // --- Custom Actions & Callbacks ---

    void registerCustomAction(const std::string& action_name, CustomAction action) {
        custom_actions[action_name] = std::move(action);
    }

    void setEnvActionCallback(std::function<void(const std::string&, const std::vector<Term>&, Intention*)> cb) {
        env_action_callback = std::move(cb);
    }

    bool executeCustomAction(const std::string& action_name, AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
        auto it = custom_actions.find(action_name);
        if (it != custom_actions.end()) return it->second(ctx, args, subst); 
        std::cerr << "[Warning] Azione interna custom non trovata: " << action_name << std::endl;
        return false;
    }

    // --- Reasoning Engine ---

    /** @brief Esegue un singolo tick del ciclo di ragionamento BDI. */
    void reasoningCycle() {
        // 1. Processo Messaggi (Mailbox -> Belief Base & Event Queue)
        Message msg;
        bool has_msg = false;
        {
            std::lock_guard<std::mutex> lock(mailbox_mutex);
            if (!mailbox.empty()) {
                msg = std::move(mailbox.front());
                mailbox.pop_front();
                has_msg = true;
            }
        }

        if (has_msg) {
            std::string trigger_type = "+!";
            if (msg.performative == "tell") trigger_type = "+";
            else if (msg.performative == "untell") trigger_type = "-";
            else if (msg.performative == "unachieve") trigger_type = "-!";
            else if (msg.performative == "askOne" || msg.performative == "askHow") trigger_type = "+?";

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

        // 2. Processo Eventi e selezione Piani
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
 
        if (has_event) {
            std::vector<std::pair<Plan*, Substitution>> rel_plans;
            for (const auto& p : plan_library) {
                Substitution subst;
                if (p->match(e, subst)) {
                    rel_plans.push_back({p.get(), std::move(subst)});
                }
            }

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

        // 3. Esecuzione Intenzioni (Round-Robin)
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

    /** @brief Elimina un evento dalla coda eventi tramite funtore. */
    void dropEvent(const std::string& functor) {
        std::lock_guard<std::mutex> lock(event_queue_mutex);
        auto it = std::remove_if(event_queue.begin(), event_queue.end(), [&](const Event& e) {
            return e.literal.functor == functor;
        });
        event_queue.erase(it, event_queue.end());
    }

    /** @brief Elimina un desiderio (obiettivo) ed elimina le relative intenzioni attive. */
    void dropDesire(const std::string& functor) {
        dropEvent(functor);
        belief_base.remove(Literal(functor, {}));
        auto it = std::remove_if(intentions.begin(), intentions.end(), [&](const std::unique_ptr<Intention>& inst) {
            return inst->triggering_event.literal.functor == functor;
        });
        intentions.erase(it, intentions.end());
    }
};

// ============================================================================
// Implementazioni Inline dei metodi di Intention
// ============================================================================

inline void Intention::post_event(const Event& e) { owner->postEvent(e); }
inline bool Intention::check_belief(const Literal& query) const { return owner->getBeliefBase().contains(query); }
inline std::vector<Substitution> Intention::query_beliefs(const Literal& query) const { return owner->getBeliefBase().query(query); }

inline void Intention::add_belief(const std::string& functor, const std::vector<Term>& args) { 
    owner->getBeliefBase().add(functor, args); 
    owner->postEvent(Event("+", functor, args));
}

inline void Intention::remove_belief(const std::string& functor, const std::vector<Term>& args) { 
    owner->getBeliefBase().remove(Literal(functor, args)); 
    owner->postEvent(Event("-", functor, args));
}

inline bool Intention::execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) { 
    return owner->executeCustomAction(name, *this, args, subst); 
}
inline bool Intention::drop_event(const std::string& functor) { 
    if (owner) { owner->dropEvent(functor); return true; } 
    return false; 
}
inline bool Intention::drop_desire(const std::string& functor) { 
    if (owner) { owner->dropDesire(functor); return true; } 
    return false; 
}
inline bool Intention::has_active_goal(const std::string& functor, const void* self) const { 
    if (owner) return owner->hasActiveGoal(functor, self ? self : this); 
    return false; 
}
inline bool Intention::has_failed_goal(const std::string& functor) const { 
    if (owner) return owner->hasFailedGoal(functor); 
    return false; 
}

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

// ============================================================================
// Azioni Interne Standard (.send, .broadcast)
// ============================================================================

inline bool action_send(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 3) return false;

    std::string receiver = find_root(args[0], subst).as_string();
    std::string performative = find_root(args[1], subst).as_string();
    Term content = find_root(args[2], subst);

    {
        std::lock_guard<std::mutex> lock(global_io_mutex);
        std::cout << "[SEND] Da: " << ctx.get_agent_name() << " A: " << receiver 
                  << " Perf: " << performative << " Contenuto: " << content.to_string() << std::endl;
    }

    Agent* target = Agent::get_agent(receiver);
    if (target) {
        Message msg{ ctx.get_agent_name(), receiver, performative, content };
        target->postMessage(msg);
    }
    return true;
}

inline bool action_broadcast(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;

    std::string performative = find_root(args[0], subst).as_string();
    Term content = find_root(args[1], subst);

    {
        std::lock_guard<std::mutex> lock(global_io_mutex);
        std::cout << "[BROADCAST] Da: " << ctx.get_agent_name() << " Perf: " << performative 
                  << " Contenuto: " << content.to_string() << std::endl;
    }

    Message msg{ ctx.get_agent_name(), "", performative, content };
    Agent::broadcastMessage(msg);

    return true;
}

} // namespace bdi

#endif
