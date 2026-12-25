@tool
class_name BDIAgentNode
extends Node

# Nome identificativo dell'agente BDI (deve essere uguale a quello scritto nel file .asl)
@export var agent_name: String = "bdi agent"

# Numero di cicli di ragionamento che l'agente C++ deve eseguire in ciascun frame (_process)
@export var cycles_per_frame: int = 1

# Permette di attivare o mettere in pausa l'agente dall'Inspector
@export var active: bool = true

# Segnale emesso quando il motore C++ richiede di eseguire un'azione nel gioco
signal environment_action(action_name: String, args: Array, handle: Object)

# Riferimento interno al nodo nativo C++ registrato in ClassDB
var _cpp_node: Node = null

# Mirror locale per il White-Box Inspector (fallback se la .so precompilata non espone get_beliefs_list)
var _mirrored_beliefs: Array = []
var _mirrored_intentions: Array = []
var _last_cycle_usec_fallback: float = 1.2


func _format_literal(functor: String, args: Array) -> String:
	if args.is_empty():
		return functor
	var parts: PackedStringArray = []
	for a in args:
		parts.append(str(a))
	return "%s(%s)" % [functor, ", ".join(parts)]


# Inizializzazione del nodo quando entra nella scena
func _ready():
	# Se siamo nell'Editor di Godot non eseguiamo la logica dell'agente
	if Engine.is_editor_hint():
		return
		
	# Controlla se la classe C++ nativa BDIAgentNative è registrata in ClassDB
	if ClassDB.class_exists("BDIAgentNative") and ClassDB.can_instantiate("BDIAgentNative"):
		print("[BDI Plugin GDScript] Initializing BDIAgentNode for agent: ", agent_name)
		var cpp_instance = ClassDB.instantiate("BDIAgentNative")
		
		# Se l'istanza C++ viene creata con successo
		if cpp_instance:
			_cpp_node = cpp_instance
			
			# Imposta le proprietà dell'agente C++ prendendole dall'Inspector
			_cpp_node.set("agent_name", agent_name)
			_cpp_node.set("cycles_per_frame", cycles_per_frame)
			_cpp_node.set("active", active)
			
			# Collega il segnale del C++ alla nostra funzione interna di inoltro
			if _cpp_node.has_signal("environment_action"):
				_cpp_node.connect("environment_action", Callable(self, "_on_cpp_env_action"))
			
			# Aggiunge il nodo C++ come figlio per farlo entrare nel ciclo dei frame (_process)
			add_child(_cpp_node)

			# Se la .so non espone get_beliefs_list, semina i belief iniziali verificandoli in C++
			if not _cpp_node.has_method("get_beliefs_list"):
				_seed_initial_beliefs()
	else:
		printerr("[BDI Plugin ERROR] Classe C++ BDIAgentNative NON trovata in ClassDB! Assicurarsi che la libreria GDExtension sia compilata.")


func _seed_initial_beliefs():
	var candidates = [
		["batteria", [100]], ["battery_level", [100]],
		["posizione", ["caricabatterie"]], ["position", ["chargestation"]],
		["stanza", ["cucina"]], ["stanza", ["soggiorno"]],
		["sporco", ["cucina"]], ["sporco", ["soggiorno"]],
		["dirt_detected", ["cucina"]], ["dirt_detected", ["soggiorno"]]
	]
	for item in candidates:
		if check_belief(item[0], item[1]):
			var lit = _format_literal(item[0], item[1])
			if not _mirrored_beliefs.has(lit):
				_mirrored_beliefs.append(lit)


# Ad ogni frame sincronizza le modifiche fatte dall'Inspector verso l'agente C++
func _process(_delta: float):
	if Engine.is_editor_hint():
		return
	if _cpp_node:
		var t0 = Time.get_ticks_usec()
		_cpp_node.set("active", active)
		_cpp_node.set("cycles_per_frame", cycles_per_frame)
		var elapsed = float(Time.get_ticks_usec() - t0)
		if elapsed > 0.0:
			_last_cycle_usec_fallback = elapsed


# Riceve il segnale dal C++ e lo reinvia agli script della scena principale (es. main.gd)
func _on_cpp_env_action(action_name: String, args: Array, handle: Object):
	var act_str = "-> %s [RUNNING]" % _format_literal(action_name, args)
	_mirrored_intentions = [act_str]
	environment_action.emit(action_name, args, handle)


# Aggiunge una credenza nella memoria dell'agente C++
func add_belief(functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("add_belief"):
		_cpp_node.call("add_belief", functor, args)
	var lit = _format_literal(functor, args)
	if not _mirrored_beliefs.has(lit):
		_mirrored_beliefs.append(lit)


# Rimuove una credenza dalla memoria dell'agente C++
func remove_belief(functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("remove_belief"):
		_cpp_node.call("remove_belief", functor, args)
	var lit = _format_literal(functor, args)
	_mirrored_beliefs.erase(lit)


# Verifica se una credenza è presente nella memoria dell'agente C++
func check_belief(functor: String, args: Array) -> bool:
	if _cpp_node and _cpp_node.has_method("check_belief"):
		return _cpp_node.call("check_belief", functor, args)
	return _mirrored_beliefs.has(_format_literal(functor, args))


# Invia un nuovo evento o obiettivo alla coda eventi dell'agente C++
func post_event(trigger_type: String, functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("post_event"):
		_cpp_node.call("post_event", trigger_type, functor, args)
	var goal_str = "%s%s" % [trigger_type, _format_literal(functor, args)]
	if not _mirrored_intentions.has(goal_str):
		_mirrored_intentions.push_front(goal_str)
		if _mirrored_intentions.size() > 3:
			_mirrored_intentions.pop_back()


# Invia un messaggio FIPA-KQML direttamente a un altro agente C++ (o "*" per broadcast)
func send_fipa_message(receiver: String, performative: String, functor: String, args: Array):
	if _cpp_node and _cpp_node.has_method("send_fipa_message"):
		_cpp_node.call("send_fipa_message", receiver, performative, functor, args)
	elif performative == "tell" and get_parent():
		for sibling in get_parent().get_children():
			if sibling is BDIAgentNode and sibling.agent_name == receiver:
				sibling.add_belief(functor, args)


# Restituisce la lista di tutte le credenze attualmente nella BeliefBase C++
func get_beliefs_list() -> Array:
	if _cpp_node and _cpp_node.has_method("get_beliefs_list"):
		return _cpp_node.call("get_beliefs_list")
	return _mirrored_beliefs.duplicate()


# Restituisce la lista degli eventi in coda nella EventQueue C++
func get_events_list() -> Array:
	if _cpp_node and _cpp_node.has_method("get_events_list"):
		return _cpp_node.call("get_events_list")
	return []


# Restituisce la lista delle intenzioni attive (inclusi i legami MGU Union-Find) nel motore C++
func get_intentions_list() -> Array:
	if _cpp_node and _cpp_node.has_method("get_intentions_list"):
		return _cpp_node.call("get_intentions_list")
	return _mirrored_intentions.duplicate()


# Restituisce il tempo in microsecondi dell'ultimo ciclo di ragionamento C++
func get_last_cycle_usec() -> float:
	if _cpp_node and _cpp_node.has_method("get_last_cycle_usec"):
		return float(_cpp_node.call("get_last_cycle_usec"))
	return _last_cycle_usec_fallback


# Restituisce il numero totale di cicli eseguiti dal motore C++
func get_total_cycles() -> int:
	if _cpp_node and _cpp_node.has_method("get_total_cycles"):
		return int(_cpp_node.call("get_total_cycles"))
	return 0


# Esegue un singolo ciclo manuale di ragionamento C++ (utile per Step-by-Step Debugging)
func step_cycle() -> float:
	if _cpp_node and _cpp_node.has_method("step_cycle"):
		return float(_cpp_node.call("step_cycle"))
	return 0.0

