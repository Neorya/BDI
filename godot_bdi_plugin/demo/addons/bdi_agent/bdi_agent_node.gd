# ==============================================================================
# @file bdi_agent_node.gd
# @brief Nodo wrapper GDScript per l'agente BDI in Godot.
#
# Questo script definisce il nodo custom BDIAgentNode. Agisce da interfaccia tra 
# la scena di gioco (GDScript/Inspector) e il motore BDI ad alte prestazioni 
# scritto in C++ (caricato via GDExtension).
# 
# Funzionalità principali:
# 1. Espone i parametri configurabili (nome agente, cicli per frame, stato attivo) nell'Inspector.
# 2. Istanzia a runtime l'agente C++ nativo e ne incapsula i segnali e i metodi.
# 3. Inoltra il segnale 'environment_action' ai nodi di gioco per il controllo delle azioni fisiche.
# 4. Offre funzioni Helper GDScript per manipolare la Belief Base (add_belief, remove_belief, check_belief, post_event).
# ==============================================================================

@tool
class_name BDIAgentNode
extends Node

## Nome identificativo dell'agente BDI (deve corrispondere al nome nel file .asl, es. "smart_robot")
@export var agent_name: String = "cleaner_robot"

## Numero di cicli di ragionamento BDI da eseguire ad ogni frame di gioco (_process)
@export var cycles_per_frame: int = 1

## Determina se il ragionamento dell'agente è attualmente attivo o in pausa
@export var active: bool = true

## Segnale emesso quando il motore BDI richiede l'esecuzione di un'azione sull'ambiente.
## @param action_name Nome dell'azione da compiere (es. "move_to", "charge")
## @param args Argomenti passati all'azione dall'agente
## @param handle Oggetto BDIActionHandle usato da GDScript per chiamare complete() o fail()
signal environment_action(action_name: String, args: Array, handle: Object)

## Riferimento interno all'istanza della classe C++ nativa registrata in ClassDB
var _cpp_node: Node = null


## Inizializzazione del nodo al suo inserimento nell'albero della scena
func _ready():
	# Non eseguire la logica di runtime se il nodo è aperto all'interno dell'Editor di Godot
	if Engine.is_editor_hint():
		return
		
	# Se la classe C++ GDExtension nativa è registrata ed istanziabile da ClassDB
	if ClassDB.class_exists("BDIAgentNative") and ClassDB.can_instantiate("BDIAgentNative"):
		print("[BDI Plugin GDScript] Istanzio il nodo C++ BDIAgentNative per: ", agent_name)
		var cpp_instance = ClassDB.instantiate("BDIAgentNative")
		
		# Assicura che l'istanza generata sia effettivamente il nodo C++ nativo e non una ricorsione GDScript
		if cpp_instance:
			_cpp_node = cpp_instance
			_cpp_node.set("agent_name", agent_name)
			_cpp_node.set("cycles_per_frame", cycles_per_frame)
			_cpp_node.set("active", active)
			
			# Collega il segnale emesso dal C++ al gestore interno _on_cpp_env_action
			if _cpp_node.has_signal("environment_action"):
				_cpp_node.connect("environment_action", Callable(self, "_on_cpp_env_action"))
			
			add_child(_cpp_node)
	else:
		printerr("[BDI Plugin ERROR] Classe C++ BDIAgentNative NON trovata in ClassDB!")


## Eseguito ad ogni frame del gioco per sincronizzare le proprietà dell'Inspector con l'agente C++
func _process(_delta: float):
	if Engine.is_editor_hint():
		return
	if _cpp_node:
		_cpp_node.set("active", active)
		_cpp_node.set("cycles_per_frame", cycles_per_frame)


## Callback interna per l'inoltro del segnale 'environment_action' dal C++ a GDScript
func _on_cpp_env_action(action_name: String, args: Array, handle: Object):
	environment_action.emit(action_name, args, handle)


## Aggiunge una nuova credenza (Belief) alla memoria dell'agente BDI
## @param functor Il nome del predicato/credenza (es. "battery_low")
## @param args Lista degli argomenti del predicato (es. [15.0])
func add_belief(functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("add_belief"):
		_cpp_node.call("add_belief", functor, args)


## Rimuove una credenza (Belief) dalla memoria dell'agente BDI
## @param functor Il nome del predicato da rimuovere
## @param args Gli argomenti del predicato da rimuovere
func remove_belief(functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("remove_belief"):
		_cpp_node.call("remove_belief", functor, args)


## Verifica se una specifica credenza è attualmente presente nella memoria dell'agente
## @param functor Il nome del predicato da verificare
## @param args Gli argomenti da verificare
## @return true se la credenza esiste, altrimenti false
func check_belief(functor: String, args: Array) -> bool:
	if _cpp_node and _cpp_node.has_method("check_belief"):
		return _cpp_node.call("check_belief", functor, args)
	return false


## Invia un nuovo evento/stimolo alla coda degli eventi dell'agente BDI
## @param trigger_type Il tipo di trigger (es. "+!" per un nuovo obiettivo, "+" per una credenza aggiunta)
## @param functor Il funtore dell'evento (es. "clean_rooms")
## @param args Gli argomenti associati all'evento
func post_event(trigger_type: String, functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("post_event"):
		_cpp_node.call("post_event", trigger_type, functor, args)
