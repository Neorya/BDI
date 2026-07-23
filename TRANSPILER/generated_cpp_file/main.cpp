/**
 * @file main.cpp
 * @brief Entry point del Sistema Multi-Agente generato.
 * 
 * Questo file istanzia gli agenti e avvia il ciclo di ragionamento.
 * Generato automaticamente dal transpiler.
 */
#include <iostream>
#include <vector>
#include <unistd.h>
#include <future>
#include "../CPP_LIB/bdi_core.hpp"
#include "generated_agent_plans.cpp"

int main() {
    std::cout << "--- Avvio Sistema Multi-Agente BDI ---" << std::endl;
    std::vector<bdi::Agent*> agents;
    {
        bdi::Agent* a = new bdi::Agent("cleaner_robot");
        agents.push_back(a);
        a->registerPlan(new Plan_Static_cleaner_robot_0());
        a->registerPlan(new Plan_Static_cleaner_robot_1());
        a->registerPlan(new Plan_Static_cleaner_robot_2());
        a->registerPlan(new Plan_Static_cleaner_robot_3());
        a->registerPlan(new Plan_Static_cleaner_robot_4());
        a->registerPlan(new Plan_Static_cleaner_robot_5());
        a->registerPlan(new Plan_Static_cleaner_robot_6());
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
    }

    if (!agents.empty())
        agents[0]->postEvent(bdi::Event("+!", "start", {}));

    for (int cycle = 1; cycle <= 50; ++cycle) {
        std::cout << "\n--- Ciclo MAS " << cycle << " ---" << std::endl;
        std::vector<std::future<void>> futures;
        futures.reserve(agents.size());
        for (auto* agent : agents) {
            futures.push_back(std::async(std::launch::async, [agent]() {
                agent->reasoningCycle();
            }));
        }
        for (auto& fut : futures) {
            fut.get();
        }
        usleep(100000);
    }

    for (auto* agent : agents) delete agent;
    return 0;
}