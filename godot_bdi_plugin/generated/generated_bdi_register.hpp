/**
 * @file generated_bdi_register.hpp
 * @brief Registro globale di setup degli agenti per Godot.
 * Generato automaticamente dal transpiler.
 */
#ifndef GENERATED_BDI_REGISTER_HPP
#define GENERATED_BDI_REGISTER_HPP

#include "generated_agent_setup.hpp"
#include <string>

namespace bdi {
    class Agent;
}

namespace godot {
    class BDIAgentNative;
}

inline bool setup_agent_by_name(const std::string& name, bdi::Agent* agent, godot::BDIAgentNative* node) {
    if (name == "cleaner_robot") {
        setup_agent_cleaner_robot(agent, node);
        return true;
    }
    if (name == "smart_robot") {
        setup_agent_smart_robot(agent, node);
        return true;
    }
    return false;
}

#endif // GENERATED_BDI_REGISTER_HPP