# Discorso per la Riunione di Stato Avanzamento Tesi (con i Relatori)

**Progetto:** Architettura BDI Multi-Agente in C++20 per Godot Engine via GDExtension  

---

## Nota d'Uso per l'Incontro con i Relatori
Questo documento contiene il tracciato del discorso **per presentare lo stato di avanzamento del lavoro di tesi ai propri professori/relatori**.
- **Tono:** Tecnico, chiaro, collaborativo e diretto ("Professore / Prof, oggi vi mostro come abbiamo strutturato e realizzato...").
- **Obiettivo:** Illustrare l'architettura implementata, le scelte di design C++, le soluzioni ai problemi riscontrati (es. risoluzione SLD su stack, unificazione Union-Find, sincronizzazione asincrona con Godot) e mostrare che il sistema è funzionante con la demo 2D.

---

### Slide 1: Introduzione all'Incontro di Avanzamento
> **Punti Chiave:** Saluto ai relatori, sintesi dell'obiettivo del progetto e stato attuale dell'implementazione.

**Discorso Parlato:**
"Salve Professore / Prof. Oggi vorrei aggiornarvi sullo stato di avanzamento del mio lavoro di tesi. 

Come d'accordo, l'obiettivo principale del progetto è dotare il motore grafico Godot Engine 4 di un framework logico BDI (*Beliefs-Desires-Intentions*) ad alte prestazioni per agenti autonomi intelligenti. Oggi vi mostrerò l'architettura C++20 che ho sviluppato, il transpiler da AgentSpeak a C++ nativo e l'integrazione completa nel game loop di Godot tramite GDExtension, oltre alla demo 2D perfettamente funzionante."

---

### Slide 2: Perché il Paradigma BDI in C++ (Motivazione Tecnica)
> **Punti Chiave:** Differenza rispetto a FSM/Behavior Trees, limiti degli interpreti Java (es. Jason), necessità di C++20 per simulazioni real-time.

**Discorso Parlato:**
"Per ricapitolare brevemente la motivazione del progetto: nei videogiochi tradizionali si usano spesso alberi di comportamento o FSM, che però diventano rigidi e difficili da gestire quando la logica dell'agente cresce. Il modello BDI ci permette di separare nettamente le **Credenze** (la memoria), i **Desideri** (i goal) e le **Intenzioni** (i piani attivi).

I framework BDI tradizionali come *Jason* utilizzano Java ed un interprete a runtime. Tuttavia, per garantire 60 o 120 FPS in Godot, non potevamo permetterci l'overhead della Garbage Collection o dell'interpretazione runtime. Per questo motivo abbiamo progettato l'intero motore in C++20 nativo compilato."

---

### Slide 3: Panoramica dell'Architettura Sviluppata
> **Punti Chiave:** I 3 moduli del progetto: Transpiler Python/Lark, Libreria C++ Core (`CPP_LIB`), Plugin GDExtension (`godot_bdi_plugin`).

**Discorso Parlato:**
"Ecco come è strutturata l'architettura che ho realizzato:
1. **Il Transpiler AgentSpeak**: un generatore di codice sviluppato in Python con il parser LALR Lark. Prende i sorgenti `.asl` e produce classi C++ native basate su modelli Jinja2.
2. **La Libreria C++ Core (`CPP_LIB`)**: contiene l'intero motore di ragionamento logico, compreso il ciclo BDI, la BeliefBase indicizzata, il motore di risoluzione SLD Prolog-style e l'unificazione delle variabili.
3. **Il Plugin GDExtension**: il modulo che registra le classi C++ nel `ClassDB` di Godot, permettendo di istanziare gli agenti nell'editor come nodi nativi e scambiare segnali ed azioni asincrone con GDScript."

---

### Slide 4 & 5: Modellazione dei Dati (`Term Class`) & Gestione Memoria
> **Punti Chiave:** `std::variant`, Tagged Union, semantica *move* C++20, assenza di RTTI, gestione delle liste Prolog.

**Discorso Parlato:**
"Per quanto riguarda l'implementazione in C++, la classe base è la `Term Class`. Gestisce tutti i tipi di dati AgentSpeak: scalari numerici, stringhe, variabili logiche, liste ed espressioni composte.

Dal punto di vista delle prestazioni, ho evitato allocazioni dinamiche polimorfiche pesanti usando `std::variant` C++17 per creare una *Tagged Union* con allocazione contigua per i tipi scalari. Per le strutture ricorsive pesanti — come le liste Prolog `[Head|Tail]` — utilizziamo `std::shared_ptr`. In questo modo garantiamo la semantica *move* a zero-copy quando i termini vengono passati tra i piani."

---

### Slide 6, 6A, 6B & 6C: `Literal`, `Clause` e Codice Header
> **Punti Chiave:** Predicati logici, fatti, annotazioni AgentSpeak, regole `Head :- Body`, evidenziazione dei sorgenti C++.

**Discorso Parlato:**
"Sopra i termini ho costruito la `Literal Class` e la `Clause Class`:
- **Literal**: modella le credenze e gli eventi (es. `sporco(cucina)`). Gestisce il nome del funtore, i parametri e le annotazioni AgentSpeak come `[source(percept)]`.
- **Clause**: rappresenta le regole deduttive Prolog (`head :- body`) utilizzate dal motore di risoluzione logica.

Nelle slide ho inserito anche estratti del codice C++ reale presente nel plugin per mostrarvi la struttura concreta dei file header."

---

### Slide 7, 8, 9 & 12A: `Plan Class` & Generazione Automatica dal Transpiler
> **Punti Chiave:** Interfaccia astratta `Plan`, primitive virtuali (`match`, `check_context`, `execute_step`, `clone`), macchina a stati finiti (FSM `switch-case` su `step_index`).

**Discorso Parlato:**
"Passando ai Piani BDI, ogni piano eredita dall'interfaccia astratta C++ `Plan`. Implementa quattro metodi fondamentali: `match` per verificare il trigger dell'evento, `check_context` per valutare le pre-condizioni sulla BeliefBase, `execute_step` per avanzare nell'esecuzione e `clone` per creare istanze isolate.

La scelta chiave qui è stata l'uso del transpiler: ogni piano `.asl` viene compilato staticamente in una classe C++ che avanza come una macchina a stati finiti tramite uno `switch-case` sulla variabile `step_index`. Non c'è alcun interprete: il piano è codice macchina C++ nativo."

---

### Slide 10, 11, 12: `AgentContext Class` - Proxy & Pausa Asincrona
> **Punti Chiave:** Disaccoppiamento dai piani, primitive per credenze ed eventi, metodo `suspend_for(ms)`.

**Discorso Parlato:**
"Per disaccoppiare i piani dall'agente, ho introdotto l'interfaccia proxy `AgentContext`. Attraverso di essa, un piano può interagire con il mondo: aggiungere credenze, rimuoverle, inviare eventi o richiedere azioni fisiche sull'ambiente.

Inoltre, ho implementato il metodo `suspend_for(ms)`: permette a un piano di sospendersi per un tempo determinato in millisecondi. Il ciclo BDI salta semplicemente quell'intenzione fino alla scadenza del timer senza bloccare il thread dell'agente o i frame del gioco."

---

### Slide 13, 14, 15 & 15A: `Intention Class` - Piani Attivi e Ambito Isolato
> **Punti Chiave:** Istanziazione con `std::unique_ptr<Plan>`, ambiente variabili locale `Substitution`, ereditarietà da `AgentContext`.

**Discorso Parlato:**
"Quando un piano viene selezionato ed attivato, viene racchiuso in una `Intention`. 

Ogni intenzione possiede un proprio ambiente di variabili locale isolato (`Substitution subst`) basato su Union-Find, evitando interferenze tra piani concorrenti. Poiché la classe `Intention` eredita da `AgentContext`, inoltra trasparentemente tutte le operazioni all'agente proprietario (`owner`)."

---

### Slide 16, 17, 18 & 18A: `Agent Class` - Ciclo di Ragionamento e Concorrenza
> **Punti Chiave:** Le 3 fasi del Reasoning Cycle, coda thread-safe `event_queue`, schedulazione Round-Robin delle intenzioni, registro `directory` con `std::shared_mutex`.

**Discorso Parlato:**
"La classe `Agent` coordina l'intero ciclo di ragionamento (*Reasoning Cycle*), che ad ogni frame esegue tre passi:
1. Preleva gli eventi dalla coda thread-safe `event_queue`.
2. Trova i piani applicabili nella `plan_library` ed crea le nuove `Intention`.
3. Esegue un passo dell'intenzione corrente con una schedulazione equa Round-Robin.

Per supportare simulazioni multi-agente concorrenti, gli agenti si registrano in una `directory` statica protetta da `std::shared_mutex`. Questo consente sia comunicazioni punto-a-punto che notifiche `broadcast` globali."

---

### Slide 19, 20 & 20A: `BeliefBase Class` - Memory Layout Indicizzato
> **Punti Chiave:** Indicizzazione con `std::multimap<string, Literal>`, query in $O(\log N)$, integrazione col `ResolutionEngine`.

**Discorso Parlato:**
"Per la memorizzazione delle credenze, ho scelto di utilizzare un `std::multimap<std::string, Literal>` indicizzato sul nome del funtore. 

In questo modo, quando un piano o GDScript interroga la `BeliefBase`, la ricerca del fatto avviene in tempo logaritmico $O(\log N)$ senza dover scandire tutta la memoria. Se il fatto non è esplicito, la `BeliefBase` interpella il motore logico per ricavare i fatti deducibili dalle regole."

---

### Slide 21, 22, 22A, 22B & 22C: `ResolutionEngine Class` - Risoluzione SLD
> **Punti Chiave:** Motore inferenziale Prolog-style, eliminazione della ricorsione tramite stack iterativo su heap (`choice_stack` di `ChoicePoint`), Standardize Apart, NAF (`not`).

**Discorso Parlato:**
"Un elemento di particolare rilievo su cui vorrei la vostra opinione è l'implementazione del `ResolutionEngine`, il motore di inferenza deduttiva per regole Prolog (`Head :- Body`).

Nei sistemi tradizionali la risoluzione SLD è ricorsiva e rischia lo Stack Overflow. Ho risolto il problema eliminando la ricorsione C++ e sostituendola con uno **stack iterativo di `ChoicePoint` allocato su heap**. Il motore gestisce la ridenominazione univoca delle variabili (*Standardize Apart*) e la Negazione per Fallimento (NAF). Nelle slide trovate anche il diagramma dell'albero di ricerca e della pila dei sotto-obiettivi."

---

### Slide 23, 24, 25, 26A, 27, 27A, 27B: `Substitution Class` - Algoritmo Union-Find
> **Punti Chiave:** Gestione vincoli variabili, Path Compression in $O(\alpha(N))$, `unite`, `bind` in $O(1)$, animazione evoluzione dei nodi.

**Discorso Parlato:**
"Per l'unificazione logica delle variabili libere abbiamo adottato l'algoritmo **Union-Find** con *Path Compression*.

Le variabili sono rappresentate come nodi di una foresta. Con `find_set()` risaliamo alla radice in tempo ammortizzato quasi-costante $O(\alpha(N))$. Quando due variabili unificano (`unite`), colleghiamo le loro radici; quando una variabile viene vincolata ad un valore (`bind`), il valore viene salvato nella radice dell'insieme e condiviso da tutte le variabili collegate in $O(1)$ senza duplicare memoria."

---

### Slide 28 & 29: Sintassi AgentSpeak Supportata
> **Punti Chiave:** Sintassi formale dei piani (`+!trigger : context <- body`), unificazione avanzata di liste Prolog `[Head|Tail]`.

**Discorso Parlato:**
"Le Slide 28 e 29 riassumono la sintassi formale AgentSpeak gestita dal transpiler, comprensiva di manipolazione di liste Prolog `[Head|Tail]`, regole deduttive ed operatori logici."

---

### Slide 30, 31, 31A: Integrazione Godot via GDExtension (GDScript &rarr; C++)
> **Punti Chiave:** ClassDB, ponte GDExtension, marshalling `Variant` &harr; `bdi::Term`, sequenza in 4 passi.

**Discorso Parlato:**
"Per quanto riguarda l'integrazione con Godot Engine 4:
Registriamo le classi C++ in `ClassDB` tramite GDExtension. Quando GDScript invoca una funzione di percezione (es. `add_belief("sporco", ["cucina"])`):
1. Il wrapper GDScript riceve la chiamata.
2. La trasmette al nodo C++ nativo.
3. Viene eseguito il marshalling dei tipi (`godot::Variant` &harr; `bdi::Term`).
4. Il fatto viene inserito nella `BeliefBase` C++ ed elaborato al tick successivo."

---

### Slide 32, 33, 33A: Flusso C++ &rarr; GDScript via Segnali e Sospensione
> **Punti Chiave:** Segnale `environment_action`, gestione asincrona `await` in GDScript, sblocco asincrono tramite `BDIActionHandle`.

**Discorso Parlato:**
"Nel verso opposto, quando un piano C++ richiede un'azione fisica nel gioco (es. lo spostamento 2D o un'animazione):
1. Il piano C++ chiama `act_on_environment` e si sospende (`suspended = true`).
2. Il C++ emette il segnale nativo `environment_action` passando un `BDIActionHandle`.
3. GDScript riceve il segnale ed avvia l'animazione con `await`. Il C++ prosegue intanto le altre intenzioni attive senza bloccare il framerate.
4. Ad animazione completata, GDScript chiama `handle.complete()`, risvegliando il piano C++."

---

### Slide 34, 35, 35A: Nodi Plugin (`BDIActionHandle` & `BDIAgentNative`)
> **Punti Chiave:** Gestione memoria `RefCounted`, callback `_process(delta)`, parametro `cycles_per_frame`, codice C++ del plugin.

**Discorso Parlato:**
"Nelle slide 34 e 35 ho incluso i dettagli delle due classi wrapper C++ nel plugin:
- `BDIActionHandle`: un oggetto `RefCounted` che gestisce in modo sicuro il conteggio dei riferimenti e lo sblocco dell'azione.
- `BDIAgentNative`: il nodo nativo inserito nel SceneTree di Godot che esegue il ciclo di ragionamento BDI ad ogni frame (`_process(delta)`), con la possibilità di regolare dall'editor il numero di cicli per frame."

---

### Slide 36: Validazione con Simulazione 2D Multi-Agente
> **Punti Chiave:** Demo 2D interattiva creata in Godot con Cleaner Robot e Smart Robot, esecuzione concorrente fluida.

**Discorso Parlato:**
"Abbiamo validato l'intera architettura realizzando una simulazione 2D in Godot con due agenti autonomi coordinati (Cleaner Robot e Smart Robot). Gli agenti percepiscono lo sporco nelle stanze, gestiscono la propria batteria e ricarica, ed eseguono i loro piani C++ in parallelo mantenendo la simulazione a framerate elevato e costante."

---

### Slide 37, 38, 39: Copertura Funzioni Stdlib AgentSpeak / Prolog
> **Punti Chiave:** Azioni interne `.length`, `.concat`, `.reverse`, `.union`, operatori logici, NAF, confronto numerico ed aritmetica.

**Discorso Parlato:**
"Nelle Slide 37, 38 e 39 abbiamo censito la libreria standard `Stdlib` che ho implementato in C++ per coprire le funzioni interne ufficiali di AgentSpeak:
- Azioni interne su liste e predicati (`.length`, `.concat`, `.reverse`, `.union`).
- Operatori logici (`&`, `|`, NAF `not`/`~`), destrutturazione di liste `[Head|Tail]`, controlli di uguaglianza e disuguaglianza (`==`, `\==`, `\=`).
- Operatori aritmetici inline (`+`, `-`, `*`, `/`, `-Val`)."

---

### Slide 40: Conclusioni, Stato Attuale & Prossimi Passi
> **Punti Chiave:** Risultati raggiunti, stato del lavoro pronto, confronto sui prossimi sviluppi (es. test di benchmark, scenari 3D).

**Discorso Parlato:**
"In sintesi, Professore / Prof:
L'architettura C++20, il transpiler AgentSpeak ed il plugin GDExtension per Godot 4 sono stati completamente realizzati e testati con successo nella demo multi-agente.

I punti di forza che abbiamo ottenuto sono:
- Prestazioni native C++ senza interpreti o Garbage Collection.
- Risoluzione SLD robusta su stack iterativo.
- Integrazione asincrona e non bloccante col game loop di Godot.

Vorrei adesso un vostro riscontro sugli aspetti che preferite approfondire nella redazione finale del testo della tesi e se ritenete opportuno effettuare ulteriori test di benchmark prestazionale a confronto con altri framework."
