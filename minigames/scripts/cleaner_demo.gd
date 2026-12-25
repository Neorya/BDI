extends Node2D

# Room coordinates in the 2D viewport (updated dynamically on resize)
var room_positions = {
	"caricabatterie": Vector2(240, 256),
	"chargestation": Vector2(240, 256),
	"dock": Vector2(240, 256),
	"charging_dock": Vector2(240, 256),
	"cucina": Vector2(640, 256),
	"kitchen": Vector2(640, 256),
	"soggiorno": Vector2(1040, 256),
	"salotto": Vector2(1040, 256),
	"living_room": Vector2(1040, 256)
}

# Display names for clean English logs & status labels
const ROOM_DISPLAY = {
	"caricabatterie": "Charging Dock",
	"chargestation": "Charging Dock",
	"dock": "Charging Dock",
	"charging_dock": "Charging Dock",
	"cucina": "Kitchen",
	"kitchen": "Kitchen",
	"soggiorno": "Living Room",
	"salotto": "Living Room",
	"living_room": "Living Room"
}

const ACTION_DISPLAY = {
	"muoviti": "move_to",
	"pulisci": "clean_room",
	"ricarica": "recharge"
}

@onready var cleaner_agent_node = $CleanerAgentNode
@onready var smart_agent_node = $SmartAgentNode

@onready var cleaner_robot_visual: Node2D = $Environment2D/CleanerRobotVisual
@onready var smart_robot_visual: Node2D = $Environment2D/SmartRobotVisual
@onready var cleaner_status_label: Label = $Environment2D/CleanerRobotVisual/StatusLabel
@onready var smart_status_label: Label = $Environment2D/SmartRobotVisual/StatusLabel
@onready var cleaner_thought: Label = $Environment2D/CleanerRobotVisual/ThoughtBubble
@onready var smart_thought: Label = $Environment2D/SmartRobotVisual/ThoughtBubble

@onready var dirt_cucina_visual: ColorRect = $Environment2D/Rooms/Cucina/DirtVisual
@onready var dirt_soggiorno_visual: ColorRect = $Environment2D/Rooms/Soggiorno/DirtVisual

@onready var cleaner_battery_bar: ProgressBar = $Environment2D/CleanerRobotVisual/BatteryBar
@onready var smart_battery_bar: ProgressBar = $Environment2D/SmartRobotVisual/BatteryBar

@onready var fps_label: Label = $UI/HeaderPanel/VBoxContainer/BatteryInfoContainer/FpsLabel
@onready var cleaner_battery_label: Label = $UI/HeaderPanel/VBoxContainer/BatteryInfoContainer/CleanerBatteryLabel
@onready var smart_battery_label: Label = $UI/HeaderPanel/VBoxContainer/BatteryInfoContainer/SmartBatteryLabel

@onready var cleaner_inspector_body: RichTextLabel = $UI/InspectorRow/CleanerInspector/VBox/Body
@onready var smart_inspector_body: RichTextLabel = $UI/InspectorRow/SmartInspector/VBox/Body
@onready var log_text_edit: TextEdit = $UI/InspectorRow/LogPanel/VBoxContainer/LogTextEdit
@onready var pause_btn: Button = $UI/ControlsContainer/BtnPauseResume

var cleaner_battery_val: float = 100.0
var smart_battery_val: float = 80.0
var cleaner_bdi_battery: int = 100
var smart_bdi_battery: int = 80

var cleaner_tween: Tween = null
var smart_tween: Tween = null
var cleaner_current_room: String = "caricabatterie"
var smart_current_room: String = "caricabatterie"
var cleaner_busy: bool = false
var smart_busy: bool = false
var pending_rooms: Array[String] = []
var agents_paused: bool = false
var _inspector_timer: float = 0.0
var _initial_split_done: bool = false


func _drain_cleaner_battery(amount: int):
	var old_val = cleaner_bdi_battery
	cleaner_bdi_battery = max(5, cleaner_bdi_battery - amount)
	cleaner_battery_val = float(cleaner_bdi_battery)
	cleaner_agent_node.remove_belief("batteria", [old_val])
	cleaner_agent_node.remove_belief("batteria", [100])
	cleaner_agent_node.add_belief("batteria", [cleaner_bdi_battery])
	_update_battery_ui()


func _drain_smart_battery(amount: int):
	var old_val = smart_bdi_battery
	smart_bdi_battery = max(5, smart_bdi_battery - amount)
	smart_battery_val = float(smart_bdi_battery)
	smart_agent_node.remove_belief("battery_level", [old_val])
	smart_agent_node.remove_belief("battery_level", [80])
	smart_agent_node.remove_belief("battery_level", [100])
	smart_agent_node.add_belief("battery_level", [smart_bdi_battery])
	_update_battery_ui()


func _show_thought(is_cleaner: bool, msg: String):
	var lbl = cleaner_thought if is_cleaner else smart_thought
	if lbl:
		lbl.text = msg
		var t = create_tween()
		t.tween_interval(2.4)
		t.tween_callback(func():
			if lbl.text == msg:
				lbl.text = ""
		)


func _ready():
	_setup_dynamic_layout()
	get_viewport().size_changed.connect(_setup_dynamic_layout)

	cleaner_agent_node.environment_action.connect(_on_cleaner_agent_action)
	smart_agent_node.environment_action.connect(_on_smart_agent_action)

	dirt_cucina_visual.visible = true
	dirt_soggiorno_visual.visible = true

	_update_battery_ui()
	_refresh_whitebox_inspector()
	log_message("=== VEsNA-ProC++ 2D Multi-Agent BDI Demo Started ===")
	log_message("[SYSTEM] Press F11 to toggle fullscreen. Agents active at 60 FPS.")


func _unhandled_input(event: InputEvent):
	if event is InputEventKey and event.pressed and event.keycode == KEY_F11:
		var mode = DisplayServer.window_get_mode()
		if mode == DisplayServer.WINDOW_MODE_FULLSCREEN:
			DisplayServer.window_set_mode(DisplayServer.WINDOW_MODE_WINDOWED)
		else:
			DisplayServer.window_set_mode(DisplayServer.WINDOW_MODE_FULLSCREEN)


func _process(delta: float):
	if not _initial_split_done:
		_initial_split_done = true
		# Split initial workload cleanly: Smart handles Kitchen, Cleaner handles Living Room
		smart_agent_node.remove_belief("dirt_detected", ["soggiorno"])
		cleaner_agent_node.send_fipa_message("smart_robot", "tell", "claimed", ["soggiorno"])
		smart_agent_node.send_fipa_message("cleaner_robot", "tell", "claimed", ["cucina"])
		_show_thought(true, "Claiming Living Room! (FIPA)")
		_show_thought(false, "Claiming Kitchen! (FIPA)")

	_inspector_timer += delta
	if _inspector_timer >= 0.12:
		_inspector_timer = 0.0
		_update_battery_ui()
		_refresh_whitebox_inspector()
		_try_dispatch_pending()


func _setup_dynamic_layout():
	var viewport_size = get_viewport_rect().size
	var bg = get_node_or_null("Environment2D/Background")
	if bg:
		bg.size = viewport_size

	var center_y = viewport_size.y * 0.36
	var left_x = viewport_size.x * 0.19
	var center_x = viewport_size.x * 0.50
	var right_x = viewport_size.x * 0.81

	room_positions["caricabatterie"] = Vector2(left_x, center_y)
	room_positions["chargestation"] = room_positions["caricabatterie"]
	room_positions["dock"] = room_positions["caricabatterie"]
	room_positions["charging_dock"] = room_positions["caricabatterie"]
	room_positions["cucina"] = Vector2(center_x, center_y)
	room_positions["kitchen"] = room_positions["cucina"]
	room_positions["soggiorno"] = Vector2(right_x, center_y)
	room_positions["salotto"] = room_positions["soggiorno"]
	room_positions["living_room"] = room_positions["soggiorno"]

	var corridor = get_node_or_null("Environment2D/Corridor")
	if corridor:
		corridor.position = Vector2(left_x, center_y - 8.0)
		corridor.size = Vector2(right_x - left_x, 16.0)

	if has_node("Environment2D/Rooms/Caricabatterie"):
		get_node("Environment2D/Rooms/Caricabatterie").position = room_positions["caricabatterie"]
	if has_node("Environment2D/Rooms/Cucina"):
		get_node("Environment2D/Rooms/Cucina").position = room_positions["cucina"]
	if has_node("Environment2D/Rooms/Soggiorno"):
		get_node("Environment2D/Rooms/Soggiorno").position = room_positions["soggiorno"]

	# Keep robots at their current room without teleporting mid-tween
	if cleaner_robot_visual and (cleaner_tween == null or not cleaner_tween.is_valid()):
		cleaner_robot_visual.position = room_positions.get(cleaner_current_room, room_positions["caricabatterie"]) + Vector2(-38, 0)
	if smart_robot_visual and (smart_tween == null or not smart_tween.is_valid()):
		smart_robot_visual.position = room_positions.get(smart_current_room, room_positions["caricabatterie"]) + Vector2(38, 0)


func _update_battery_ui():
	if cleaner_battery_bar:
		cleaner_battery_bar.value = cleaner_battery_val
	if smart_battery_bar:
		smart_battery_bar.value = smart_battery_val

	if fps_label:
		fps_label.text = "%d FPS" % Engine.get_frames_per_second()

	var c_usec = cleaner_agent_node.get_last_cycle_usec()
	var s_usec = smart_agent_node.get_last_cycle_usec()

	if cleaner_battery_label:
		var status = "OK" if cleaner_battery_val > 30 else "LOW"
		cleaner_battery_label.text = "Cleaner: %d%% (%s) · %.1f us/cycle" % [int(cleaner_battery_val), status, c_usec]

	if smart_battery_label:
		var status = "OK" if smart_battery_val > 20 else "LOW"
		smart_battery_label.text = "Smart: %d%% (%s) · %.1f us/cycle" % [int(smart_battery_val), status, s_usec]


func _format_bdi_term(raw: String) -> String:
	return raw.replace("caricabatterie", "charging_dock") \
		.replace("cucina", "kitchen") \
		.replace("soggiorno", "living_room") \
		.replace("batteria", "battery") \
		.replace("posizione", "position") \
		.replace("stanza", "room") \
		.replace("sporco", "dirty") \
		.replace("ispeziona", "inspect_rooms") \
		.replace("pulisci_se_sporco", "clean_if_dirty") \
		.replace("ricarica", "recharge")


func _refresh_whitebox_inspector():
	if cleaner_inspector_body:
		var beliefs = cleaner_agent_node.get_beliefs_list()
		var intentions = cleaner_agent_node.get_intentions_list()
		var b_strs: PackedStringArray = []
		for b in beliefs:
			b_strs.append(_format_bdi_term(str(b)))
		var i_strs: PackedStringArray = []
		for it in intentions:
			i_strs.append(_format_bdi_term(str(it)))
		cleaner_inspector_body.text = "[b][color=#88ccff]BELIEFS (%d):[/color][/b]\n%s\n\n[b][color=#ffd27d]INTENTIONS (%d):[/color][/b]\n%s" % [
			b_strs.size(),
			(", ".join(b_strs) if b_strs.size() > 0 else "(none)"),
			i_strs.size(),
			("\n".join(i_strs) if i_strs.size() > 0 else "(standby)")
		]

	if smart_inspector_body:
		var beliefs = smart_agent_node.get_beliefs_list()
		var intentions = smart_agent_node.get_intentions_list()
		var b_strs: PackedStringArray = []
		for b in beliefs:
			b_strs.append(_format_bdi_term(str(b)))
		var i_strs: PackedStringArray = []
		for it in intentions:
			i_strs.append(_format_bdi_term(str(it)))
		smart_inspector_body.text = "[b][color=#80f0b0]BELIEFS (%d):[/color][/b]\n%s\n\n[b][color=#ffd27d]INTENTIONS (%d):[/color][/b]\n%s" % [
			b_strs.size(),
			(", ".join(b_strs) if b_strs.size() > 0 else "(none)"),
			i_strs.size(),
			("\n".join(i_strs) if i_strs.size() > 0 else "(standby)")
		]


func _on_cleaner_agent_action(action_name: String, args: Array, action_handle: RefCounted):
	var raw_arg = str(args[0]) if args.size() > 0 else ""
	var nice_action = ACTION_DISPLAY.get(action_name, action_name)
	var nice_arg = ROOM_DISPLAY.get(raw_arg, raw_arg)
	log_message("[CLEANER] Action: %s(%s) -> SUSPENDED" % [nice_action, nice_arg])

	match action_name:
		"muoviti", "move_to", "move":
			var target_room = raw_arg if raw_arg != "" else "caricabatterie"
			cleaner_busy = (target_room != "caricabatterie" and target_room != "chargestation")
			cleaner_status_label.text = "Moving -> " + ROOM_DISPLAY.get(target_room, target_room)
			if cleaner_busy:
				_drain_cleaner_battery(10)
			_move_robot(true, cleaner_robot_visual, target_room, Vector2(-38, 0), func():
				cleaner_current_room = target_room
				if target_room == "caricabatterie" or target_room == "chargestation":
					cleaner_busy = false
					cleaner_status_label.text = "Standby at Dock"
				else:
					cleaner_status_label.text = "At " + ROOM_DISPLAY.get(target_room, target_room)
				log_message("[CLEANER] Reached %s -> handle.complete()" % ROOM_DISPLAY.get(target_room, target_room))
				action_handle.call("complete")
			)

		"pulisci", "clean_room", "clean":
			cleaner_status_label.text = "Cleaning " + nice_arg + "..."
			_drain_cleaner_battery(15)
			_clean_room_effect(cleaner_robot_visual, raw_arg, func():
				cleaner_busy = false
				cleaner_status_label.text = "Cleaned " + nice_arg
				smart_agent_node.remove_belief("claimed", [raw_arg])
				log_message("[CLEANER] Cleaned %s (Battery: %d%%) -> handle.complete()" % [nice_arg, cleaner_bdi_battery])
				action_handle.call("complete")
			)

		"ricarica", "recharge":
			cleaner_busy = true
			cleaner_status_label.text = "Recharging..."
			_show_thought(true, "B=%d%% <= 30%%: Recharging!" % cleaner_bdi_battery)
			_recharge_effect(cleaner_robot_visual, true, func():
				cleaner_agent_node.remove_belief("batteria", [cleaner_bdi_battery])
				cleaner_bdi_battery = 100
				cleaner_battery_val = 100.0
				cleaner_agent_node.add_belief("batteria", [100])
				cleaner_busy = false
				cleaner_status_label.text = "Charged (100%)"
				log_message("[CLEANER] Recharged to 100% -> handle.complete()")
				action_handle.call("complete")
			)

		_:
			action_handle.call("complete")


func _on_smart_agent_action(action_name: String, args: Array, action_handle: RefCounted):
	var raw_arg = str(args[0]) if args.size() > 0 else ""
	var nice_action = ACTION_DISPLAY.get(action_name, action_name)
	var nice_arg = ROOM_DISPLAY.get(raw_arg, raw_arg)
	log_message("[SMART] Action: %s(%s) -> SUSPENDED" % [nice_action, nice_arg])

	match action_name:
		"muoviti", "move_to", "move":
			var target_room = raw_arg if raw_arg != "" else "caricabatterie"
			smart_busy = (target_room != "caricabatterie" and target_room != "chargestation")
			smart_status_label.text = "Moving -> " + ROOM_DISPLAY.get(target_room, target_room)
			if smart_busy:
				_drain_smart_battery(10)
			_move_robot(false, smart_robot_visual, target_room, Vector2(38, 0), func():
				smart_current_room = target_room
				if target_room == "caricabatterie" or target_room == "chargestation":
					smart_busy = false
					smart_status_label.text = "Standby at Dock"
				else:
					smart_status_label.text = "At " + ROOM_DISPLAY.get(target_room, target_room)
				log_message("[SMART] Reached %s -> handle.complete()" % ROOM_DISPLAY.get(target_room, target_room))
				action_handle.call("complete")
			)

		"pulisci", "clean_room", "clean":
			smart_status_label.text = "Cleaning " + nice_arg + "..."
			_drain_smart_battery(15)
			_clean_room_effect(smart_robot_visual, raw_arg, func():
				smart_busy = false
				smart_status_label.text = "Cleaned " + nice_arg
				cleaner_agent_node.remove_belief("claimed", [raw_arg])
				log_message("[SMART] Cleaned %s (Battery: %d%%) -> handle.complete()" % [nice_arg, smart_bdi_battery])
				action_handle.call("complete")
			)

		"ricarica", "recharge":
			smart_busy = true
			smart_status_label.text = "Recharging..."
			_show_thought(false, "B=%d%% <= 20%%: Recharging!" % smart_bdi_battery)
			_recharge_effect(smart_robot_visual, false, func():
				smart_agent_node.remove_belief("battery_level", [smart_bdi_battery])
				smart_bdi_battery = 100
				smart_battery_val = 100.0
				smart_agent_node.add_belief("battery_level", [100])
				smart_busy = false
				smart_status_label.text = "Charged (100%)"
				log_message("[SMART] Recharged to 100% -> handle.complete()")
				action_handle.call("complete")
			)

		_:
			action_handle.call("complete")


func _move_robot(is_cleaner: bool, robot_visual: Node2D, room_name: String, offset: Vector2, on_complete: Callable):
	var target_pos = room_positions.get(room_name, room_positions["caricabatterie"]) + offset
	var tween = create_tween()
	if is_cleaner:
		cleaner_tween = tween
	else:
		smart_tween = tween
	tween.set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_IN_OUT)
	tween.tween_property(robot_visual, "position", target_pos, 1.35)
	tween.tween_callback(on_complete)


func _clean_room_effect(robot_visual: Node2D, room_name: String, on_complete: Callable):
	if room_name == "cucina" or room_name == "kitchen":
		dirt_cucina_visual.visible = false
		cleaner_agent_node.remove_belief("sporco", ["cucina"])
		smart_agent_node.remove_belief("dirt_detected", ["cucina"])
	elif room_name == "soggiorno" or room_name == "salotto" or room_name == "living_room":
		dirt_soggiorno_visual.visible = false
		cleaner_agent_node.remove_belief("sporco", ["soggiorno"])
		smart_agent_node.remove_belief("dirt_detected", ["soggiorno"])

	var tween = create_tween()
	tween.tween_property(robot_visual, "scale", Vector2(1.28, 1.28), 0.22)
	tween.tween_property(robot_visual, "scale", Vector2(1.0, 1.0), 0.22)
	tween.tween_callback(on_complete)


func _recharge_effect(robot_visual: Node2D, is_cleaner: bool, on_complete: Callable):
	var start_val = cleaner_battery_val if is_cleaner else smart_battery_val
	var duration = 2.6

	var visual_tween = create_tween().set_loops(5)
	visual_tween.tween_property(robot_visual, "modulate", Color(1.45, 1.45, 0.6), 0.25)
	visual_tween.tween_property(robot_visual, "modulate", Color(1.0, 1.0, 1.0), 0.25)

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


func _try_dispatch_pending():
	if pending_rooms.is_empty():
		return
	var next_room = pending_rooms[0]
	var cleaner_ok = (cleaner_bdi_battery > 30) and not cleaner_busy
	var smart_ok = (smart_bdi_battery > 20) and not smart_busy
	if cleaner_ok or smart_ok:
		pending_rooms.pop_front()
		_dispatch_dirt_task(next_room, next_room == "cucina")


func _dispatch_dirt_task(room_key: String, prefer_smart: bool):
	var nice_room = ROOM_DISPLAY.get(room_key, room_key)
	var cleaner_ok = (cleaner_bdi_battery > 30) and not cleaner_busy
	var smart_ok = (smart_bdi_battery > 20) and not smart_busy

	# Always assign exclusively to ONE robot (never both!)
	if prefer_smart:
		if smart_ok:
			smart_busy = true
			_show_thought(false, "I'll take %s! (FIPA tell)" % nice_room)
			log_message("[FIPA-KQML] smart_robot -> cleaner_robot: tell(claimed(%s))" % nice_room)
			smart_agent_node.send_fipa_message("cleaner_robot", "tell", "claimed", [room_key])
			smart_agent_node.add_belief("dirt_detected", [room_key])
			smart_agent_node.post_event("+!", "clean_rooms", [])
		elif cleaner_ok:
			cleaner_busy = true
			_show_thought(true, "Smart busy/low -> I'll take %s!" % nice_room)
			log_message("[FIPA-KQML] cleaner_robot -> smart_robot: tell(claimed(%s))" % nice_room)
			cleaner_agent_node.send_fipa_message("smart_robot", "tell", "claimed", [room_key])
			cleaner_agent_node.add_belief("sporco", [room_key])
			cleaner_agent_node.post_event("+!", "ispeziona", [])
		else:
			if not pending_rooms.has(room_key):
				pending_rooms.append(room_key)
			log_message("[SYSTEM] Both robots busy or recharging — %s queued." % nice_room)
			if cleaner_bdi_battery <= 30 and not cleaner_busy:
				cleaner_agent_node.post_event("+!", "ispeziona", [])
			if smart_bdi_battery <= 20 and not smart_busy:
				smart_agent_node.post_event("+!", "clean_rooms", [])
	else:
		if cleaner_ok:
			cleaner_busy = true
			_show_thought(true, "I'll take %s! (FIPA tell)" % nice_room)
			log_message("[FIPA-KQML] cleaner_robot -> smart_robot: tell(claimed(%s))" % nice_room)
			cleaner_agent_node.send_fipa_message("smart_robot", "tell", "claimed", [room_key])
			cleaner_agent_node.add_belief("sporco", [room_key])
			cleaner_agent_node.post_event("+!", "ispeziona", [])
		elif smart_ok:
			smart_busy = true
			_show_thought(false, "Cleaner low/busy -> I'll take %s!" % nice_room)
			log_message("[FIPA-KQML] smart_robot -> cleaner_robot: tell(claimed(%s))" % nice_room)
			smart_agent_node.send_fipa_message("cleaner_robot", "tell", "claimed", [room_key])
			smart_agent_node.add_belief("dirt_detected", [room_key])
			smart_agent_node.post_event("+!", "clean_rooms", [])
		else:
			if not pending_rooms.has(room_key):
				pending_rooms.append(room_key)
			log_message("[SYSTEM] Both robots busy or recharging — %s queued." % nice_room)
			if cleaner_bdi_battery <= 30 and not cleaner_busy:
				cleaner_agent_node.post_event("+!", "ispeziona", [])
			if smart_bdi_battery <= 20 and not smart_busy:
				smart_agent_node.post_event("+!", "clean_rooms", [])


func _on_btn_dirty_cucina_pressed():
	log_message("[USER] Dirt detected in Kitchen")
	dirt_cucina_visual.visible = true
	_dispatch_dirt_task("cucina", true)


func _on_btn_dirty_soggiorno_pressed():
	log_message("[USER] Dirt detected in Living Room")
	dirt_soggiorno_visual.visible = true
	_dispatch_dirt_task("soggiorno", false)


func _set_cleaner_battery(new_level: int):
	var old_val = cleaner_bdi_battery
	cleaner_bdi_battery = clampi(new_level, 0, 100)
	cleaner_battery_val = float(cleaner_bdi_battery)
	cleaner_agent_node.remove_belief("batteria", [old_val])
	cleaner_agent_node.remove_belief("batteria", [100])
	cleaner_agent_node.add_belief("batteria", [cleaner_bdi_battery])
	_update_battery_ui()


func _set_smart_battery(new_level: int):
	var old_val = smart_bdi_battery
	smart_bdi_battery = clampi(new_level, 0, 100)
	smart_battery_val = float(smart_bdi_battery)
	smart_agent_node.remove_belief("battery_level", [old_val])
	smart_agent_node.remove_belief("battery_level", [80])
	smart_agent_node.remove_belief("battery_level", [100])
	smart_agent_node.add_belief("battery_level", [smart_bdi_battery])
	_update_battery_ui()


func _on_btn_drain_cleaner_pressed():
	log_message("[USER] Drained Cleaner Robot battery to 5% -> forcing recharge")
	_set_cleaner_battery(5)
	_show_thought(true, "5% <= 30%: Critical! Recharging!")
	cleaner_agent_node.post_event("+!", "ispeziona", [])


func _on_btn_drain_smart_pressed():
	log_message("[USER] Drained Smart Robot battery to 5% -> forcing recharge")
	_set_smart_battery(5)
	_show_thought(false, "5% <= 20%: Critical! Recharging!")
	smart_agent_node.post_event("+!", "clean_rooms", [])


func _on_btn_both_25_pressed():
	# Demo button: sets BOTH robots to 25% -> Cleaner (min 30%) recharges, Smart (min 20%) keeps working!
	log_message("[USER] Both robots set to 25% -> Cleaner (<=30%) recharges, Smart (>20%) stays active!")
	_set_cleaner_battery(25)
	_set_smart_battery(25)
	_show_thought(true, "25% <= 30%: Must recharge!")
	_show_thought(false, "25% > 20%: Still ready to work!")
	cleaner_agent_node.post_event("+!", "ispeziona", [])


func _on_btn_pause_resume_pressed():
	agents_paused = not agents_paused
	cleaner_agent_node.active = not agents_paused
	smart_agent_node.active = not agents_paused
	pause_btn.text = "Resume Agents" if agents_paused else "Pause Agents"
	log_message("[USER] Agents " + ("PAUSED" if agents_paused else "RESUMED"))


func log_message(text: String):
	print(text)
	if log_text_edit:
		log_text_edit.text += text + "\n"
		log_text_edit.scroll_vertical = log_text_edit.get_line_count()
