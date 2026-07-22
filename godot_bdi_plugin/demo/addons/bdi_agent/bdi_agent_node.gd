# ==============================================================================
# @file bdi_agent_node.gd
# @brief Nodo wrapper GDScript per l'integrazione dell'agente BDI in Godot Engine.
#
# Questo script definisce il nodo custom 'BDIAgentNode'. Agisce da ponte/interfaccia 
# tra la scena di gioco (GDScript/Inspector) ed il motore di ragionamento BDI 
# ad alte prestazioni scritto in C++ (caricato via GDExtension come 'BDIAgentNative').
# 
# Funzionalità principali:
# 1. Espone i parametri configurabili nell'Inspector di Godot (nome agente, cicli per frame, attivo).
# 2. Istanzia a runtime la classe nativa C++ 'BDIAgentNative' registrata in ClassDB.
# 3. Collega e ridireziona il segnale 'environment_action' ai nodi di gioco per le azioni fisiche 2D/3D.
# 4. Fornisce metodi helper GDScript (add_belief, remove_belief, check_belief, post_event)
#    per manipolare la memoria (Belief Base) e la coda degli eventi dell'agente BDI.
# ==============================================================================

@tool
class_name BDIAgentNode
extends Node

## Nome identificativo dell'agente BDI 
## (deve corrispondere al nome nel file .asl, es. "cleaner_robot" o "smart_robot")
@export var agent_name: String = "bdi agent"

## Numero di cicli di ragionamento BDI da eseguire ad ogni frame di gioco (_process)
@export var cycles_per_frame: int = 1

## Determina se il ragionamento dell'agente è attualmente attivo o in pausa
@export var active: bool = true

## Segnale emesso quando il motore BDI C++ richiede l'esecuzione di un'azione nel mondo di gioco.
## @param action_name Nome dell'azione da compiere (es. "muoviti", "pulisci", "ricarica")
## @param args Argomenti passati all'azione dall'agente (es. ["soggiorno"])
## @param handle Oggetto BDIActionHandle usato da GDScript per sbloccare l'intenzione tramite .complete() o .fail()
signal environment_action(action_name: String, args: Array, handle: Object)

## Riferimento interno all'istanza della classe C++ nativa 'BDIAgentNative' registrata in ClassDB
var _cpp_node: Node = null


## Inizializzazione del nodo al suo inserimento nell'albero della scena
func _ready():
	# Non eseguire la logica di runtime se il nodo viene aperto/ispezionato all'interno dell'Editor di Godot
	if Engine.is_editor_hint():
		return
		
	# Verifica se la classe C++ GDExtension nativa 'BDIAgentNative' è registrata ed istanziabile da ClassDB
	if ClassDB.class_exists("BDIAgentNative") and ClassDB.can_instantiate("BDIAgentNative"):
		print("[BDI Plugin GDScript] Initializing BDIAgentNode for agent: ", agent_name)
		var cpp_instance = ClassDB.instantiate("BDIAgentNative")
		
		# Se l'istanza C++ è stata creata correttamente
		if cpp_instance:
			_cpp_node = cpp_instance
			
			# Configura le proprietà dell'agente C++ con i valori impostati nell'Inspector di Godot
			_cpp_node.set("agent_name", agent_name)
			_cpp_node.set("cycles_per_frame", cycles_per_frame)
			_cpp_node.set("active", active)
			
			# Collega il segnale 'environment_action' emesso dal C++ alla callback interna di questo wrapper
			if _cpp_node.has_signal("environment_action"):
				_cpp_node.connect("environment_action", Callable(self, "_on_cpp_env_action"))
			
			# Aggiunge il nodo C++ come figlio per permettergli di ricevere le chiamate _process dal game loop
			add_child(_cpp_node)
	else:
		printerr("[BDI Plugin ERROR] Classe C++ BDIAgentNative NON trovata in ClassDB! Assicurarsi che la libreria GDExtension sia compilata.")


## Eseguito ad ogni frame del gioco per sincronizzare lo stato dell'Inspector con l'agente C++
func _process(_delta: float):
	if Engine.is_editor_hint():
		return
	if _cpp_node:
		_cpp_node.set("active", active)
		_cpp_node.set("cycles_per_frame", cycles_per_frame)


## Callback interna per l'inoltro del segnale 'environment_action' dal C++ a GDScript
func _on_cpp_env_action(action_name: String, args: Array, handle: Object):
	# Emette il segnale verso gli script della scena principale (es. main.gd)
	environment_action.emit(action_name, args, handle)


## Aggiunge una nuova credenza (Belief) alla memoria (Belief Base) dell'agente BDI C++
## @param functor Il nome del predicato/credenza (es. "sporco", "batteria")
## @param args Lista degli argomenti associati al fatto (es. ["cucina"])
func add_belief(functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("add_belief"):
		_cpp_node.call("add_belief", functor, args)


## Rimuove una credenza (Belief) dalla memoria (Belief Base) dell'agente BDI C++
## @param functor Il nome del predicato da rimuovere
## @param args Gli argomenti del predicato da rimuovere
func remove_belief(functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("remove_belief"):
		_cpp_node.call("remove_belief", functor, args)


## Verifica se una specifica credenza è attualmente presente nella memoria dell'agente C++
## @param functor Il nome del predicato da verificare
## @param args Gli argomenti da verificare
## @return true se la credenza è presente nella Belief Base, altrimenti false
func check_belief(functor: String, args: Array) -> bool:
	if _cpp_node and _cpp_node.has_method("check_belief"):
		return _cpp_node.call("check_belief", functor, args)
	return false


## Invia un nuovo evento o obiettivo alla coda degli eventi dell'agente BDI C++
## @param trigger_type Il tipo di trigger (es. "+!" per un nuovo obiettivo, "+" per l'aggiunta di una credenza)
## @param functor Il funtore dell'evento (es. "ispeziona", "clean_rooms")
## @param args Gli argomenti associati all'evento
func post_event(trigger_type: String, functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("post_event"):
		_cpp_node.call("post_event", trigger_type, functor, args)
