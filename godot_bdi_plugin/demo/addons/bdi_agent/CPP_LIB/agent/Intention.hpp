/**
 * @file Intention.hpp
 * @brief Gestione delle intenzioni.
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
    /** 
     * @var agent_name 
     * @brief Nome dell'agente proprietario dell'intenzione
    */
    std::string agent_name;        

    /** 
     * @var plan 
     * @brief Puntatore all'istanza del piano in fase di esecuzione
    */
    std::vector<std::unique_ptr<Plan>> plan_stack;    

    /** 
     * @var owner 
     * @brief Puntatore all'agente proprietario per l'accesso a BB e coda eventi
    */
    Agent* owner;                  

    /** 
     * @var action_started 
     * @brief Indica se un'azione è stata avviata
    */
    bool action_started = false;   

    /** 
     * @var action_completed 
     * @brief Indica se un'azione è stata completata
    */
    bool action_completed = false; 

    /** 
     * @var action_failed 
     * @brief Indica se un'azione è fallita
    */
    bool action_failed = false;

    /** 
     * @var wake_up_time 
     * @brief Tempo in cui l'intenzione deve essere risvegliata
    */
    long long wake_up_time = 0;    

public:
    /** 
     * @var subst 
     * @brief Stack delle variabili locali a questa intenzione
    */
    Substitution subst;
    
    /** 
     * @var triggering_event 
     * @brief L'evento che ha scatenato questo piano
    */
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
        : agent_name(std::move(name)), owner(a), subst(std::move(s)), triggering_event(std::move(trig)) {
            plan_stack.push_back(p);
        }

    
    /*
    * @brief Aggiunge un piano allo stack dei piani da eseguire.
    * @param sub_plan Il piano da aggiungere allo stack.
    */
    void push_subgoal(std::unique_ptr<Plan> sub_plan) { plan_stack.push_back(sub_plan); }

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
        
        // Se lo stack dei piani è vuoto termina
        if (plan_stack.empty()) return ExecutionStatus::SUCCESS;
        
        // Se lo stack dei piani non è vuoto, esegue il piano corrente
        ExecutionStatus status = plan_stack.back()->execute_step(subst, *this);
        
        // Se il piano corrente è terminato, rimuove lo stack dei piani
        if (status == ExecutionStatus::SUCCESS || status == ExecutionStatus::FAILED) {
            plan_stack.pop_back();
            
            // Se il plan degli stack è vuoto allora l'intenzione padre è di nuovo in cima
            if(plan_stack.empty()) return ExecutionStatus::SUCCESS;
            else return ExecutionStatus::RUNNING;

        } else if(status == ExecutionStatus::FAILED) {
            plan_stack.pop_back();
            return ExecutionStatus::FAILED;
        }

        return status;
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

    /** 
        @brief Controlla se un'azione è stata avviata. 
        @return True se un'azione è stata avviata, false altrimenti.
    */
    bool is_action_started() const override { return action_started; }
    
    /** 
        @brief Controlla se un'azione è stata completata. 
        @return True se un'azione è stata completata, false altrimenti.
    */
    bool is_action_completed() const override { return action_completed; }
    
    /** 
        @brief Controlla se un'azione è fallita. 
        @return True se un'azione è fallita, false altrimenti.
    */
    bool environment_action_failed() const override { return action_failed; }
    
    /** @brief Resetta lo stato dell'azione.  */
    void reset_action_status() override { action_started = false; action_completed = false; action_failed = false; }

    /** @brief Imposta lo stato di avvio di un'azione. */
    void set_action_started(bool val) { action_started = val; }

    /** @brief Imposta lo stato di completamento di un'azione. */
    void set_action_completed(bool val) { action_completed = val; }
    
    /** @brief Imposta lo stato di fallimento di un'azione. */
    void set_action_failed(bool val) { action_failed = val; }
    
    /** @brief Sospende l'intenzione per un determinato periodo di tempo. */
    void suspend_for(long long ms) override {
        auto now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
        wake_up_time = now + ms;
    }

    // Tutte i seguenti metodi della classe Intention sono stati 
    // definiti in "Agent.hpp" tramite l'utilizzo di "override".

    /** 
     * @brief Inoltra la richiesta di post_event all'agente proprietario. 
     * @param e L'evento da postare.
    */
    void post_event(const Event& e) override;

    /** 
        @brief Consulta la Belief Base dell'agente proprietario. 
        @param query La query da eseguire sulla Belief Base.
        @return True se la query è soddisfatta, false altrimenti.
    */
    bool check_belief(const Literal& query) const override;
    
    /** 
     * @brief Esegue una query sulla Belief Base dell'agente proprietario. 
     * @param query La query da eseguire sulla Belief Base.
     * @return std::vector<Substitution> Lista di tutte le soluzioni trovate.
    */
    std::vector<Substitution> query_beliefs(const Literal& query) const override;

    /** 
     * @brief Aggiunge una credenza all'agente proprietario. 
     * @param functor Il nome del fatto.
     * @param args Gli argomenti del fatto.
    */
    void add_belief(const std::string& functor, const std::vector<Term>& args) override;
    
    /** 
     * @brief Rimuove una credenza dall'agente proprietario. 
     * @param functor Il nome del fatto.
     * @param args Gli argomenti del fatto.
    */
    void remove_belief(const std::string& functor, const std::vector<Term>& args) override;

    /** 
     * @brief Esegue una funzione custom tramite l'agente proprietario. 
     * @param name Il nome della funzione.
     * @param args Gli argomenti della funzione.
     * @param subst Le sostituzioni da applicare alla funzione.
     * @return True se la funzione è stata eseguita con successo, false altrimenti.
    */
    bool execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) override;

    /** 
     * @brief Rimuove un evento dalla coda dell'agente proprietario.
     * @param functor Nome del funtore dell'evento da rimuovere.
     * @return True se l'evento è stato rimosso.
    */
    bool drop_event(const std::string& functor) override;

    /** 
     * @brief Rimuove un obiettivo/desiderio e ne cancella le intenzioni attive.
     * @param functor Nome dell'obiettivo da cancellare.
     * @return True se l'obiettivo è stato rimosso.
    */
    bool drop_desire(const std::string& functor) override;

    /**
     * @brief Controlla se c'è un obiettivo attivo con il dato funtore.
     * @param functor Il funtore da cercare.
     * @return True se c'è almeno un obiettivo attivo con il dato funtore.
    */
    bool has_active_goal(const std::string& functor, const void* self = nullptr) const override;

    /**
     * @brief Controlla se c'è un obiettivo fallito con il dato funtore.
     * @param functor Il funtore da cercare.
     * @return True se c'è almeno un obiettivo fallito con il dato funtore.
    */
    bool has_failed_goal(const std::string& functor) const override;
};

} 

#endif
