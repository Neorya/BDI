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
        bdi::Agent* a = new bdi::Agent("cleaner_robot");
        agents.push_back(a);

        // Registrazione dei piani compilati nella PlanLibrary dell'agente
        a->registerPlan(new Plan_Static_cleaner_robot_0());
        a->registerPlan(new Plan_Static_cleaner_robot_1());
        a->registerPlan(new Plan_Static_cleaner_robot_2());
        a->registerPlan(new Plan_Static_cleaner_robot_3());
        a->registerPlan(new Plan_Static_cleaner_robot_4());
        a->registerPlan(new Plan_Static_cleaner_robot_5());
        a->registerPlan(new Plan_Static_cleaner_robot_6());

        // Inizializzazione dei fatti iniziali nella BeliefBase
        a->getBeliefBase().add(
            "batteria",
            { bdi::Term(100.0) },
            {  }
        );
        a->getBeliefBase().add(
            "posizione",
            { bdi::Term("caricabatterie") },
            {  }
        );
        a->getBeliefBase().add(
            "stanza",
            { bdi::Term("cucina") },
            {  }
        );
        a->getBeliefBase().add(
            "stanza",
            { bdi::Term("soggiorno") },
            {  }
        );
        a->getBeliefBase().add(
            "sporco",
            { bdi::Term("soggiorno") },
            {  }
        );

        // Inizializzazione delle regole logiche Prolog-style nel ResolutionEngine
    }
    {
        // Istanziazione dell'agente BDI
        bdi::Agent* a = new bdi::Agent("smart_robot");
        agents.push_back(a);

        // Registrazione dei piani compilati nella PlanLibrary dell'agente
        a->registerPlan(new Plan_Static_smart_robot_0());
        a->registerPlan(new Plan_Static_smart_robot_1());
        a->registerPlan(new Plan_Static_smart_robot_2());
        a->registerPlan(new Plan_Static_smart_robot_3());

        // Inizializzazione dei fatti iniziali nella BeliefBase
        a->getBeliefBase().add(
            "battery_level",
            { bdi::Term(15.0) },
            {  }
        );
        a->getBeliefBase().add(
            "dirt_detected",
            { bdi::Term("cucina") },
            {  }
        );
        a->getBeliefBase().add(
            "dirt_detected",
            { bdi::Term("salotto") },
            {  }
        );

        // Inizializzazione delle regole logiche Prolog-style nel ResolutionEngine
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "low_battery", 
                            {  },
                            {  }
                        ),
            {
                    bdi::Literal(
                        "battery_level", 
                        { bdi::Term("B", true) },
                        {  }
                    )
            }
        ));
        a->getResolutionEngine().add_clause(bdi::Clause(
            bdi::Literal(
                            "needs_cleaning", 
                            { bdi::Term("Room", true) },
                            {  }
                        ),
            {
                    bdi::Literal(
                        "dirt_detected", 
                        { bdi::Term("Room", true) },
                        {  }
                    ),
                    bdi::Literal(
                        "~not~", 
                        { bdi::Term("low_battery") },
                        {  }
                    )
            }
        ));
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
            for (int cycle = 1; cycle <= 50; ++cycle) {
                agent->reasoningCycle();
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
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