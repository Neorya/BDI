#include "register_types.hpp"

#include "bdi_agent_node.hpp"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

void initialize_bdi_module(ModuleInitializationLevel p_level) {
    printf("[BDI Plugin DEBUG] initialize_bdi_module called with level: %d\n", (int)p_level);
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }

    ClassDB::register_class<BDIActionHandle>();
    ClassDB::register_class<BDIAgentNative>();
    printf("[BDI Plugin DEBUG] Registered BDIActionHandle and BDIAgentNative in ClassDB!\n");
}

void uninitialize_bdi_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }
}

extern "C" {
// Initialization.
GDExtensionBool GDE_EXPORT bdi_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
    godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

    init_obj.register_initializer(initialize_bdi_module);
    init_obj.register_terminator(uninitialize_bdi_module);
    init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

    return init_obj.init();
}
}
