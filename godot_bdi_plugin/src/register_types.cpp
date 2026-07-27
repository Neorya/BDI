/**
 * @file register_types.cpp
 * @brief Implementazione dell'entry-point GDExtension e registrazione delle classi C++ per Godot 4.
 */

#include "register_types.hpp"

#include "bdi_agent_node.hpp"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

/*
 * @brief Funzione di inizializzazione del modulo BDI.
 * @param p_level Livello di inizializzazione.
 * @return void
*/
void initialize_bdi_module(ModuleInitializationLevel p_level) {
    printf("[BDI Plugin DEBUG] initialize_bdi_module called with level: %d\n", (int)p_level);
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }

    // Registra le seguenti all'interno del motore di gioco 
    // godot in modo tale che una volta eseguite le 
    // relative classi siano disponibili all'interno 
    // dell'editor e del motore di gioco. 
    // Quindi l'ubnica cosa che rimane da fare e vedere 
    // se le seguenti classi intergrano o meno il passaggio
    // alle classi Agent per il motore bdi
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
/**
 * @brief Entry point principale esportato dalla libreria dinamica (.so / .dll) caricata da Godot.
 * @param p_get_proc_address Puntatore alla funzione di risoluzione simboli della GDExtension.
 * @param p_library Handle della libreria dinamica caricata.
 * @param r_initialization Struttura per registrare le funzioni di init/deinit.
 * @return GDExtensionBool true se l'inizializzazione ha avuto successo.
 */
GDExtensionBool GDE_EXPORT bdi_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
    godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

    init_obj.register_initializer(initialize_bdi_module);
    init_obj.register_terminator(uninitialize_bdi_module);
    init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

    return init_obj.init();
}
}
