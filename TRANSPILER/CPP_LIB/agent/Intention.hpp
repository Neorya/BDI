/**
 * @file Intention.hpp
 * @brief Gestione delle intenzioni (piani in esecuzione).
 */

#ifndef BDI_INTENTION_HPP
#define BDI_INTENTION_HPP

#include "AgentContext.hpp"
#include "Plan.hpp"
#include <memory>
#include <iostream>
#include <chrono>

namespace bdi {

class Agent; // Dichiarazione preventiva per evitare inclusione circolare

/**
 * @class Intention
 * @brief Rappresenta un'istanza attiva di un piano in fase di esecuzione.
 * 
 * Quando l'agente sceglie di eseguire un piano per rispondere a un evento,
 * crea un'Intention. L'Intention memorizza il contesto di esecuzione locale,
 * come il programma pointer (passo corrente) e le variabili logiche unificate (Substitution).
 * 
 * Implementa l'interfaccia AgentContext per fornire al piano in esecuzione 
 * un accesso protetto e limitato per interagire con l'agente proprietario 
 * (es. querying della Belief Base o esecuzione di azioni sull'ambiente).
 */
class Intention : public AgentContext {
private:
    // Nome dell'agente proprietario dell'intenzione
    std::string agent_name;        

    // Il piano in esecuzione
    std::unique_ptr<Plan> plan;    

    // Puntatore all'agente per l'accesso a BB e coda eventi
    Agent* owner;                  

    // Stato interno per la gestione delle azioni asincrone
    bool action_started = false;   

    // Stato interno per la gestione delle azioni asincrone
    bool action_completed = false; 

    // Stato interno per la gestione delle azioni asincrone
    bool action_failed = false;

    // Stato interno per la gestione delle azioni asincrone
    long long wake_up_time = 0;    

public:
    // Stack delle variabili locali a questa intenzione
    Substitution subst;
    
    // L'evento che ha scatenato questo piano
    Event triggering_event;

    /**
     * @brief Costruttore dell'intenzione.
     * @param name Nome dell'agente.
     * @param p Puntatore unico al piano da eseguire.
     * @param s Sostituzioni iniziali (dal match del trigger).
     * @param a Puntatore all'agente che possiede l'intenzione.
     * @param trig L'evento trigger originale (usato per -!goal).
     */
    Intention(std::string name, std::unique_ptr<Plan> p, Substitution s, Agent* a, Event trig) 
        : agent_name(std::move(name)), plan(std::move(p)), owner(a), subst(std::move(s)), triggering_event(std::move(trig)) {}

    /** @brief Esegue il passo corrente del piano. */
    ExecutionStatus run_step() {
        // Se l'intenzione è sospesa, controlla se è tempo di risvegliarla
        // Se è tempo di risvegliarla, risvegliala e ritorna RUNNING
        // Se non è tempo di risvegliarla, continua a sospenderla e ritorna SUSPENDED
        // Se l'intenzione non è sospesa, esegue il passo corrente del piano e ritorna il risultato dell'esecuzione
        if (wake_up_time > 0) {
            auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
            if (now < wake_up_time) return ExecutionStatus::SUSPENDED;
            wake_up_time = 0;
        }
        return plan->execute_step(subst, *this);
    }

    /*
    * @brief Restituisce il nome dell'agente proprietario.
    * @return Il nome dell'agente proprietario.
    */
    std::string get_agent_name() const override { return agent_name; }
    
    /*
    * @brief Esegue un'azione nell'ambiente.
    * @param action L'azione da eseguire.
    * @param args Gli argomenti dell'azione.
    */
    void act_on_environment(const std::string& action, const std::vector<Term>& args) override;

    bool is_action_started() const override { return action_started; }
    bool is_action_completed() const override { return action_completed; }
    bool environment_action_failed() const override { return action_failed; }
    void reset_action_status() override { action_started = false; action_completed = false; action_failed = false; }

    void set_action_started(bool val) { action_started = val; }
    void set_action_completed(bool val) { action_completed = val; }
    void set_action_failed(bool val) { action_failed = val; }
    
    void suspend_for(long long ms) override {
        auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        wake_up_time = now + ms;
    }

    // Tutte i seguenti metodi della classe Intention sono stati 
    // definiti in "Agent.hpp" tramite l'utilizzo di "override".

    /** @brief Inoltra la richiesta di post_event all'agente proprietario. */
    void post_event(const Event& e) override;

    /** @brief Consulta la Belief Base dell'agente proprietario. */
    bool check_belief(const Literal& query) const override;
    
    /** @brief Esegue una query sulla Belief Base dell'agente proprietario. */
    std::vector<Substitution> query_beliefs(const Literal& query) const override;

    /** @brief Aggiunge una credenza all'agente proprietario. */
    void add_belief(const std::string& functor, const std::vector<Term>& args) override;
    
    /** @brief Rimuove una credenza dall'agente proprietario. */
    void remove_belief(const std::string& functor, const std::vector<Term>& args) override;

    /** @brief Esegue una funzione custom tramite l'agente proprietario. */
    bool execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) override;
};

} 

#endif
