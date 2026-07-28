/**
 * @file Agent.hpp
 * @brief Definizione del motore principale dell'agente BDI.
 * 
 * Questo file contiene la classe "Agent", che è il cervello
 * dell'agente. 
 * La classe Agent contiene le tre parti basiche di un sistema 
 * BDI, ovvero i Belief dell'agente, i Piani che l'agente può eseguire, 
 * e gli Eventi che l'agente deve gestire.
 */

#ifndef BDI_AGENT_HPP
#define BDI_AGENT_HPP

#include "BeliefBase.hpp"
#include "Event.hpp"
#include "Intention.hpp"
#include "Plan.hpp"
#include "../resolution/Resolution.hpp"
#include <algorithm>
#include <deque>
#include <vector>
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
 * - **Libreria dei Piani (Plan Library)**: Un catalogo di oggetti `Plan`, ossia le strategie per rispondere a eventi o raggiungere obiettivi.
 * - **Coda degli Eventi (Event Queue)**: Gli stimoli interni o esterni, processati rigorosamente FIFO.
 * - **Intenzioni (Intentions)**: Lo stato di esecuzione attiva dei piani.
 * 
 * La responsabilità principale di `Agent` è eseguire il metodo `reasoningCycle()`, 
 * che ad ogni tick preleva eventi, seleziona i piani applicabili e avanza l'esecuzione 
 * di un'intenzione alla volta in modo round-robin.
 */
class Agent {
    friend class Intention;
private:
    /** 
     * @var name 
     * @brief Il nome dell'agente 
    */
    std::string name;                                 

    /** 
     * @var belief_base 
     * @brief Il database che contiene i vari belief o fatti noti all'agente 
    */ 
    BeliefBase belief_base;                           

    /** 
     * @var plan_library 
     * @brief Il "manuale di istruzioni": l'elenco di tutti i piani disponibili all'interno dell'agente
    */
    std::vector<std::unique_ptr<Plan>> plan_library;  

    /** 
     * @var event_queue 
     * @brief La coda FIFO degli eventi da gestire
    */
    std::deque<Event> event_queue;                    

    /** 
     * @var event_queue_mutex 
     * @brief Mutex per garantire l'accesso thread-safe alla coda degli eventi
    */
    mutable std::mutex event_queue_mutex;

    /** 
     * @var intentions 
     * @brief La lista dei vari piani scelti in corso di esecuzione passo dopo passo
    */
    std::vector<std::unique_ptr<Intention>> intentions; 

    /** 
     * @var next_intention_idx 
     * @brief Indice per la selezione round-robin dell'intenzione corrente da eseguire
    */
    size_t next_intention_idx = 0;                    

    /** 
     * @var custom_actions 
     * @brief Registro delle funzioni custom dell'utente
    */
    std::unordered_map<std::string, CustomAction> custom_actions;

    /** 
     * @var env_action_callback 
     * @brief Callback per le azioni ambientali/esterne
    */
    std::function<void(const std::string&, const std::vector<Term>&, Intention*)> env_action_callback;

    /** 
     * @var resolution_engine 
     * @brief Motore di risoluzione per le regole logiche Prolog-style
    */
    ResolutionEngine resolution_engine;

    /** 
     * @var directory 
     * @brief Registro globale statico delle istanze degli agenti (nome -> Agent*)
    */
    static inline std::unordered_map<std::string, Agent*> directory;

    /** 
     * @var directory_mutex 
     * @brief Mutex condiviso per la gestione thread-safe del registro degli agenti
    */
    static inline std::shared_mutex directory_mutex;

public:
    /** 
     * @brief Costruttore dell'agente. 
     * @param n Il nome che vogliamo dare a questo agente.
     * Quando creiamo un agente, gli si da semplicemente un nome per iniziare.
     * Per poi quanto riguarda l'aggiunta di belief e piani questo avverrà in una fase successiva
     * tramite l'utilizzo di appositi metodi. 
     */
    Agent(std::string n) : name(std::move(n)) { 
        {
            // Si aggiunge alla directory il nome del nuovo 
            // agente e lo si fa puntare all'agente creato. 
            // Ovviamente per farlo serve far si che prima la 
            // risorsa directory sia lokkata
            std::unique_lock<std::shared_mutex> lock(directory_mutex);
            directory[name] = this; 
        }
        
        // Collega BeliefBase e ResolutionEngine
        belief_base.setResolutionEngine(&resolution_engine);
        
        // Permette al ResolutionEngine di interrogare i fatti puri della BeliefBase
        resolution_engine.set_fact_query_cb([this](const Literal& lit, const Substitution& s) {
            return belief_base.query_facts(lit, s);
        });
    }
    ~Agent() {
        // Nel momento della distruzione dell'agente viene rimosso
        // dalla directory per evitare che ci siano riferimenti nulli 
        std::unique_lock<std::shared_mutex> lock(directory_mutex);
        directory.erase(name);
    }

    /** @brief Recupera un agente dalla matrice condivisa tra gli tramite nome. 
      * @param n Il nome dell'agente da recuperare. 
      * @return Un puntatore all'agente se trovato, altrimenti nullptr. 
    */
    static Agent* get_agent(const std::string& n) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        auto it = directory.find(n);
        return it != directory.end() ? it->second : nullptr;
    }

    /** 
        @brief Invia in broadcast un evento a tutti gli agenti 
        presenti all'interno della unordered_map, tranne il mittente. 
        Questo metodo viene utilizzato quando un agente deve comunicare un evento
        a tutti gli altri agenti.
        @param e L'evento da inviare. 
        @param sender Il nome del mittente.
    */
    static void broadcast_event(const Event& e, const std::string& sender) {
        std::shared_lock<std::shared_mutex> lock(directory_mutex);
        for (auto& pair : directory) if (pair.first != sender) pair.second->postEvent(e);
    }

    /** 
     * @brief Restituisce il nome dell'agente. 
     * @return Il nome dell'agente. 
     */
    std::string getName() const { return name; }
    
    /** 
     * @brief Aggiunge un nuovo piano al suo manuale di istruzioni. 
     * Funzione utilizzata per aggiungere nuovi piani all'agente in 
     * fase di inizializzazione.
     */
    void registerPlan(Plan* p) { plan_library.emplace_back(p); }
    
    /** 
     * @brief Inserisce un nuovo stimolo o obiettivo nella coda delle cose da fare. 
     */
    void postEvent(const Event& e) {
        std::lock_guard<std::mutex> lock(event_queue_mutex);
        event_queue.push_back(e);
    }
    
    /** 
     * @brief Permette di accedere e leggere la memoria (Belief Base) dell'agente. 
     * @return Un riferimento alla BeliefBase dell'agente.
     */
    BeliefBase& getBeliefBase() { return belief_base; }

    /** 
     * @brief Permette di accedere al motore di risoluzione dell'agente.
     * @return Un riferimento al ResolutionEngine dell'agente. 
     */
    ResolutionEngine& getResolutionEngine() { return resolution_engine; }

    /** 
     * @brief Registra una funzione custom associandola a un funtore. 
     * @param action_name Il nome del funtore da associare. 
     * @param action Il puntatore alla funzione custom da registrare. 
     */
    void registerCustomAction(const std::string& action_name, CustomAction action) {
        custom_actions[action_name] = std::move(action);
    }

    /** 
     * @brief Imposta il callback per le azioni esterne sull'ambiente. 
     * @param cb Il callback per le azioni esterne. 
     */
    void setEnvActionCallback(std::function<void(const std::string&, const std::vector<Term>&, Intention*)> cb) {
        env_action_callback = std::move(cb);
    }

    /** 
     * @brief Tenta di eseguire una funzione custom registrata. 
     * @param action_name Il nome del funtore da eseguire. 
     * @param ctx Il contesto dell'agente. 
     * @param args Gli argomenti del funtore. 
     * @param subst La sostituzione dei termini. 
     * @return true se la funzione è stata eseguita con successo, false altrimenti. 
     */
    bool executeCustomAction(const std::string& action_name, AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
        auto it = custom_actions.find(action_name);
        if (it != custom_actions.end()) return it->second(ctx, args, subst); 
        std::cerr << "[Warning] Azione interna custom non trovata: " << action_name << std::endl;
        return false;
    }

    /** @brief Il ciclo di ragionamento dell'agente.  */
    void reasoningCycle() {
        std::vector<Plan*> rel_plans;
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
            // Sfoglia tutti i piani presenti all'interno dell'agente 
            // e li mette tra i vari piani rilevanti che possono essere 
            // applicati conservando le sostituzioni avvenute prima dal match
            std::vector<std::pair<Plan*, Substitution>> rel_plans;

            for (const auto& p : plan_library) {
                Substitution subst;
                if (p->match(e, subst)) {
                    rel_plans.push_back({p.get(), std::move(subst)});
                }
            }

            // Dopo aver raccolto tutti i piani rilevanti presenti 
            // nell'agente controlla e prende il primo che ha il context 
            // che effettivamente può essere applicato.
            // Appena trovato il primo piano che soddisfa la condizione
            // esce dal ciclo e crea una nuova intenzione.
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

        // Se c'è un intenzione in corso, esegue un passo di quella intenzione 
        if (!intentions.empty()) {
            
            // Si assicura che il segnalibro non sia finito fuori dalla lista.
            // Se lo è, ricomincia dal primo lavoro
            if (next_intention_idx >= intentions.size()) next_intention_idx = 0;

            // Prende il lavoro indicato dal segnalibro
            auto& intention = intentions[next_intention_idx];
            
            // Gli fa fare un solo passo in avanti 
            ExecutionStatus status = intention->run_step();

            // Controlla com'è andato quel passo
            if (status == ExecutionStatus::SUCCESS || status == ExecutionStatus::FAILED) {
                if (status == ExecutionStatus::FAILED) {
                    // Genera evento di fallimento per permettere un piano di recovery (-!goal o -?goal)
                    if (intention->triggering_event.trigger_type == "+!") {
                        postEvent(Event("-!", intention->triggering_event.literal));
                    } else if (intention->triggering_event.trigger_type == "+?") {
                        postEvent(Event("-?", intention->triggering_event.literal));
                    }
                }
                
                // Se il lavoro è finito (con successo o con fallimento)
                // Lo cancella dalla lista dei lavori in corso
                intentions.erase(intentions.begin() + next_intention_idx);
                
                // Nota: non sposta in avanti il segnalibro qui, perché cancellando un elemento,
                // quello successivo "scivola" automaticamente in questa posizione.
            } else if (status == ExecutionStatus::RUNNING || status == ExecutionStatus::SUSPENDED) {
                // Se il lavoro NON è finito (o è in attesa), lo lascia lì,
                // ma sposta il segnalibro in avanti così al prossimo ciclo di ragionamento 
                // darà attenzione a un altro lavoro (multitasking!)
                next_intention_idx++;
            }
        }
    }

    /** 
     * @brief Rimuove gli eventi associati a un determinato funtore dalla coda degli eventi.
     * @param functor Nome del funtore degli eventi da rimuovere.
     */
    void dropEvent(const std::string& functor) {
        // Blocca la coda eventi per evitare corse critiche con altri thread
        std::lock_guard<std::mutex> lock(event_queue_mutex);
        // Filtra ed elimina tutti gli eventi corrispondenti al funtore specificato
        auto it = std::remove_if(event_queue.begin(), event_queue.end(), [&](const Event& e) {
            return e.literal.functor == functor;
        });
        event_queue.erase(it, event_queue.end());
    }

    /** 
     * @brief Rimuove un obiettivo/desiderio specifico, cancellando credenze, eventi ed intenzioni attive.
     * @param functor Nome dell'obiettivo da cancellare.
     */
    void dropDesire(const std::string& functor) {
        // 1. Rimuove l'evento dalla coda degli eventi pendenti
        dropEvent(functor);
        // 2. Elimina la credenza associata dalla Belief Base dell'agente
        belief_base.remove(Literal(functor, {}));
        // 3. Cancella tutte le intenzioni attive scatenate da quell'obiettivo
        auto it = std::remove_if(intentions.begin(), intentions.end(), [&](const std::unique_ptr<Intention>& inst) {
            return inst->triggering_event.literal.functor == functor;
        });
        intentions.erase(it, intentions.end());
    }
};

// Siccome la classe "Intention" ha bisogno di chiamare metodi dell'Agente, e l'Agente 
// ha bisogno della classe Intention, abbiamo un problema di dipendenza circolare.
// La soluzione è scrivere il codice operativo di Intention qui in fondo (inline), 
// dopo che la classe Agent è stata definita
inline void Intention::post_event(const Event& e) { owner->postEvent(e); }
inline bool Intention::check_belief(const Literal& query) const { return owner->getBeliefBase().contains(query); }
inline std::vector<Substitution> Intention::query_beliefs(const Literal& query) const { return owner->getBeliefBase().query(query); }
inline void Intention::add_belief(const std::string& functor, const std::vector<Term>& args) { owner->getBeliefBase().add(functor, args); }
inline void Intention::remove_belief(const std::string& functor, const std::vector<Term>& args) { owner->getBeliefBase().remove(Literal(functor, args)); }
inline bool Intention::execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) { return owner->executeCustomAction(name, *this, args, subst); }
inline bool Intention::drop_event(const std::string& functor) { if (owner) { owner->dropEvent(functor); return true; } return false; }
inline bool Intention::drop_desire(const std::string& functor) { if (owner) { owner->dropDesire(functor); return true; } return false; }

/**
 * @brief Esegue un'azione ambientale o esterna.
 * 
 * Questa funzione permette all'agente di interagire con il mondo esterno, ad esempio 
 * controllando un personaggio in un videogioco. Se è presente un callback di tipo 
 * `env_action_callback` registrato nel proprietario (`owner`), l'azione viene inoltrata 
 * a quella funzione. Altrimenti, l'azione viene semplicemente stampata a console 
 * come fallback. L'azione viene marcata come avviata, e lo stato di completamento viene 
 * gestito in modo asincrono tramite il callback o impostato come completato/fallito nel 
 * caso di fallback.
 * 
 * @param action Il nome dell'azione da eseguire.
 * @param args Un vettore di `Term` contenente gli argomenti necessari all'azione.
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

/**
 * @brief Esegue l'azione interna `.send` per la comunicazione punto-a-punto tra agenti.
 * 
 * Questa funzione gestisce l'invio diretto di messaggi da un agente mittente a un agente destinatario:
 * - Valuta e risolve gli argomenti logici (ricevente, performativa, contenuto).
 * - Cerca il destinatario nel registro globale degli agenti (`Agent::get_agent`).
 * - Converte la performativa FIPA-ACL (es. `tell`, `achieve`) nel tipo di trigger BDI corrispondente (`+`, `+!`).
 * - Inserisce thread-safely l'evento nella coda eventi del destinatario.
 * 
 * @param ctx Il contesto dell'agente mittente in esecuzione.
 * @param args Vettore degli argomenti attesi: `[Ricevente, Performativa, Contenuto]`.
 * @param subst Mappa delle sostituzioni locali per la risoluzione delle variabili.
 * @return true se l'invio è completato correttamente, false se gli argomenti sono insufficienti.
 */
inline bool action_send(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 3) return false;

    // Estrazione e risoluzione delle variabili logiche per ricevente, performativa e contenuto
    std::string receiver = find_root(args[0], subst).as_string();
    std::string performative = find_root(args[1], subst).as_string();
    Term content = find_root(args[2], subst);

    // Log a console dell'operazione di invio
    {
        std::lock_guard<std::mutex> lock(global_io_mutex);
        std::cout << "[SEND] Da: " << ctx.get_agent_name() << " A: " << receiver 
                  << " Perf: " << performative << " Contenuto: " << content.to_string() << std::endl;
    }

    // Ricerca del destinatario nel registro globale thread-safe degli agenti
    Agent* target = Agent::get_agent(receiver);
    if (target) {
        // Mappatura della performativa FIPA-ACL nel simbolo del trigger BDI
        std::string trigger_type = "+!";
        if (performative == "tell") trigger_type = "+";
        else if (performative == "untell") trigger_type = "-";
        else if (performative == "askOne" || performative == "askHow") trigger_type = "+?";

        // Inserimento thread-safe dell'evento nella coda del destinatario
        if (content.is_literal()) {
            Literal lit = content.as_literal();
            target->postEvent(Event(trigger_type, lit.functor, lit.args));
        } else if (content.is_string()) {
            target->postEvent(Event(trigger_type, content.as_string(), {}));
        }
    }
    return true;
}

/**
 * @brief Esegue l'azione interna `.broadcast` per inviare un messaggio a tutti gli agenti attivi.
 * 
 * Invia in broadcast un evento a tutti gli agenti registrati nella simulazione (escluso il mittente):
 * - Valuta la performativa e il contenuto del messaggio.
 * - Converte la performativa nel tipo di trigger BDI scatenante.
 * - Inserisce l'evento nelle code di tutti gli agenti destinatari.
 * 
 * @param ctx Il contesto dell'agente mittente in esecuzione.
 * @param args Vettore degli argomenti attesi: `[Performativa, Contenuto]`.
 * @param subst Mappa delle sostituzioni locali per la risoluzione delle variabili.
 * @return true se il broadcast è completato con successo, false se gli argomenti sono insufficienti.
 */
inline bool action_broadcast(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;

    // Estrazione e risoluzione della performativa e del contenuto
    std::string performative = find_root(args[0], subst).as_string();
    Term content = find_root(args[1], subst);

    // Log a console del messaggio in broadcast
    {
        std::lock_guard<std::mutex> lock(global_io_mutex);
        std::cout << "[BROADCAST] Da: " << ctx.get_agent_name() << " Perf: " << performative 
                  << " Contenuto: " << content.to_string() << std::endl;
    }

    // Mappatura della performativa nel simbolo trigger BDI
    std::string trigger_type = "+!";
    if (performative == "tell") trigger_type = "+";
    else if (performative == "untell") trigger_type = "-";

    // Trasmissione broadcast thread-safe verso tutti gli altri agenti
    if (content.is_literal()) {
        Literal lit = content.as_literal();
        Agent::broadcast_event(Event(trigger_type, lit.functor, lit.args), ctx.get_agent_name());
    } else if (content.is_string()) {
        Agent::broadcast_event(Event(trigger_type, content.as_string(), {}), ctx.get_agent_name());
    }
    return true;
}

} 

#endif
