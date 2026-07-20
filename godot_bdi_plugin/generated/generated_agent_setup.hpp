/**
 * @file generated_agent_setup.hpp
 * @brief Configurazione automatica dei piani, credenze e regole degli agenti per Godot.
 * Generato automaticamente dal transpiler.
 */
#pragma once
#include <iostream>
#include <vector>
#include "TRANSPILER/CPP_LIB/bdi_core.hpp"
#include "generated_agent_plans.cpp"

namespace godot {
    class BDIAgentNative;
}
inline void setup_agent_cleaner_robot(bdi::Agent* a, godot::BDIAgentNative* node) {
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
inline void setup_agent_smart_robot(bdi::Agent* a, godot::BDIAgentNative* node) {
    a->registerPlan(new Plan_Static_smart_robot_0());
    a->registerPlan(new Plan_Static_smart_robot_1());
    a->registerPlan(new Plan_Static_smart_robot_2());
    a->registerPlan(new Plan_Static_smart_robot_3());
    a->getBeliefBase().add(
        "battery_level",
        { bdi::Term(80.0) },
        {  }
    );
    a->getBeliefBase().add(
        "dirt_detected",
        { bdi::Term("cucina") },
        {  }
    );
    a->getBeliefBase().add(
        "dirt_detected",
        { bdi::Term("soggiorno") },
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