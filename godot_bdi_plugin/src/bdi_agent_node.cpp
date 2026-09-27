#include "bdi_agent_node.hpp"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "../generated/generated_bdi_register.hpp"

namespace godot {

/**
 * @brief Converts a BDI term into a Godot term. 
 * 
 * This function is used to convert BDI terms into Godot terms 
 * in order to use them in the game engine. 
 * @param term The BDI term to convert.
 * @return The Godot term equivalent to the BDI term.
*/
Variant bdi_term_to_variant(const bdi::Term& term) {
    
    // Takes the type of term and converts it 
    // based on the type into a Godot term.
    switch (term.type) {
        case bdi::Type::STRING:
            return String(std::get<std::string>(term.value).c_str());
        case bdi::Type::NUMBER:
            return std::get<double>(term.value);
        case bdi::Type::VARIABLE:
            return String(term.to_string().c_str());
        case bdi::Type::LIST: {
            
            // Array in godot
            // std::holds_alternative is used to understand if the term contained in term.value is actually 
            // a std::vector<bdi::Term> or not
            // If so, the term is a list of terms
            // and is saved as an array in godot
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
            
            // Case for lists of type Cons [Head|Tail]
            // The pointer to the ListCons structure is extracted and 
            // the head and tail are converted by adding them to the Godot array
            Array arr;
            if (std::holds_alternative<std::shared_ptr<bdi::ListCons>>(term.value)) {
                const auto& lc = std::get<std::shared_ptr<bdi::ListCons>>(term.value);
                arr.push_back(bdi_term_to_variant(lc->head));
                arr.push_back(bdi_term_to_variant(lc->tail));
            }
            return arr;
        }
        case bdi::Type::COMPOUND: {
            
            // Case for compound terms or literals
            // They are saved within a Godot Dictionary that contains 
            // the functor name and the list of arguments of the term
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

/**
 * @brief Converts a Godot term into a BDI term. 
 * 
 * This function is used to convert Godot terms into BDI terms 
 * in order to use them in the BDI engine.
 * @param var The Godot term to convert.
 * @return The BDI term equivalent to the Godot term.
*/
bdi::Term variant_to_bdi_term(const Variant& var) {
    
    // Checks if the Godot type is an integer or a float
    // If so, it converts it into a BDI numeric term
    if (var.get_type() == Variant::Type::INT || var.get_type() == Variant::Type::FLOAT) {
        return bdi::Term(double(var));
    } else if (var.get_type() == Variant::Type::STRING) {
        
        // If it is a string, check the first letter: 
        // if it starts with a capital letter, it is considered a logical variable, 
        // otherwise it is a string or a simple atom
        std::string s = String(var).utf8().get_data();
        if (!s.empty() && std::isupper(s[0])) {
            return bdi::Term(s, true);
        }
        return bdi::Term(s);
    } else if (var.get_type() == Variant::Type::ARRAY) {
        
        // If the Godot data is an Array, loop through the elements 
        // and recursively convert them into a vector of BDI Terms
        Array arr = var;
        std::vector<bdi::Term> vec;
        for (int i = 0; i < arr.size(); ++i) {
            vec.push_back(variant_to_bdi_term(arr[i]));
        }
        return bdi::Term(vec);
    } else if (var.get_type() == Variant::Type::DICTIONARY) {
        
        // If the Godot data is a Dictionary with functor and arguments, 
        // it builds a compound BDI literal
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

/**
 * @brief Registers the methods of BDIActionHandle in ClassDB.
 * 
 * This function makes the complete and fail methods available 
 * within the Godot environment and for GDScript.
*/
void BDIActionHandle::_bind_methods() {
    ClassDB::bind_method(D_METHOD("complete"), &BDIActionHandle::complete);
    ClassDB::bind_method(D_METHOD("fail"), &BDIActionHandle::fail);
}

/**
 * @brief Initializes the handle for managing actions.
 * @param p_intention The intention associated with the action.
 * @param p_node The BDIAgentNative node associated with the action.
*/
void BDIActionHandle::init(bdi::Intention* p_intention, BDIAgentNative* p_node) {
    intention = p_intention;
    agent_node = p_node;
    resolved = false;
}

/**
 * @brief Completes the action successfully.
 * 
 * Notifies the agent's intention that the external action 
 * requested has been executed correctly.
*/
void BDIActionHandle::complete() {
    if (resolved || !intention) return;
    intention->set_action_completed(true);
    intention->set_action_failed(false);
    resolved = true;
}

/**
 * @brief Reports the failure of the action.
 * 
 * Notifies the agent's intention that the external action 
 * has failed during execution.
*/
void BDIActionHandle::fail() {
    if (resolved || !intention) return;
    intention->set_action_completed(true);
    intention->set_action_failed(true);
    resolved = true;
}

/**
 * @brief Registers the methods, properties, and signals of BDIAgentNative in ClassDB.
 * 
 * Configures the class for the Godot Inspector, registering the agent's 
 * properties and the environment_action signal.
*/
void BDIAgentNative::_bind_methods() {
    // Registration of getters and setters for the agent's parameters
    ClassDB::bind_method(D_METHOD("set_agent_name", "name"), &BDIAgentNative::set_agent_name);
    ClassDB::bind_method(D_METHOD("get_agent_name"), &BDIAgentNative::get_agent_name);
    
    ClassDB::bind_method(D_METHOD("set_cycles_per_frame", "cycles"), &BDIAgentNative::set_cycles_per_frame);
    ClassDB::bind_method(D_METHOD("get_cycles_per_frame"), &BDIAgentNative::get_cycles_per_frame);
    
    ClassDB::bind_method(D_METHOD("set_active", "active"), &BDIAgentNative::set_active);
    ClassDB::bind_method(D_METHOD("is_active"), &BDIAgentNative::is_active);

    // Registration of methods callable from GDScript for managing beliefs and events
    ClassDB::bind_method(D_METHOD("add_belief", "functor", "args"), &BDIAgentNative::add_belief);
    ClassDB::bind_method(D_METHOD("remove_belief", "functor", "args"), &BDIAgentNative::remove_belief);
    ClassDB::bind_method(D_METHOD("check_belief", "functor", "args"), &BDIAgentNative::check_belief);
    ClassDB::bind_method(D_METHOD("post_event", "trigger_type", "functor", "args"), &BDIAgentNative::post_event);

    // Exposing properties visible in the Godot Inspector
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "agent_name"), "set_agent_name", "get_agent_name");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "cycles_per_frame"), "set_cycles_per_frame", "get_cycles_per_frame");
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "active"), "set_active", "is_active");

    // Signal emitted when the BDI engine requests a physical action on the environment
    ADD_SIGNAL(MethodInfo("environment_action", PropertyInfo(Variant::STRING, "action_name"), PropertyInfo(Variant::ARRAY, "args"), PropertyInfo(Variant::OBJECT, "action_handle")));
}

/**
 * @brief Constructor of the BDIAgentNative class.
*/
BDIAgentNative::BDIAgentNative() {
}

/**
 * @brief Destructor of the BDIAgentNative class.
 * 
 * Deallocates and frees the memory associated with the native C++ BDI agent.
*/
BDIAgentNative::~BDIAgentNative() {
    if (agent) {
        delete agent;
        agent = nullptr;
    }
}

/**
 * @brief Initialization of the node at the loading of the scene.
 * 
 * Instantiates the C++ agent engine, applies the configuration of the plans 
 * generated automatically by the transpiler and sends the initial goal +!start.
*/
void BDIAgentNative::_ready() {
    
    // If we are inside the Godot Editor, we do not start the BDI logic
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    // Instantiate the new BDI agent passing the configured name
    std::string name_std = agent_name.utf8().get_data();
    agent = new bdi::Agent(name_std);

    // Configure the agent's plans and beliefs from the file generated by the transpiler
    if (!setup_agent_by_name(name_std, agent, this)) {
        UtilityFunctions::printerr("[BDI Plugin] Unable to find the generated configuration for the agent: ", agent_name);
    }

    // Set the callback to capture actions on the environment and send the initial +!start event
    agent->setEnvActionCallback([this](const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        this->handle_env_action(action, args, intention);
    });

    agent->postEvent(bdi::Event("+!", "start", {}));
}

/**
 * @brief Executed every frame of the game.
 * 
 * Advances the BDI reasoning cycle for the number of cycles 
 * specified in the cycles_per_frame parameter.
 * @param delta Time elapsed since the last frame.
*/
void BDIAgentNative::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    if (!active || !agent) return;

    // Execute the agent's reasoning cycles at each frame
    for (int i = 0; i < cycles_per_frame; ++i) {
        agent->reasoningCycle();
    }
}

/**
 * @brief Sets the name of the agent.
 * @param p_name The new name of the agent.
*/
void BDIAgentNative::set_agent_name(const String& p_name) {
    agent_name = p_name;
}

/**
 * @brief Returns the name of the agent.
 * @return The name of the agent.
*/
String BDIAgentNative::get_agent_name() const {
    return agent_name;
}

/**
 * @brief Sets the number of cycles per frame.
 * @param p_cycles The number of cycles to execute per frame.
*/
void BDIAgentNative::set_cycles_per_frame(int p_cycles) {
    cycles_per_frame = p_cycles;
}

/**
 * @brief Returns the number of cycles per frame.
 * @return The number of cycles set per frame.
*/
int BDIAgentNative::get_cycles_per_frame() const {
    return cycles_per_frame;
}

/**
 * @brief Sets the active status of the agent.
 * @param p_active The active status to set.
*/
void BDIAgentNative::set_active(bool p_active) {
    active = p_active;
}

/**
 * @brief Checks if the agent is active.
 * @return true if active, false otherwise.
*/
bool BDIAgentNative::is_active() const {
    return active;
}

/**
 * @brief Adds a belief to the agent's memory from GDScript.
 * @param functor The name of the predicate.
 * @param args The list of predicate arguments.
*/
void BDIAgentNative::add_belief(const String& functor, const Array& args) {
    if (!agent) return;
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }
    agent->getBeliefBase().add(func_std, terms);
    agent->postEvent(bdi::Event("+", func_std, terms));
}

/**
 * @brief Removes a belief from the agent's memory from GDScript.
 * @param functor The name of the predicate to remove.
 * @param args The list of arguments of the predicate to remove.
*/
void BDIAgentNative::remove_belief(const String& functor, const Array& args) {
    if (!agent) return;
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }
    bdi::Literal lit(func_std, terms);
    agent->getBeliefBase().remove(lit);
    agent->postEvent(bdi::Event("-", func_std, terms));
}

/**
 * @brief Checks if a belief is present in the agent's memory.
 * @param functor The name of the predicate.
 * @param args The list of arguments of the predicate.
 * @return true if the belief is present, false otherwise.
*/
bool BDIAgentNative::check_belief(const String& functor, const Array& args) {
    if (!agent) return false;
    std::string func_std = functor.utf8().get_data();
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }
    return agent->getBeliefBase().contains(bdi::Literal(func_std, terms));
}

/**
 * @brief Posts a new event to the BDI agent's queue from GDScript.
 * @param trigger_type The trigger type (e.g., "+!").
 * @param functor The name of the event.
 * @param args The list of event arguments.
*/
void BDIAgentNative::post_event(const String& trigger_type, const String& functor, const Array& args) {
    
    // Checks if the C++ agent instance is valid
    if (!agent) return;
    
    // Converts Godot strings for trigger type (e.g., "+!") 
    // and functor (e.g., "ispeziona") into UTF-8 C++ strings
    std::string tr_std = trigger_type.utf8().get_data();
    std::string func_std = functor.utf8().get_data();
    
    // Loops through the Godot Array arguments 
    // and recursively converts them into a vector of BDI Terms
    std::vector<bdi::Term> terms;
    for (int i = 0; i < args.size(); ++i) {
        terms.push_back(variant_to_bdi_term(args[i]));
    }
    
    // Creates and inserts the new event into the BDI agent's Event Queue 
    // to be processed at the next cycle
    agent->postEvent(bdi::Event(tr_std, func_std, terms));
}

/**
 * @brief Manages external actions on the environment by emitting the Godot signal.
 * 
 * Converts the action arguments from BDI terms to Godot Variants, 
 * creates the handle object and emits the environment_action signal for GDScript.
 * @param action The name of the requested action.
 * @param args The arguments of the action.
 * @param intention The intention associated with the action.
*/
void BDIAgentNative::handle_env_action(const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
    
    // Converts the vector of C++ action arguments 
    // into a native Godot Array to be passed to GDScript
    Array godot_args;
    for (const auto& arg : args) {
        godot_args.push_back(bdi_term_to_variant(arg));
    }
    
    // Creates and instantiates the BDIActionHandle object 
    // using Godot's smart pointer Ref
    Ref<BDIActionHandle> handle;
    handle.instantiate();
    
    // Initializes the handle with the current intention that is waiting 
    // and with the reference to this native node
    handle->init(intention, this);
    
    // Emits the environment_action signal to GDScript, 
    // passing the action name, arguments, and handle 
    // that GDScript will use to unblock the intention via .complete()
    emit_signal("environment_action", String(action.c_str()), godot_args, handle);
}

} // namespace godot
