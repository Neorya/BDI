extends Node2D

# ==============================================================================
# Simulazione 2D Multi-Agente BDI per Godot 4
# Gestisce due figure 2D (Cleaner Robot & Smart Robot) guidate dai rispettivi
# agenti BDI scritti in AgentSpeak e compilati in C++ via GDExtension.
# ==============================================================================

# Mappa delle posizioni 2D delle stanze/stazioni nel mondo di gioco
var room_positions = {
	"caricabatterie": Vector2(200, 220),
	"cucina": Vector2(550, 220),
	"soggiorno": Vector2(900, 220),
	"salotto": Vector2(900, 220)
}

# Riferimenti ai nodi di gioco e agenti
@onready var cleaner_agent_node = $CleanerAgentNode
@onready var smart_agent_node = $SmartAgentNode

@onready var cleaner_robot_visual: Node2D = $Environment2D/CleanerRobotVisual
@onready var smart_robot_visual: Node2D = $Environment2D/SmartRobotVisual

@onready var dirt_cucina_visual: ColorRect = $Environment2D/Rooms/Cucina/DirtVisual
@onready var dirt_soggiorno_visual: ColorRect = $Environment2D/Rooms/Soggiorno/DirtVisual

@onready var log_text_edit: TextEdit = $UI/LogPanel/VBoxContainer/LogTextEdit

# Tweens per le animazioni di movimento in parallelo dei due robot
var cleaner_tween: Tween
var smart_tween: Tween

func _ready():
	log_message("=== Avvio Simulazione 2D Multi-Agente BDI ===")
	
	# Posizionamento iniziale dei robot alla base di ricarica
	cleaner_robot_visual.position = room_positions["caricabatterie"] + Vector2(-30, 0)
	smart_robot_visual.position = room_positions["caricabatterie"] + Vector2(30, 0)
	
	# Connessione dei segnali di azione emessi dal motore BDI C++
	cleaner_agent_node.environment_action.connect(_on_cleaner_agent_action)
	smart_agent_node.environment_action.connect(_on_smart_agent_action)
	
	# Stato iniziale dello sporco visibile nella scena
	dirt_cucina_visual.visible = true
	dirt_soggiorno_visual.visible = true
	
	log_message("[SISTEMA] Agenti collegati e pronti all'esecuzione.")


# ------------------------------------------------------------------------------
# GESTIONE AZIONI BDI - CLEANER ROBOT (Agente 1)
# ------------------------------------------------------------------------------
func _on_cleaner_agent_action(action_name: String, args: Array, action_handle: RefCounted):
	log_message("[CLEANER ROBOT BDI] Azione richiesta: " + action_name + "(" + str(args) + ")")
	
	match action_name:
		"muoviti":
			var target_room = str(args[0]) if args.size() > 0 else "caricabatterie"
			_move_robot(cleaner_robot_visual, target_room, Vector2(-30, 0), func():
				log_message("[CLEANER ROBOT] Raggiunta destinazione: " + target_room)
				action_handle.call("complete")
			)
			
		"pulisci":
			var room = str(args[0]) if args.size() > 0 else ""
			_clean_room_effect(cleaner_robot_visual, room, func():
				log_message("[CLEANER ROBOT] Pulizia completata in: " + room)
				action_handle.call("complete")
			)
			
		"ricarica":
			_recharge_effect(cleaner_robot_visual, func():
				log_message("[CLEANER ROBOT] Ricarica completata (100%).")
				action_handle.call("complete")
			)
			
		_:
			log_message("[CLEANER ROBOT] Azione generica completata: " + action_name)
			action_handle.call("complete")


# ------------------------------------------------------------------------------
# GESTIONE AZIONI BDI - SMART ROBOT (Agente 2)
# ------------------------------------------------------------------------------
func _on_smart_agent_action(action_name: String, args: Array, action_handle: RefCounted):
	log_message("[SMART ROBOT BDI] Azione richiesta: " + action_name + "(" + str(args) + ")")
	
	match action_name:
		"muoviti":
			var target_room = str(args[0]) if args.size() > 0 else "caricabatterie"
			_move_robot(smart_robot_visual, target_room, Vector2(30, 0), func():
				log_message("[SMART ROBOT] Raggiunta destinazione: " + target_room)
				action_handle.call("complete")
			)
			
		"pulisci":
			var room = str(args[0]) if args.size() > 0 else ""
			_clean_room_effect(smart_robot_visual, room, func():
				log_message("[SMART ROBOT] Pulizia completata in: " + room)
				action_handle.call("complete")
			)

		"ricarica":
			_recharge_effect(smart_robot_visual, func():
				log_message("[SMART ROBOT] Ricarica completata (100%).")
				action_handle.call("complete")
			)
			
		_:
			log_message("[SMART ROBOT] Azione generica completata: " + action_name)
			action_handle.call("complete")


# ------------------------------------------------------------------------------
# HELPER ANIMAZIONI E MOVIMENTO 2D
# ------------------------------------------------------------------------------
func _move_robot(robot_visual: Node2D, room_name: String, offset: Vector2, on_complete: Callable):
	var target_pos = room_positions.get(room_name, room_positions["caricabatterie"]) + offset
	
	var tween = create_tween()
	tween.set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_IN_OUT)
	tween.tween_property(robot_visual, "position", target_pos, 1.2)
	tween.tween_callback(on_complete)

func _clean_room_effect(robot_visual: Node2D, room_name: String, on_complete: Callable):
	# Nasconde l'effetto visivo dello sporco nella stanza
	if room_name == "cucina":
		dirt_cucina_visual.visible = false
	elif room_name == "soggiorno" or room_name == "salotto":
		dirt_soggiorno_visual.visible = false
		
	# Effetto visivo pulsing/lampeggio di pulizia sul robot
	var tween = create_tween()
	tween.tween_property(robot_visual, "scale", Vector2(1.3, 1.3), 0.2)
	tween.tween_property(robot_visual, "scale", Vector2(1.0, 1.0), 0.2)
	tween.tween_callback(on_complete)

func _recharge_effect(robot_visual: Node2D, on_complete: Callable):
	var tween = create_tween()
	tween.tween_property(robot_visual, "modulate", Color(1.5, 1.5, 0.5), 0.3)
	tween.tween_property(robot_visual, "modulate", Color(1.0, 1.0, 1.0), 0.3)
	tween.tween_callback(on_complete)


# ------------------------------------------------------------------------------
# INTERFACCIA UTENTE E CONTROLLI INTERATTIVI
# ------------------------------------------------------------------------------
func _on_btn_dirty_cucina_pressed():
	log_message("[UTENTE] Inserito sporco in Cucina.")
	dirt_cucina_visual.visible = true
	cleaner_agent_node.add_belief("sporco", ["cucina"])
	smart_agent_node.add_belief("dirt_detected", ["cucina"])
	cleaner_agent_node.post_event("+!", "ispeziona", [])
	smart_agent_node.post_event("+!", "clean_rooms", [])

func _on_btn_dirty_soggiorno_pressed():
	log_message("[UTENTE] Inserito sporco in Soggiorno.")
	dirt_soggiorno_visual.visible = true
	cleaner_agent_node.add_belief("sporco", ["soggiorno"])
	smart_agent_node.add_belief("dirt_detected", ["soggiorno"])
	cleaner_agent_node.post_event("+!", "ispeziona", [])
	smart_agent_node.post_event("+!", "clean_rooms", [])

func _on_btn_low_battery_cleaner_pressed():
	log_message("[UTENTE] Simulata Batteria Bassa (15%) su Cleaner Robot.")
	cleaner_agent_node.remove_belief("batteria", [100])
	cleaner_agent_node.add_belief("batteria", [15])
	cleaner_agent_node.post_event("+!", "ispeziona", [])

func _on_btn_low_battery_smart_pressed():
	log_message("[UTENTE] Simulata Batteria Bassa (15%) su Smart Robot.")
	smart_agent_node.remove_belief("battery_level", [80])
	smart_agent_node.add_belief("battery_level", [15])
	smart_agent_node.post_event("+!", "clean_rooms", [])

func log_message(text: String):
	print(text)
	if log_text_edit:
		log_text_edit.text += text + "\n"
