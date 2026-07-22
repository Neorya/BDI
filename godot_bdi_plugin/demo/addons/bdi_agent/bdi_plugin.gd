# ==============================================================================
# @file bdi_plugin.gd
# @brief Plugin autonomo per l'Editor di Godot per la gestione dell'integrazione BDI Agent.
# 
# Questo script definisce la classe 'EditorPlugin' principale caricata dall'editor di Godot.
# Le sue responsabilità principali includono:
# 1. Aggiungere il pulsante "Transpile ASL" nella barra degli strumenti (Toolbar) di Godot.
# 2. Registrare il tipo di nodo personalizzato 'BDIAgentNode' per renderlo disponibile nell'Inspector.
# 3. Scansionare la cartella 'res://asl/' del progetto alla ricerca di file di specifiche AgentSpeak (.asl).
# 4. Invocare automaticamente il transpiler Python ('Transpiler.py') per convertire il codice .asl in C++.
# 5. Avviare la compilazione del codice sorgente C++ tramite SCons per aggiornare la libreria GDExtension.
# ==============================================================================

@tool
extends EditorPlugin

## Riferimento al pulsante "Transpile ASL" creato ed inserito nella barra degli strumenti dell'Editor
var btn: Button


## Chiamato da Godot quando il plugin viene abilitato o caricato nell'Editor
func _enter_tree():
	# 1. Istanziazione del pulsante della Toolbar
	btn = Button.new()
	btn.text = "Transpile ASL"
	
	# Connette il segnale 'pressed' del pulsante alla funzione di transpilazione e compilazione
	btn.pressed.connect(_on_transpile_pressed)
	
	# Inserisce il pulsante nel contenitore della Toolbar superiore dell'editor
	add_control_to_container(CONTAINER_TOOLBAR, btn)
	
	# 2. Registra il tipo di nodo personalizzato "BDIAgentNode" nell'Editor di Godot,
	# associandolo allo script wrapper GDScript 'bdi_agent_node.gd'.
	add_custom_type("BDIAgentNode", "Node", preload("bdi_agent_node.gd"), null)


## Chiamato da Godot quando il plugin viene disabilitato o rimosso dall'Editor
func _exit_tree():
	# Rimuove il tipo di nodo custom BDIAgentNode dai tipi disponibili dell'editor
	remove_custom_type("BDIAgentNode")
	
	# Se il pulsante è presente nella Toolbar, lo rimuove e lo libera dalla memoria
	if btn:
		remove_control_from_container(CONTAINER_TOOLBAR, btn)
		btn.queue_free()


## Callback eseguito al click del pulsante "Transpile ASL" nella Toolbar.
## Avvia la pipeline completa: Scansione file .asl -> Transpiler Python -> Compilazione SCons C++.
func _on_transpile_pressed():
	print("--- Inizio transpilazione BDI ---")
	
	# --------------------------------------------------------------------------
	# FASE 1: Individuazione dello script del Transpiler Python
	# --------------------------------------------------------------------------
	# Risolve il percorso 'res://' nel percorso assoluto di sistema per l'esecuzione da parte di Python
	var transpiler_path = ProjectSettings.globalize_path("res://addons/bdi_agent/transpiler/Transpiler.py")
	if not FileAccess.file_exists(transpiler_path):
		printerr("Impossibile trovare Transpiler.py in: ", transpiler_path)
		return

	# --------------------------------------------------------------------------
	# FASE 2: Verifica e creazione della directory dei file AgentSpeak (res://asl/)
	# --------------------------------------------------------------------------
	var dir = DirAccess.open("res://")
	if not dir.dir_exists("asl"):
		dir.make_dir("asl")
		print("Creata cartella res://asl/ per i file AgentSpeak (.asl)")
	
	# Scansione della directory res://asl/ per raccogliere tutti i file .asl presenti
	var asl_files = []
	var asl_dir = DirAccess.open("res://asl")
	if asl_dir:
		asl_dir.list_dir_begin()
		var file_name = asl_dir.get_next()
		while file_name != "":
			if not asl_dir.current_is_dir() and file_name.ends_with(".asl"):
				asl_files.append("res://asl/" + file_name)
			file_name = asl_dir.get_next()
			
	# Se la cartella res://asl/ è vuota, copia automaticamente i file demo inclusi nell'addon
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

	# Conversione dei percorsi res:// in percorsi assoluti di sistema per il transpiler
	var abs_asl_paths = []
	for file in asl_files:
		abs_asl_paths.append(ProjectSettings.globalize_path(file))

	# --------------------------------------------------------------------------
	# FASE 3: Esecuzione del Transpiler Python (AgentSpeak -> C++)
	# --------------------------------------------------------------------------
	var py_output = []
	var py_args = [transpiler_path, "--godot"] + abs_asl_paths
	print("Eseguo: python3 ", py_args)
	
	# Esegue il processo Python synchronously (bloccante fino a completamento)
	var py_err = OS.execute("python3", py_args, py_output, true)
	
	# Stampa i messaggi forniti dal transpiler Python nella console di Godot
	for line in py_output:
		print(line)
		
	if py_err != 0:
		printerr("Errore durante la transpilazione Python (codice ", py_err, ").")
		return
		
	print("Transpilazione completata con successo! Inizio compilazione C++ con SCons...")

	# --------------------------------------------------------------------------
	# FASE 4: Compilazione C++ nativa tramite SCons
	# --------------------------------------------------------------------------
	var scons_dir = ProjectSettings.globalize_path("res://addons/bdi_agent")
	if not FileAccess.file_exists(scons_dir + "/SConstruct"):
		printerr("Impossibile trovare SConstruct in: ", scons_dir)
		return

	# Ricerca dell'eseguibile scons (nel PATH di sistema o nella cartella locale ~/.local/bin/scons)
	var scons_cmd = "scons"
	var home_scons = OS.get_environment("HOME") + "/.local/bin/scons"
	if FileAccess.file_exists(home_scons):
		scons_cmd = home_scons

	# Configurazione degli argomenti di compilazione per SCons (piattaforma Linux, target debug)
	var scons_output = []
	var scons_args = ["-C", scons_dir, "platform=linux", "target=template_debug", "precision=single"]
	print("Eseguo: ", scons_cmd, " ", scons_args)
	
	# Esegue il processo di compilazione SCons
	var scons_err = OS.execute(scons_cmd, scons_args, scons_output, true)
	
	for line in scons_output:
		print(line)
		
	if scons_err != 0:
		printerr("Errore durante la compilazione SCons (codice ", scons_err, ").")
		return
		
	print("--- Transpilazione e compilazione C++ completate con successo! ---")
