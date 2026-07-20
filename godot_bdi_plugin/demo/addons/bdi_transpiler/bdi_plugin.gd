# ==============================================================================
# @file bdi_plugin.gd
# @brief Plugin per l'Editor di Godot (EditorPlugin) per l'integrazione BDI.
#
# Questo script estende EditorPlugin per integrarsi direttamente nell'interfaccia
# utente dell'Editor di Godot. Fornisce un pulsante sulla barra degli strumenti ("Transpile ASL")
# che automatizza il flusso di lavoro:
# 1. Ricerca dei file di specifica degli agenti in formato AgentSpeak (.asl).
# 2. Invocazione del transpiler Python (Transpiler.py) per generare il codice C++.
# 3. Invocazione del sistema di build SCons per compilarlo nella libreria C++ nativa (GDExtension).
# 4. Registrazione del nodo BDIAgentNode nell'interfaccia dell'editor.
# ==============================================================================

@tool
extends EditorPlugin

## Riferimento al pulsante creato nella barra degli strumenti di Godot
var btn: Button


## Chiamato quando il plugin viene attivato o caricato nell'Editor di Godot
func _enter_tree():
	# Creazione del pulsante sulla barra degli strumenti in alto
	btn = Button.new()
	btn.text = "Transpile ASL"
	btn.pressed.connect(_on_transpile_pressed)
	add_control_to_container(CONTAINER_TOOLBAR, btn)
	
	# Registra il nodo BDIAgentNode nella lista "Aggiungi Nodo" dell'Editor di Godot
	add_custom_type("BDIAgentNode", "Node", preload("bdi_agent_node.gd"), null)


## Chiamato quando il plugin viene disattivato o rimosso dall'Editor di Godot
func _exit_tree():
	# Rimuove il tipo di nodo personalizzato dall'interfaccia
	remove_custom_type("BDIAgentNode")
	
	# Rimuove e libera la memoria del pulsante dalla toolbar
	if btn:
		remove_control_from_container(CONTAINER_TOOLBAR, btn)
		btn.queue_free()


## Callback eseguita alla pressione del pulsante "Transpile ASL"
func _on_transpile_pressed():
	print("--- Inizio transpilazione BDI ---")
	
	# --------------------------------------------------------------------------
	# PASSO 1: Risoluzione dinamica del percorso di Transpiler.py
	# --------------------------------------------------------------------------
	var candidate_transpiler_paths = [
		ProjectSettings.globalize_path("res://../../TRANSPILER/Transpiler.py"),
		ProjectSettings.globalize_path("res://../TRANSPILER/Transpiler.py"),
		ProjectSettings.globalize_path("res://TRANSPILER/Transpiler.py")
	]
	
	var transpiler_path = ""
	for path in candidate_transpiler_paths:
		if FileAccess.file_exists(path):
			transpiler_path = path
			break
			
	if transpiler_path == "":
		printerr("Impossibile trovare 'Transpiler.py'. Controlla i percorsi.")
		return

	# --------------------------------------------------------------------------
	# PASSO 2: Verifica e scansione dei file AgentSpeak (.asl) in res://asl/
	# --------------------------------------------------------------------------
	var dir = DirAccess.open("res://")
	if not dir.dir_exists("asl"):
		dir.make_dir("asl")
		print("Creata cartella res://asl/ per i file AgentSpeak (.asl)")
	
	# Trova tutti i file con estensione .asl presenti nella cartella res://asl/
	var asl_files = []
	var asl_dir = DirAccess.open("res://asl")
	if asl_dir:
		asl_dir.list_dir_begin()
		var file_name = asl_dir.get_next()
		while file_name != "":
			if not asl_dir.current_is_dir() and file_name.ends_with(".asl"):
				asl_files.append("res://asl/" + file_name)
			file_name = asl_dir.get_next()
			
	# Se la cartella asl è vuota, copia i file di esempio (demo) se disponibili
	if asl_files.size() == 0:
		print("Nessun file .asl trovato in res://asl/. Copio i file demo...")
		var parent_asl_dir = transpiler_path.get_base_dir()
		for demo_file in ["cleaner_robot.asl", "smart_robot.asl"]:
			var src_path = parent_asl_dir + "/" + demo_file
			var dest_path = ProjectSettings.globalize_path("res://asl/" + demo_file)
			if FileAccess.file_exists(src_path):
				var err = DirAccess.copy_absolute(src_path, dest_path)
				if err == OK:
					asl_files.append("res://asl/" + demo_file)
					print("Copiato file demo: " + demo_file)
				else:
					printerr("Errore copia demo file: ", err)

	if asl_files.size() == 0:
		printerr("Nessun file .asl trovato in res://asl/ per la compilazione.")
		return

	# Convertiamo i percorsi res:// in percorsi assoluti di sistema operativo
	var abs_asl_paths = []
	for file in asl_files:
		abs_asl_paths.append(ProjectSettings.globalize_path(file))

	# --------------------------------------------------------------------------
	# PASSO 3: Esecuzione del Transpiler Python per generare i sorgenti C++
	# --------------------------------------------------------------------------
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

	# --------------------------------------------------------------------------
	# PASSO 4: Identificazione della directory contenente SConstruct e SCons
	# --------------------------------------------------------------------------
	var candidate_scons_dirs = [
		ProjectSettings.globalize_path("res://../"),
		ProjectSettings.globalize_path("res://../../godot_bdi_plugin"),
		ProjectSettings.globalize_path("res://")
	]
	var scons_dir = ""
	for dir_path in candidate_scons_dirs:
		if FileAccess.file_exists(dir_path + "/SConstruct"):
			scons_dir = dir_path
			break
			
	if scons_dir == "":
		printerr("Impossibile trovare 'SConstruct' per la compilazione C++.")
		return

	# Ricerca dell'eseguibile scons nel sistema (PATH di sistema o ~/.local/bin/scons)
	var scons_cmd = "scons"
	var home_scons = OS.get_environment("HOME") + "/.local/bin/scons"
	if FileAccess.file_exists(home_scons):
		scons_cmd = home_scons

	# --------------------------------------------------------------------------
	# PASSO 5: Esecuzione di SCons per compilare la libreria GDExtension nativa C++
	# --------------------------------------------------------------------------
	var scons_output = []
	var scons_args = ["-C", scons_dir]
	print("Eseguo: ", scons_cmd, " ", scons_args)
	var scons_err = OS.execute(scons_cmd, scons_args, scons_output, true)
	
	for line in scons_output:
		print(line)
		
	if scons_err != 0:
		printerr("Errore durante la compilazione SCons (codice ", scons_err, ").")
		return
		
	print("--- Transpilazione e compilazione C++ completate con successo! ---")
