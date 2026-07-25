# ==============================================================================
# @file main.gd
# @brief Script principale di controllo della Simulazione 2D Multi-Agente BDI.
#
# Questo script gestisce la scena 2D interattiva principale in Godot 4.
# Si occupa di:
# 1. Coordinare la rappresentazione grafica 2D di due figure di robot (Cleaner Robot & Smart Robot).
# 2. Ricevere ed eseguire i segnali di azione emessi dal motore BDI C++ via GDExtension.
# 3. Animare lo spostamento dei robot 2D nello spazio di gioco usando i Tween di Godot.
# 4. Invocare 'action_handle.complete()' per sbloccare l'esecuzione dei piani BDI al termine dell'animazione.
# 5. Gestire l'interfaccia utente (UI) per inserire dinamicamente nuovo sporco o simulare la batteria bassa.
# ==============================================================================

extends Node2D

## Mappa delle posizioni 2D (coordinate Vector2) delle stanze e delle stazioni nel mondo di gioco
var room_positions = {
	"caricabatterie": Vector2(200, 220),
	"cucina": Vector2(550, 220),
	"soggiorno": Vector2(900, 220),
	"salotto": Vector2(900, 220)
}

## Riferimenti onready ai nodi wrapper GDScript per gli agenti BDI
@onready var cleaner_agent_node = $CleanerAgentNode
@onready var smart_agent_node = $SmartAgentNode

## Riferimenti onready ai nodi 2D che rappresentano le figure visive dei robot sullo schermo
@onready var cleaner_robot_visual: Node2D = $Environment2D/CleanerRobotVisual
@onready var smart_robot_visual: Node2D = $Environment2D/SmartRobotVisual

## Riferimenti onready agli elementi visivi dello sporco nelle rispettive stanze
@onready var dirt_cucina_visual: ColorRect = $Environment2D/Rooms/Cucina/DirtVisual
@onready var dirt_soggiorno_visual: ColorRect = $Environment2D/Rooms/Soggiorno/DirtVisual

## Riferimento al pannello di console testo dell'UI per la registrazione dei log di simulazione
@onready var log_text_edit: TextEdit = $UI/LogPanel/VBoxContainer/LogTextEdit

## Riferimenti onready alle barre della batteria visive ed etichette HUD
@onready var cleaner_battery_bar: ProgressBar = $Environment2D/CleanerRobotVisual/BatteryBar
@onready var smart_battery_bar: ProgressBar = $Environment2D/SmartRobotVisual/BatteryBar
@onready var cleaner_battery_label: Label = $UI/HeaderPanel/VBoxContainer/BatteryInfoContainer/CleanerBatteryLabel
@onready var smart_battery_label: Label = $UI/HeaderPanel/VBoxContainer/BatteryInfoContainer/SmartBatteryLabel

## Valori correnti della batteria
var cleaner_battery_val: float = 100.0
var smart_battery_val: float = 80.0

## Oggetti Tween per la gestione delle animazioni di movimento dei due robot in parallelo
var cleaner_tween: Tween
var smart_tween: Tween


## Inizializzazione della scena di simulazione 2D
func _ready():
	log_message("=== Avvio Simulazione 2D Multi-Agente BDI ===")
	
	# Posizionamento iniziale delle due figure 2D alla base di ricarica con un piccolo offset laterale
	cleaner_robot_visual.position = room_positions["caricabatterie"] + Vector2(-30, 0)
	smart_robot_visual.position = room_positions["caricabatterie"] + Vector2(30, 0)
	
	# Connessione dei segnali 'environment_action' emessi dai nodi BDI alle rispettive funzioni callback
	cleaner_agent_node.environment_action.connect(_on_cleaner_agent_action)
	smart_agent_node.environment_action.connect(_on_smart_agent_action)
	
	# Rendiamo visibile lo sporco iniziale nelle stanze per la dimostrazione
	dirt_cucina_visual.visible = true
	dirt_soggiorno_visual.visible = true
	
	_update_battery_ui()
	log_message("[SISTEMA] Agenti collegati e pronti all'esecuzione.")


## Aggiorna gli indici ed i segnalini visivi di carica della batteria
func _update_battery_ui():
	if cleaner_battery_bar:
		cleaner_battery_bar.value = cleaner_battery_val
	if smart_battery_bar:
		smart_battery_bar.value = smart_battery_val
		
	if cleaner_battery_label:
		var status = "🔋 OK" if cleaner_battery_val > 30 else "⚠️ LOW"
		cleaner_battery_label.text = "🤖 Cleaner: %d%% (%s)" % [int(cleaner_battery_val), status]
		
	if smart_battery_label:
		var status = "🔋 OK" if smart_battery_val > 20 else "⚠️ LOW"
		smart_battery_label.text = "🧠 Smart: %d%% (%s)" % [int(smart_battery_val), status]


# ------------------------------------------------------------------------------
# GESTIONE AZIONI BDI - CLEANER ROBOT (Agente 1)
# ------------------------------------------------------------------------------

## Callback invocata quando l'agente Cleaner Robot (C++) emette un'azione sull'ambiente
## @param action_name Nome dell'azione BDI da eseguire (es. "muoviti", "pulisci", "ricarica")
## @param args Argomenti dell'azione passati da AgentSpeak (es. ["soggiorno"])
## @param action_handle Oggetto BDIActionHandle usato per chiamare .complete() o .fail()
func _on_cleaner_agent_action(action_name: String, args: Array, action_handle: RefCounted):
	log_message("[CLEANER ROBOT BDI] Azione richiesta: " + action_name + "(" + str(args) + ")")
	
	match action_name:
		"muoviti":
			# Estrae la stanza di destinazione dagli argomenti dell'azione
			var target_room = str(args[0]) if args.size() > 0 else "caricabatterie"
			if cleaner_battery_val > 30.0 and target_room != "caricabatterie":
				cleaner_battery_val = max(35.0, cleaner_battery_val - 10.0)
				_update_battery_ui()
			# Avvia il movimento 2D del robot. Al termine, invoca action_handle.complete() per proseguire il piano BDI.
			_move_robot(cleaner_robot_visual, target_room, Vector2(-30, 0), func():
				log_message("[CLEANER ROBOT] Raggiunta destinazione: " + target_room)
				action_handle.call("complete")
			)
			
		"pulisci":
			var room = str(args[0]) if args.size() > 0 else ""
			# Esegue l'effetto grafico di pulizia ed il completamento dell'azione BDI
			_clean_room_effect(cleaner_robot_visual, room, func():
				log_message("[CLEANER ROBOT] Pulizia completata in: " + room)
				action_handle.call("complete")
			)
			
		"ricarica":
			# Esegue l'effetto di ricarica batteria graduale ed il completamento dell'azione BDI
			_recharge_effect(cleaner_robot_visual, true, func():
				log_message("[CLEANER ROBOT] Ricarica completata (100%).")
				action_handle.call("complete")
			)
			
		_:
			log_message("[CLEANER ROBOT] Azione generica completata: " + action_name)
			action_handle.call("complete")


# ------------------------------------------------------------------------------
# GESTIONE AZIONI BDI - SMART ROBOT (Agente 2)
# ------------------------------------------------------------------------------

## Callback invocata quando l'agente Smart Robot (C++) emette un'azione sull'ambiente
## @param action_name Nome dell'azione BDI da eseguire
## @param args Argomenti dell'azione passati da AgentSpeak
## @param action_handle Oggetto BDIActionHandle per il controllo dello stato dell'azione
func _on_smart_agent_action(action_name: String, args: Array, action_handle: RefCounted):
	log_message("[SMART ROBOT BDI] Azione richiesta: " + action_name + "(" + str(args) + ")")
	
	match action_name:
		"muoviti":
			var target_room = str(args[0]) if args.size() > 0 else "caricabatterie"
			if smart_battery_val > 20.0 and target_room != "caricabatterie":
				smart_battery_val = max(25.0, smart_battery_val - 10.0)
				_update_battery_ui()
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
			_recharge_effect(smart_robot_visual, false, func():
				log_message("[SMART ROBOT] Ricarica completata (100%).")
				action_handle.call("complete")
			)
			
		_:
			log_message("[SMART ROBOT] Azione generica completata: " + action_name)
			action_handle.call("complete")


# ------------------------------------------------------------------------------
# HELPER ANIMAZIONI E MOVIMENTO 2D
# ------------------------------------------------------------------------------

## Muove in modo fluido una figura 2D di un robot verso le coordinate di una stanza usando un Tween di Godot
## @param robot_visual Il nodo 2D del robot da muovere
## @param room_name Il nome della stanza di destinazione
## @param offset Lo spostamento laterale per evitare che i due robot si sovrappongano perfettamente
## @param on_complete La funzione callback da eseguire al raggiungimento della destinazione
func _move_robot(robot_visual: Node2D, room_name: String, offset: Vector2, on_complete: Callable):
	var target_pos = room_positions.get(room_name, room_positions["caricabatterie"]) + offset
	
	# Crea ed esegue l'animazione Tween con interpolazione cubica smooth (1.2 secondi)
	var tween = create_tween()
	tween.set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_IN_OUT)
	tween.tween_property(robot_visual, "position", target_pos, 1.2)
	tween.tween_callback(on_complete)


## Effettua l'animazione di pulizia della stanza (nasconde lo sporco e fa pulsing sul robot)
## @param robot_visual Il nodo 2D del robot che esegue la pulizia
## @param room_name Il nome della stanza pulita
## @param on_complete La funzione callback da eseguire al termine dell'effetto
func _clean_room_effect(robot_visual: Node2D, room_name: String, on_complete: Callable):
	# Nasconde l'elemento visivo dello sporco nella stanza corrispondente
	if room_name == "cucina":
		dirt_cucina_visual.visible = false
		cleaner_agent_node.remove_belief("sporco", ["cucina"])
		smart_agent_node.remove_belief("dirt_detected", ["cucina"])
	elif room_name == "soggiorno" or room_name == "salotto":
		dirt_soggiorno_visual.visible = false
		cleaner_agent_node.remove_belief("sporco", ["soggiorno"])
		smart_agent_node.remove_belief("dirt_detected", ["soggiorno"])
		
	# Effetto visivo di ingrandimento/pulsazione della figura 2D del robot
	var tween = create_tween()
	tween.tween_property(robot_visual, "scale", Vector2(1.3, 1.3), 0.2)
	tween.tween_property(robot_visual, "scale", Vector2(1.0, 1.0), 0.2)
	tween.tween_callback(on_complete)


## Effettua l'animazione visiva ed incrementale di ricarica della batteria alla stazione (3 secondi)
## @param robot_visual Il nodo 2D del robot che si sta ricaricando
## @param is_cleaner True se è Cleaner Robot, False se è Smart Robot
## @param on_complete La funzione callback da eseguire al termine della ricarica
func _recharge_effect(robot_visual: Node2D, is_cleaner: bool, on_complete: Callable):
	var start_val = cleaner_battery_val if is_cleaner else smart_battery_val
	var duration = 3.0 # Durata della ricarica graduale in secondi
	
	# Fa lampeggiare/pulsare visivamente il robot durante la carica (loop di 0.5s x 6 = 3.0s)
	var visual_tween = create_tween().set_loops(6)
	visual_tween.tween_property(robot_visual, "modulate", Color(1.5, 1.5, 0.5), 0.25)
	visual_tween.tween_property(robot_visual, "modulate", Color(1.0, 1.0, 1.0), 0.25)
	
	# Tween per incrementare gradualmente la percentuale di carica sulla barra visiva e sull'HUD
	var battery_tween = create_tween()
	battery_tween.set_trans(Tween.TRANS_LINEAR)
	
	battery_tween.tween_method(func(val: float):
		if is_cleaner:
			cleaner_battery_val = val
		else:
			smart_battery_val = val
		_update_battery_ui()
	, start_val, 100.0, duration)
	
	battery_tween.tween_callback(func():
		if is_cleaner:
			cleaner_battery_val = 100.0
		else:
			smart_battery_val = 100.0
		_update_battery_ui()
		on_complete.call()
	)


# ------------------------------------------------------------------------------
# INTERFACCIA UTENTE E CONTROLLI INTERATTIVI
# ------------------------------------------------------------------------------

## Callback del pulsante UI per aggiungere nuovo sporco in Cucina
func _on_btn_dirty_cucina_pressed():
	log_message("[UTENTE] Inserito sporco in Cucina.")
	dirt_cucina_visual.visible = true
	# Aggiorna la memoria (Belief Base) di entrambi i robot ed invia l'evento di ispezione
	cleaner_agent_node.add_belief("sporco", ["cucina"])
	smart_agent_node.add_belief("dirt_detected", ["cucina"])
	cleaner_agent_node.post_event("+!", "ispeziona", [])
	smart_agent_node.post_event("+!", "clean_rooms", [])


## Callback del pulsante UI per aggiungere nuovo sporco in Soggiorno
func _on_btn_dirty_soggiorno_pressed():
	log_message("[UTENTE] Inserito sporco in Soggiorno.")
	dirt_soggiorno_visual.visible = true
	cleaner_agent_node.add_belief("sporco", ["soggiorno"])
	smart_agent_node.add_belief("dirt_detected", ["soggiorno"])
	cleaner_agent_node.post_event("+!", "ispeziona", [])
	smart_agent_node.post_event("+!", "clean_rooms", [])


## Callback del pulsante UI per simulare la batteria bassa sul Cleaner Robot (15%)
func _on_btn_low_battery_cleaner_pressed():
	log_message("[UTENTE] Simulata Batteria Bassa (15%) su Cleaner Robot.")
	cleaner_battery_val = 15.0
	_update_battery_ui()
	cleaner_agent_node.remove_belief("batteria", [100])
	cleaner_agent_node.add_belief("batteria", [15])
	cleaner_agent_node.post_event("+!", "ispeziona", [])


## Callback del pulsante UI per simulare la batteria bassa sullo Smart Robot (15%)
func _on_btn_low_battery_smart_pressed():
	log_message("[UTENTE] Simulata Batteria Bassa (15%) su Smart Robot.")
	smart_battery_val = 15.0
	_update_battery_ui()
	smart_agent_node.remove_belief("battery_level", [80])
	smart_agent_node.remove_belief("battery_level", [100])
	smart_agent_node.add_belief("battery_level", [15])
	smart_agent_node.post_event("+!", "clean_rooms", [])


## Aggiunge una riga di testo sia alla console di output di sistema (print) sia al pannello di log visivo dell'UI
## @param text Il messaggio di testo da registrare
func log_message(text: String):
	print(text)
	if log_text_edit:
		log_text_edit.text += text + "\n"
