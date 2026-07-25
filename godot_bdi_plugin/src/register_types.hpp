/**
 * @file register_types.hpp
 * @brief Header per l'inizializzazione del modulo GDExtension BDI Plugin in Godot 4.
 */

#ifndef BDI_REGISTER_TYPES_HPP
#define BDI_REGISTER_TYPES_HPP

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

/**
 * @brief Inizializza il modulo GDExtension registrando le classi nativa C++ in ClassDB.
 * @param p_level Il livello corrente di inizializzazione di Godot.
 */
void initialize_bdi_module(ModuleInitializationLevel p_level);

/**
 * @brief De-inizializza il modulo GDExtension e rilascia le risorse allocate.
 * @param p_level Il livello corrente di de-inizializzazione di Godot.
 */
void uninitialize_bdi_module(ModuleInitializationLevel p_level);

#endif // BDI_REGISTER_TYPES_HPP
