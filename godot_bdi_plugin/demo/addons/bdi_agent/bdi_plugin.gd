# ==============================================================================
# @file bdi_plugin.gd
# @brief Plugin autonomo per l'Editor di Godot per l'integrazione BDI Agent.
# ==============================================================================

@tool
extends EditorPlugin

var btn: Button


func _enter_tree():
	btn = Button.new()
	btn.text = "Transpile ASL"
	btn.pressed.connect(_on_transpile_pressed)
	add_control_to_container(CONTAINER_TOOLBAR, btn)
	
	add_custom_type("BDIAgentNode", "Node", preload("bdi_agent_node.gd"), null)


func _exit_tree():
	remove_custom_type("BDIAgentNode")
	if btn:
		remove_control_from_container(CONTAINER_TOOLBAR, btn)
		btn.queue_free()


func _on_transpile_pressed():
	print("--- Inizio transpilazione BDI ---")
	
	# 1. Percorso del Transpiler.py interno all'addon autonomo
	var transpiler_path = ProjectSettings.globalize_path("res://addons/bdi_agent/transpiler/Transpiler.py")
	if not FileAccess.file_exists(transpiler_path):
		printerr("Impossibile trovare Transpiler.py in: ", transpiler_path)
		return

	# 2. Verifica/crea la cartella res://asl/ nel progetto dell'utente
	var dir = DirAccess.open("res://")
	if not dir.dir_exists("asl"):
		dir.make_dir("asl")
		print("Creata cartella res://asl/ per i file AgentSpeak (.asl)")
	
	# Trova tutti i file .asl in res://asl/
	var asl_files = []
	var asl_dir = DirAccess.open("res://asl")
	if asl_dir:
		asl_dir.list_dir_begin()
		var file_name = asl_dir.get_next()
		while file_name != "":
			if not asl_dir.current_is_dir() and file_name.ends_with(".asl"):
				asl_files.append("res://asl/" + file_name)
			file_name = asl_dir.get_next()
			
	# Se la cartella asl/ è vuota, copia i file demo dall'addon
	if asl_files.size() == 0:
		print("Nessun file .asl trovato in res://asl/. Copio i file demo...")
		var demo_src_dir = ProjectSettings.globalize_path("res://addons/bdi_agent/transpiler")
		for demo_file in ["cleaner_robot.asl", "smart_robot.asl"]:
			var src_path = demo_src_dir + "/" + demo_file
			var dest_path = ProjectSettings.globalize_path("res://asl/" + demo_file)
			if FileAccess.file_exists(src_path):
				var err = DirAccess.copy_absolute(src_path, dest_path)
				if err == OK:
					asl_files.append("res://asl/" + demo_file)
					print("Copiato file demo: " + demo_file)

	if asl_files.size() == 0:
		printerr("Nessun file .asl trovato in res://asl/ per la compilazione.")
		return

	# Convertiamo i percorsi res:// in percorsi assoluti di sistema
	var abs_asl_paths = []
	for file in asl_files:
		abs_asl_paths.append(ProjectSettings.globalize_path(file))

	# 3. Esegui il transpiler Python
	var py_output = []
	var py_args = [transpiler_path, "--godot"] + abs_asl_paths
	print("Eseguo: python3 ", py_args)
	var py_err = OS.execute("python3", py_args, py_output, true)
	
	for line in py_output:
		print(line)
		
	if py_err != 0:
		printerr("Errore durante la transpilazione Python (codice ", py_err, ").")
		return
		
	print("Transpilazione completata con successo! Inizio compilazione C++ con SCons...")

	# 4. Cartella dell'addon autonomo contenente SConstruct
	var scons_dir = ProjectSettings.globalize_path("res://addons/bdi_agent")
	if not FileAccess.file_exists(scons_dir + "/SConstruct"):
		printerr("Impossibile trovare SConstruct in: ", scons_dir)
		return

	# Trova l'eseguibile scons
	var scons_cmd = "scons"
	var home_scons = OS.get_environment("HOME") + "/.local/bin/scons"
	if FileAccess.file_exists(home_scons):
		scons_cmd = home_scons

	# Esegui la compilazione SCons
	var scons_output = []
	var scons_args = ["-C", scons_dir, "platform=linux", "target=template_debug", "precision=single"]
	print("Eseguo: ", scons_cmd, " ", scons_args)
	var scons_err = OS.execute(scons_cmd, scons_args, scons_output, true)
	
	for line in scons_output:
		print(line)
		
	if scons_err != 0:
		printerr("Errore durante la compilazione SCons (codice ", scons_err, ").")
		return
		
	print("--- Transpilazione e compilazione C++ completate con successo! ---")
