/**
 * @file Main_template.j2
 * @brief Template Jinja2 per la generazione dell'entry point (main.cpp) del Sistema Multi-Agente (MAS) standalone.
 * 
 * Questo template prende in input la lista di agenti tradotti dal transpiler e sintetizza
 * il file sorgente `main.cpp`. Il file generato si occupa di:
 * - Istanziare gli agenti BDI (`bdi::Agent`).
 * - Registrare i rispettivi piani statici compilati.
 * - Inizializzare la base di conoscenza (fatti e regole deduttive).
 * - Lanciare un thread C++ dedicato e persistente per ciascun agente (`std::thread`).
 * - Eseguire i cicli di ragionamento (`reasoningCycle`) in parallelo.
 * 
 * @param agents Lista degli oggetti agente contenenti nome, piani, credenze e regole logiche.
 */
#include <iostream>
#include <vector>
#include <thread>
#include <atomic>
#include <chrono>
#include "../CPP_LIB/bdi_core.hpp"
#include "generated_agent_plans.cpp"



/**
 * @brief Funzione principale (main) del programma standalone generato.
 * 
 * Configura tutti gli agenti descritti nelle specifiche AgentSpeak, inserisce gli eventi
 * inziali e gestisce l'esecuzione multithreaded persistente dei cicli BDI.
 * 
 * @return 0 in caso di completamento senza errori.
 */
int main() {
    std::cout << "--- Avvio Sistema Multi-Agente BDI ---" << std::endl;
    std::vector<bdi::Agent*> agents;
    {
        // Istanziazione dell'agente BDI
        bdi::Agent* a = new bdi::Agent("coordinator");
        agents.push_back(a);

        // Registrazione dei piani compilati nella PlanLibrary dell'agente
        a->registerPlan(new Plan_Static_coordinator_0());
        a->registerPlan(new Plan_Static_coordinator_1());
        a->registerPlan(new Plan_Static_coordinator_2());
        a->registerPlan(new Plan_Static_coordinator_3());

        // Inizializzazione dei fatti iniziali nella BeliefBase

        // Inizializzazione delle regole logiche Prolog-style nel ResolutionEngine
    }
    {
        // Istanziazione dell'agente BDI
        bdi::Agent* a = new bdi::Agent("worker_alpha");
        agents.push_back(a);

        // Registrazione dei piani compilati nella PlanLibrary dell'agente
        a->registerPlan(new Plan_Static_worker_alpha_0());
        a->registerPlan(new Plan_Static_worker_alpha_1());

        // Inizializzazione dei fatti iniziali nella BeliefBase

        // Inizializzazione delle regole logiche Prolog-style nel ResolutionEngine
    }
    {
        // Istanziazione dell'agente BDI
        bdi::Agent* a = new bdi::Agent("worker_beta");
        agents.push_back(a);

        // Registrazione dei piani compilati nella PlanLibrary dell'agente
        a->registerPlan(new Plan_Static_worker_beta_0());

        // Inizializzazione dei fatti iniziali nella BeliefBase

        // Inizializzazione delle regole logiche Prolog-style nel ResolutionEngine
    }

    // Invio dell'evento iniziale di avvio al primo agente
    if (!agents.empty())
        agents[0]->postEvent(bdi::Event("+!", "start", {}));

    /**
     * @brief Esecuzione parallela multithread dei cicli di ragionamento BDI.
     * Ogni agente viene eseguito in un thread std::thread dedicato e persistente.
     */
    std::vector<std::thread> agent_threads;
    agent_threads.reserve(agents.size());

    for (auto* agent : agents) {
        agent_threads.emplace_back([agent]() {
            for (int cycle = 1; cycle <= 150; ++cycle) {
                agent->reasoningCycle();
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        });
    }

    // Attesa del completamento di tutti i thread di agente
    for (auto& t : agent_threads) {
        if (t.joinable()) {
            t.join();
        }
    }

    // Pulizia delle risorse allocate dinamiche
    for (auto* agent : agents) delete agent;
    return 0;
}