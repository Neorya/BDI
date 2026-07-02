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
#include "../CPP_LIB/bdi_core.hpp"
#include "generated_agent_plans.cpp"

int main() {
    std::cout << "--- Avvio Sistema Multi-Agente BDI ---" << std::endl;
    std::vector<bdi::Agent*> agents;
    {
        bdi::Agent* a = new bdi::Agent("smart_robot");
        agents.push_back(a);
        a->registerPlan(new Plan_Static_smart_robot_0());
        a->registerPlan(new Plan_Static_smart_robot_1());
        a->registerPlan(new Plan_Static_smart_robot_2());
        a->registerPlan(new Plan_Static_smart_robot_3());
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

    if (!agents.empty())
        agents[0]->postEvent(bdi::Event("+!", "start", {}));

    for (int cycle = 1; cycle <= 50; ++cycle) {
        std::cout << "\n--- Ciclo MAS " << cycle << " ---" << std::endl;
        for (auto* agent : agents)
            agent->reasoningCycle();
        usleep(100000);
    }

    for (auto* agent : agents) delete agent;
    return 0;
}