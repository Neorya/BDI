/**
 * @file bdi_agent_node.hpp
 * @brief Definizioni C++ per il nodo nativo Godot GDExtension 'BDIAgentNative' e la gestione delle azioni ('BDIActionHandle').
 */

#ifndef BDI_AGENT_NODE_HPP
#define BDI_AGENT_NODE_HPP

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/variant.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <string>
#include <memory>
#include <vector>

#include "../../TRANSPILER/CPP_LIB/bdi_core.hpp"

namespace godot {

class BDIAgentNative;

/**
 * @class BDIActionHandle
 * @brief Gestore (handle) esposto a GDScript per sbloccare o fallire azioni ambientali asincrone emesse dall'agente BDI.
 * 
 * Quando un piano BDI richiede un'azione esterna nel mondo di gioco (es. muoversi o pulire), l'intenzione
 * si mette in stato di attesa e viene istanziata un'istanza di BDIActionHandle inoltrata via segnale a GDScript.
 * Una volta completata l'animazione 2D/3D in Godot, GDScript chiama `complete()`, permettendo all'agente di riprendere il ciclo BDI.
 */
class BDIActionHandle : public RefCounted {
    GDCLASS(BDIActionHandle, RefCounted)

private:
    bdi::Intention* intention = nullptr; ///< Puntatore all'intenzione BDI sospesa in attesa dell'azione.
    BDIAgentNative* agent_node = nullptr; ///< Puntatore al nodo agente Godot nativo di appartenenza.
    bool resolved = false;               ///< Flag indicante se l'azione è già stata risolta (completata o fallita).

protected:
    /**
     * @brief Registra i metodi della classe BDIActionHandle in ClassDB di Godot.
     */
    static void _bind_methods();

public:
    /** @brief Costruttore di default. */
    BDIActionHandle() = default;

    /**
     * @brief Inizializza l'handle di azione con l'intenzione sospesa e il nodo di riferimento.
     * @param p_intention Puntatore all'intenzione BDI da completare.
     * @param p_node Puntatore al nodo BDIAgentNative associato.
     */
    void init(bdi::Intention* p_intention, BDIAgentNative* p_node);
    
    /**
     * @brief Notifica al motore BDI che l'azione esterna è stata completata con successo.
     */
    void complete();

    /**
     * @brief Notifica al motore BDI che l'azione esterna è fallita.
     */
    void fail();

    /**
     * @brief Verifica se l'azione è stata risolta.
     * @return true se completata o fallita, false altrimenti.
     */
    bool is_resolved() const { return resolved; }
};

/**
 * @class BDIAgentNative
 * @brief Nodo nativo di Godot (derivato da godot::Node) che incapsula ed esegue un agente BDI C++.
 * 
 * BDIAgentNative gestisce l'istanziazione dinamica dell'agente BDI registrato, esegue i cicli di ragionamento
 * ad ogni frame di gioco (_process), ed espone l'API per manipolare credenze ed eventi da GDScript.
 */
class BDIAgentNative : public Node {
    GDCLASS(BDIAgentNative, Node)

private:
    String agent_name = "cleaner_robot"; ///< Nome univoco dell'agente associato ai file .asl generati.
    int cycles_per_frame = 1;            ///< Numero di step BDI eseguiti ad ogni tick del game loop (_process).
    bool active = true;                  ///< Stato di attivazione del ragionamento dell'agente.

    bdi::Agent* agent = nullptr;         ///< Puntatore all'istanza dell'agente BDI C++ sottostante.

protected:
    /**
     * @brief Registra proprietà, metodi e segnali della classe BDIAgentNative in ClassDB.
     */
    static void _bind_methods();

public:
    /** @brief Costruttore della classe BDIAgentNative. */
    BDIAgentNative();

    /** @brief Distruttore della classe BDIAgentNative. */
    ~BDIAgentNative();

    /**
     * @brief Callback invocata all'ingresso del nodo nell'albero della scena (SceneTree).
     */
    void _ready() override;

    /**
     * @brief Callback invocata ad ogni frame di gioco per far progredire il ciclo BDI.
     * @param delta Tempo trascorso dall'ultimo frame in secondi.
     */
    void _process(double delta) override;

    // Getters / Setters per le proprietà dell'Inspector di Godot

    /**
     * @brief Imposta il nome dell'agente BDI.
     * @param p_name Nome identificativo dell'agente (es. "cleaner_robot").
     */
    void set_agent_name(const String& p_name);

    /**
     * @brief Restituisce il nome dell'agente BDI.
     * @return Il nome dell'agente come godot::String.
     */
    String get_agent_name() const;

    /**
     * @brief Imposta il numero di cicli BDI per frame.
     * @param p_cycles Numero di cicli da eseguire ad ogni frame.
     */
    void set_cycles_per_frame(int p_cycles);

    /**
     * @brief Restituisce il numero di cicli BDI per frame.
     * @return Numero di cicli impostati.
     */
    int get_cycles_per_frame() const;

    /**
     * @brief Attiva o mette in pausa il ragionamento dell'agente BDI.
     * @param p_active true per attivare, false per mettere in pausa.
     */
    void set_active(bool p_active);

    /**
     * @brief Verifica se il ragionamento dell'agente è attivo.
     * @return true se attivo, false se in pausa.
     */
    bool is_active() const;

    // API di interfacciamento esposte a GDScript

    /**
     * @brief Aggiunge una credenza (fatto) alla memoria dell'agente da GDScript.
     * @param functor Nome del predicato (es. "sporco", "batteria").
     * @param args Lista degli argomenti associati (es. ["cucina"]).
     */
    void add_belief(const String& functor, const Array& args);

    /**
     * @brief Rimuove una credenza dalla memoria dell'agente da GDScript.
     * @param functor Nome del predicato da rimuovere.
     * @param args Argomenti del predicato da rimuovere.
     */
    void remove_belief(const String& functor, const Array& args);

    /**
     * @brief Verifica la presenza di una credenza nella memoria dell'agente.
     * @param functor Nome del predicato.
     * @param args Argomenti del predicato.
     * @return true se presente nella Belief Base, false altrimenti.
     */
    bool check_belief(const String& functor, const Array& args);

    /**
     * @brief Invia un nuovo evento o obiettivo alla coda dell'agente BDI.
     * @param trigger_type Tipo di trigger (es. "+!" per nuovo goal).
     * @param functor Nome dell'evento (es. "ispeziona").
     * @param args Lista degli argomenti associati.
     */
    void post_event(const String& trigger_type, const String& functor, const Array& args);

    /**
     * @brief Gestisce internamente l'emissione delle azioni esterne BDI verso GDScript.
     * @param action Nome dell'azione richiesta dal piano BDI.
     * @param args Lista degli argomenti dell'azione.
     * @param intention Puntatore all'intenzione sospesa.
     */
    void handle_env_action(const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention);
};

} // namespace godot

#endif // BDI_AGENT_NODE_HPP
