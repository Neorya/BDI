#include "bdi_agent_node.hpp"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "../generated/generated_bdi_register.hpp"

namespace godot {

// Helper functions for BDI <-> Godot conversion
Variant bdi_term_to_variant(const bdi::Term& term) {
    switch (term.type) {
        case bdi::Type::STRING:
            return String(std::get<std::string>(term.value).c_str());
        case bdi::Type::NUMBER:
            return std::get<double>(term.value);
        case bdi::Type::VARIABLE:
            return String(term.to_string().c_str());
        case bdi::Type::LIST: {
            Array arr;
            if (std::holds_alternative<std::vector<bdi::Term>>(term.value)) {
                const auto& vec = std::get<std::vector<bdi::Term>>(term.value);
                for (const auto& t : vec) {
                    arr.push_back(bdi_term_to_variant(t));
                }
            }
            return arr;
        }
        case bdi::Type::LIST_CONS: {
            Array arr;
            if (std::holds_alternative<std::shared_ptr<bdi::ListCons>>(term.value)) {
                const auto& lc = std::get<std::shared_ptr<bdi::ListCons>>(term.value);
                arr.push_back(bdi_term_to_variant(lc->head));
                arr.push_back(bdi_term_to_variant(lc->tail));
            }
            return arr;
        }
        case bdi::Type::COMPOUND: {
            Dictionary dict;
            if (std::holds_alternative<std::shared_ptr<bdi::Literal>>(term.value)) {
                const auto& lit = std::get<std::shared_ptr<bdi::Literal>>(term.value);
                dict["functor"] = String(lit->functor.c_str());
                Array args;
                for (const auto& arg : lit->args) {
                    args.push_back(bdi_term_to_variant(arg));
                }
                dict["args"] = args;
            }
            return dict;
        }
        default:
            return Variant();
    }
}

bdi::Term variant_to_bdi_term(const Variant& var) {
    if (var.get_type() == Variant::Type::INT || var.get_type() == Variant::Type::FLOAT) {
        return bdi::Term(double(var));
    } else if (var.get_type() == Variant::Type::STRING) {
        std::string s = String(var).utf8().get_data();
        if (!s.empty() && std::isupper(s[0])) {
            return bdi::Term(s, true);
        }
        return bdi::Term(s);
    } else if (var.get_type() == Variant::Type::ARRAY) {
        Array arr = var;
        std::vector<bdi::Term> vec;
        for (int i = 0; i < arr.size(); ++i) {
            vec.push_back(variant_to_bdi_term(arr[i]));
        }
        return bdi::Term(vec);
    } else if (var.get_type() == Variant::Type::DICTIONARY) {
        Dictionary dict = var;
        if (dict.has("functor") && dict.has("args")) {
            std::string functor = String(dict["functor"]).utf8().get_data();
            Array args_arr = dict["args"];
            std::vector<bdi::Term> args;
            for (int i = 0; i < args_arr.size(); ++i) {
                args.push_back(variant_to_bdi_term(args_arr[i]));
            }
            return bdi::Term(bdi::Literal(functor, args));
        }
    }
    return bdi::Term("");
}

// BDIActionHandle Implementation
void BDIActionHandle::_bind_methods() {
    ClassDB::bind_method(D_METHOD("complete"), &BDIActionHandle::complete);
    ClassDB::bind_method(D_METHOD("fail"), &BDIActionHandle::fail);
}

void BDIActionHandle::init(bdi::Intention* p_intention, BDIAgentNode* p_node) {
    intention = p_intention;
    agent_node = p_node;
    resolved = false;
}

void BDIActionHandle::complete() {
    if (resolved || !intention) return;
    intention->set_action_completed(true);
    intention->set_action_failed(false);
    resolved = true;
}

void BDIActionHandle::fail() {
    if (resolved || !intention) return;
    intention->set_action_completed(true);
    intention->set_action_failed(true);
    resolved = true;
}

// BDIAgentNode Implementation
void BDIAgentNode::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_agent_name", "name"), &BDIAgentNode::set_agent_name);
    ClassDB::bind_method(D_METHOD("get_agent_name"), &BDIAgentNode::get_agent_name);
    
    ClassDB::bind_method(D_METHOD("set_cycles_per_frame", "cycles"), &BDIAgentNode::set_cycles_per_frame);
    ClassDB::bind_method(D_METHOD("get_cycles_per_frame"), &BDIAgentNode::get_cycles_per_frame);
    
    ClassDB::bind_method(D_METHOD("set_active", "active"), &BDIAgentNode::set_active);
    ClassDB::bind_method(D_METHOD("is_active"), &BDIAgentNode::is_active);

    ClassDB::bind_method(D_METHOD("add_belief", "functor", "args"), &BDIAgentNode::add_belief);
    ClassDB::bind_method(D_METHOD("remove_belief", "functor", "args"), &BDIAgentNode::remove_belief);
    ClassDB::bind_method(D_METHOD("check_belief", "functor", "args"), &BDIAgentNode::check_belief);
    ClassDB::bind_method(D_METHOD("post_event", "trigger_type", "functor", "args"), &BDIAgentNode::post_event);

    ADD_PROPERTY(PropertyInfo(Variant::STRING, "agent_name"), "set_agent_name", "get_agent_name");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "cycles_per_frame"), "set_cycles_per_frame", "get_cycles_per_frame");
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "active"), "set_active", "is_active");

    ADD_SIGNAL(MethodInfo("environment_action", PropertyInfo(Variant::STRING, "action_name"), PropertyInfo(Variant::ARRAY, "args"), PropertyInfo(Variant::OBJECT, "action_handle")));
}

BDIAgentNode::BDIAgentNode() {
}

BDIAgentNode::~BDIAgentNode() {
    if (agent) {
        delete agent;
        agent = nullptr;
    }
}

void BDIAgentNode::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    std::string name_std = agent_name.utf8().get_data();
    agent = new bdi::Agent(name_std);

    if (!setup_agent_by_name(name_std, agent, this)) {
        UtilityFunctions::printerr("[BDI Plugin] Impossibile trovare la configurazione generata per l'agente: ", agent_name);
    }

    agent->setEnvActionCallback([this](const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        this->handle_env_action(action, args, intention);
    });

    agent->postEvent(bdi::Event("+!", "start", {}));
}

void BDIAgentNode::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    if (!active || !agent) return;

    for (int i = 0; i < cycles_per_frame; ++i) {
        agent->reasoningCycle();
    }
}

void BDIAgentNode::set_agent_name(const String& p_name) {
    agent_name = p_name;
}

String BDIAgentNode::get_agent_name() const {
    return agent_name;
}

void BDIAgentNode::set_cycles_per_frame(int p_cycles) {
    cycles_per_frame = p_cycles;
}

int BDIAgentNode::get_cycles_per_frame() const {
    return cycles_per_frame;
}

void BDIAgentNode::set_active(bool p_active) {
    active = p_active;
}

bool BDIAgentNode::is_active() const {
    return active;
}

void BDIAgentNode::add_belief(const String& functor, const Array& args) {
    if (!agent) return;
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> bdi_args;
    for (int i = 0; i < args.size(); ++i) {
        bdi_args.push_back(variant_to_bdi_term(args[i]));
    }
    agent->getBeliefBase().add(func_std, bdi_args);
    agent->postEvent(bdi::Event("+", func_std, bdi_args));
}

void BDIAgentNode::remove_belief(const String& functor, const Array& args) {
    if (!agent) return;
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> bdi_args;
    for (int i = 0; i < args.size(); ++i) {
        bdi_args.push_back(variant_to_bdi_term(args[i]));
    }
    bdi::Literal lit(func_std, bdi_args);
    agent->getBeliefBase().remove(lit);
    agent->postEvent(bdi::Event("-", lit));
}

bool BDIAgentNode::check_belief(const String& functor, const Array& args) {
    if (!agent) return false;
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> bdi_args;
    for (int i = 0; i < args.size(); ++i) {
        bdi_args.push_back(variant_to_bdi_term(args[i]));
    }
    return agent->getBeliefBase().contains(bdi::Literal(func_std, bdi_args));
}

void BDIAgentNode::post_event(const String& trigger_type, const String& functor, const Array& args) {
    if (!agent) return;
    std::string trig_std = trigger_type.utf8().get_data();
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> bdi_args;
    for (int i = 0; i < args.size(); ++i) {
        bdi_args.push_back(variant_to_bdi_term(args[i]));
    }
    agent->postEvent(bdi::Event(trig_std, func_std, bdi_args));
}

void BDIAgentNode::handle_env_action(const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
    String action_name(action.c_str());
    Array godot_args;
    for (const auto& arg : args) {
        godot_args.push_back(bdi_term_to_variant(arg));
    }
    
    Ref<BDIActionHandle> handle;
    handle.instantiate();
    handle->init(intention, this);

    emit_signal("environment_action", action_name, godot_args, handle);
}

} // namespace godot
