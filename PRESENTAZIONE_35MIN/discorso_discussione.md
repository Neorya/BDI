# Traccia del Discorso — Discussione di Tesi (30–35 minuti)

**Titolo:** *VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler*  
**Candidato:** Francesco Matano  
**Slide abbinate:** `presentation_vesnapro_cpp_en.pdf` (27 slide principali + 2 di backup)

> **Consiglio sul ritmo:** Il totale stimato è di **32–34 minuti** (inclusi ~3 minuti opzionali di demo/video su Godot 4). Se la commissione chiede di stringere a 25 minuti, puoi accorciare le Slide 11–12 (diagrammi UML) e 21–24 (dettaglio singolo dei workbench) concentrandoti su Slide 20 (`WB1.5`) e Slide 25 (`Global Speedup`).

---

## Slide 1 — Title Slide (`~0:30`)
*«Buongiorno alla commissione. Oggi presento il mio lavoro di tesi magistrale intitolato **VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler**, svolto sotto la supervisione dei professori Davide Ancona, Viviana Mascardi e Fabio Casale, con il professor Giovanni Lagorio come correlatore.»*

## Slide 2 — Agenda (`~0:45`)
*«La presentazione è divisa in sei blocchi: partiremo dal contesto della Game AI e dal perché i sistemi BDI tradizionali faticano nei videogiochi real-time; passeremo poi alla pipeline del transpiler Ahead-Of-Time e al runtime nativo C++17 `CPP_LIB`; vedremo l'integrazione in Godot 4 tramite GDExtension e il caso di studio 2D; infine analizzeremo i 3.400 run di benchmark contro Jason 3.3.0, le conclusioni e gli sviluppi futuri.»*

---

## Sezione 1 — Context & Motivation (`~5 min`)

### Slide 3 — Classical Game AI Paradigms (`~1:15`)
*«Nell'industria videoludica la Game AI si basa tradizionalmente su quattro paradigmi reattivi o di pianificazione proposizionale: le **Macchine a Stati Finiti (FSM)**, rapidissime in $\mathcal{O}(1)$ ma soggette a esplosione quadratica delle transizioni; i **Behavior Trees**, molto modulari ma privi di memoria simbolica strutturata; e pianificatori come **GOAP** e **HTN**.»*

*«Tutti questi approcci nascono per rispettare un vincolo durissimo: a **60 FPS** un intero frame dura **16,66 millisecondi** (e **8,33 ms** a 120 FPS). Tolti rendering e fisica, all'intero sottosistema AI restano appena **1,0–2,5 millisecondi per frame**, senza tollerare alcuno stallo. Tuttavia, quando vogliamo NPC con narrazione emergente e credenze persistenti, questi modelli diventano limitanti: è qui che entra in gioco il paradigma cognitivo **BDI (Belief–Desire–Intention)** e il linguaggio **AgentSpeak(L)**.»*

### Slide 4 — The UniGe Research Ecosystem (`~1:15`)
*«Questo lavoro si inserisce direttamente nella filiera di ricerca del DIBRIS. Nei lavori precedenti (**VEsNA** e **VEsNA-Pro**), gli agenti BDI venivano eseguiti in **Jason** su JVM e collegati al motore di gioco tramite bridge di rete WebSocket/JSON. Più recentemente, **Regia** ha introdotto un DSL narrativo ad alto livello per game designer che transpila automaticamente in **AgentSpeak(L)**.»*

*«Il contributo di questa tesi, **VEsNA-ProC++**, è sostituire completamente il layer JVM + rete: compiliamo AgentSpeak(L) **Ahead-Of-Time** in C++17 nativo, eseguendolo direttamente dentro **Godot 4** tramite GDExtension.»*

### Slide 5 — The JVM & IPC Bridge Bottleneck (`~1:15`)
*«Perché Jason non regge il frame budget dei videogiochi? Per quattro colli di bottiglia strutturali evidenziati in questo schema:
1. **Pause di Garbage Collection Stop-The-World**, causate dall'allocazione continua di oggetti temporanei sull'heap Java;
2. **Contenzione dei thread OS**, dato che il modello multi-thread di Jason confligge con il game loop sincrono di Godot;
3. **Interpretazione dell'AST a runtime** ad ogni ciclo di ragionamento;
4. **Serializzazione IPC testuale** (JSON/WebSocket) tra JVM e motore C++, che introduce latenza di rete e copia dati ad ogni percezione o azione.»*

### Slide 6 — Research Questions (`~1:00`)
*«Da qui nascono le tre Research Questions della tesi:
1. **Semantic Fidelity & AOT Compilation:** è possibile compilare AOT la semantica operativa di AgentSpeak(L) in macchine a stati C++17 senza alcun interprete o VM a runtime?
2. **Real-Time Determinism & Frame Budget:** un runtime nativo C++17 può eliminare le pause GC e rispettare il budget di 1–2,5 ms per frame?
3. **Data-Oriented Scalability:** che guadagni di throughput e memoria otteniamo combinando layout contigui e unificazione Union-Find rispetto a Jason 3.3.0 fino a 5.000 agenti?»*

---

## Sezione 2 — AOT Transpiler Pipeline (`~5 min`)

### Slide 7 — Ahead-Of-Time Transpilation Flow (`~1:00`)
*«Passiamo all'architettura del transpiler. Tutto il lavoro pesante di parsing, analisi e generazione avviene **a build-time**: il file `.asl` viene trasformato in sorgenti C++17 standard, compilati poi insieme alla libreria nativa `CPP_LIB` in un unico binario ottimizzato (o libreria dinamica GDExtension per Godot 4).»*

### Slide 8 — Transpiler Pipeline (Python → C++17) (`~1:30`)
*«Nel dettaglio, il transpiler in Python si articola in quattro stadi deterministici:
1. Parsing con **Lark LALR(1)** in tempo lineare $\mathcal{O}(n)$ senza backtracking;
2. Abbassamento del parse tree in un AST tipizzato di dizionari Python;
3. Normalizzazione semantica: espansione ricorsiva degli `include`, rinomina delle wildcard `_` in variabili anonime univoche, iniezione di `[source(self)]` e appiattimento delle regole di Horn;
4. Sintesi tramite template **Jinja2**, che emettono codice C++17 pulito per target standalone oppure per Godot.»*

### Slide 9 — Coroutine-Like Plan Compilation (1/2) (`~1:30`)
*«Ecco il cuore della compilazione: a sinistra vedete un classico piano AgentSpeak(L) con trigger, contesto e corpo sequenziale (`move_to`, `clean_room`, aggiornamento belief, sub-goal). A destra vedete la sottoclasse C++17 `bdi::Plan` generata automaticamente: il corpo del piano viene abbassato in una macchina a stati `switch(step)` dentro il metodo `execute_step()`. Ogni istruzione corrisponde a un `case`, e per le azioni esterne durative come `move_to(R)` il codice controlla lo stato dell'azione asincrona senza mai bloccare il thread.»*

### Slide 10 — Coroutine-Like Plan Compilation (2/2) (`~1:00`)
*«Questo pattern ci garantisce tre proprietà fondamentali per i videogiochi:
1. **1 Step per Tick:** ogni chiamata fa avanzare il piano di una sola istruzione, mantenendo un costo per frame limitato e prevedibile;
2. **Non-Blocking `SUSPENDED`:** se un'azione fisica dura decine di frame, il piano ritorna `SUSPENDED` e cede subito il controllo al game loop;
3. **Zero Runtime Interpreter:** non esiste alcuna VM o visita di AST a runtime, è codice C++17 compilato nativamente.»*

---

## Sezione 3 — Native C++17 Runtime (`~7 min`)

### Slide 11 — Native C++17 Runtime — Execution Layer (`~1:15`)
*«Il codice generato si appoggia a `CPP_LIB`, il nostro runtime BDI scritto in C++17 puro, privo di dipendenze esterne. In questa prima vista vediamo lo strato di esecuzione: `Agent` coordina la coda degli `Event`, la libreria dei `Plan` compilati, lo stack delle `Intention` e l'`AgentContext` che fa da interfaccia verso l'ambiente.»*

### Slide 12 — Native C++17 Runtime — Logic & Inference Layer (`~1:15`)
*«In questa seconda vista abbiamo lo strato logico e inferenziale: i termini (`Term`, `Literal`), la `BeliefBase` indicizzata per funtore e arità — che riduce la ricerca dei candidati da $\mathcal{O}(B)$ a $\mathcal{O}(\log K + M)$ — il motore `ResolutionEngine` che esegue risoluzione SLD **iterativa** tramite uno stack esplicito di `ChoicePoint` (evitando qualsiasi rischio di stack overflow C++), con supporto a *Standardize Apart*, regole ricorsive e *Negation as Failure*.»*

### Slide 13 — Data-Oriented Memory Layout (`~1:30`)
*«Dal punto di vista della memoria abbiamo adottato un approccio Data-Oriented. Invece delle classiche gerarchie OOP con puntatori virtuali e allocazioni heap per ogni nodo, `bdi::Term` utilizza `std::variant` per memorizzare **inline per valore** numeri, stringhe (sfruttando la Small String Optimization) e variabili. Solo i letterali composti annidati usano `std::shared_ptr<const Literal>` immutabili: copiare un termine costa un semplice incremento di contatore e la deallocazione è completamente deterministica via **RAII**, senza Garbage Collector.»*

### Slide 14 — 24-Byte `bdi::UnionFind` Unification (`~1:30`)
*«Una delle ottimizzazioni più importanti riguarda l'unificazione. Nel primo prototipo mappavamo le variabili con `std::unordered_map`, che occupava oltre 80 byte e richiedeva allocazioni heap ad ogni snapshot di backtracking nei `ChoicePoint`.»*

*«Nella versione finale, `bdi::UnionFind` usa un semplice `std::vector<Node>` contiguo di soli **24 byte**. Poiché un piano ha tipicamente da 1 a 8 variabili, l'intera struttura entra in **una singola cache line L1 da 64 byte**: una scansione lineare in L1 batte l'hashing, e la *path compression* iterativa garantisce complessità quasi-lineare $\mathcal{O}(n\alpha(n))$.»*

### Slide 15 — Deterministic `Agent::reasoningCycle()` (`~1:30`)
*«Il ciclo di ragionamento `Agent::reasoningCycle()` esegue tre fasi deterministiche in sequenza ad ogni tick:
1. **Belief & Mail Ingestion:** acquisisce percezioni e messaggi FIPA-KQML timbrando automaticamente l'annotazione `[source(Sender)]`;
2. **Event & Plan Selection:** estrae un evento, filtra i piani applicabili con `match()` e verifica il contesto tramite `ResolutionEngine`;
3. **Intention Stepping:** fa avanzare l'intenzione attiva di un singolo step tramite `execute_step()`.»*

---

## Sezione 4 — Godot 4 Integration & Case Study (`~6 min`)

### Slide 16 — Godot 4 Bridge via GDExtension — Scene Layer (`~1:00`)
*«Per integrare il runtime in Godot 4 senza IPC abbiamo esposto il nodo `BDIAgentNative` tramite **GDExtension**. Il nodo vive direttamente nello SceneTree di Godot e invoca `reasoningCycle()` in modo sincrono dentro `_process(delta)`, condividendo lo stesso spazio di memoria del motore.»*

### Slide 17 — Godot 4 Bridge via GDExtension — Async Action Layer (`~1:30`)
*«Come gestiamo le azioni fisiche che durano più frame, come spostare un robot da una stanza all'altra? Quando il piano invoca `move_to`, `BDIAgentNative` crea un **`BDIActionHandle`** legato all'intenzione corrente ed emette il segnale Godot `environment_action`. L'intenzione si sospende istantaneamente (`SUSPENDED`). Nei frame successivi GDScript anima il personaggio a 60 FPS; al termine del movimento chiama `handle.complete()` (o `handle.fail()`), e al frame successivo il piano riprende esattamente dallo step seguente.»*

### Slide 18 — Zero-Terminal Godot 4 Editor Plugin (`~1:00`)
*«Per rendere il flusso usabile dai game designer abbiamo sviluppato un plugin nativo per l'editor di Godot 4: un bottone **`Transpile ASL`** direttamente nella toolbar permette di ricompilare gli script `.asl` senza aprire il terminale.»*

### Slide 19 — 2D Multi-Agent Case Study (`~2:30` — spazio per eventuale breve demo/video)
*«Abbiamo validato l'integrazione su un caso di studio 2D multi-agente in Godot 4: due robot autonomi (`cleaner_robot.asl` e `smart_robot.asl`) che pattugliano l'ambiente, rilevano stanze sporche tramite percezioni, pianificano la pulizia e gestiscono autonomamente la ricarica della batteria, il tutto a 60 FPS stabili.»*

---

## Sezione 5 — Empirical Evaluation (WB1–WB5) (`~7 min`)

### Slide 20 — WB1.5: Real-Time Frame Budget Scaling (`~1:45`)
*«Passiamo alla valutazione sperimentale: abbiamo eseguito **5 workbench** (17 sub-test) su 10 livelli di popolazione da $N=1$ fino a **$N=5.000$ agenti**, con 10 run indipendenti ciascuno (più 5 di warm-up), confrontando **VEsNA-ProC++17** con **Jason 3.3.0** su OpenJDK 25 — per un totale di **3.400 misurazioni**.»*

*«In `WB1.5` (il tick misto realistico), con **1.000 agenti** VEsNA-ProC++ impiega **1,035 ms**, restando pienamente dentro la fetta AI da 1,50 ms, contro **1,748 ms** di Jason (`p95 = 3,443 ms`). A **5.000 agenti**, C++ impiega **4,718 ms** con un 95° percentile molto stretto (**4,992 ms**, deviazione standard 0,21 ms), rispettando sia 60 che 120 FPS; Jason sale a **8,055 ms** con una coda `p95` di **12,555 ms**, sforando il budget dei 120 FPS.»*

### Slide 21 — WB1.1–WB1.4: Isolated Reasoning Phases (`~1:00`)
*«Guardando le singole fasi isolate di `WB1`: nello stepping dei piani (`WB1.3`) C++ è fino a **67×** più veloce a piccolo $N$ e **4,7×** a 5.000 agenti. È interessante notare che in `WB1.4` (SLD + NAF) a $N=5.000$ Java raggiunge circa la parità (~1×) grazie al warm-up completo del JIT HotSpot C2 sui loop ripetitivi — un risultato coerente e trasparente, mentre C++ resta nettamente più stabile in varianza e memoria.»*

### Slide 22 — WB2: Heap Memory Footprint & RAII (`~1:00`)
*«In `WB2` misuriamo il footprint di memoria (`mallinfo2` in C++ vs heap live post-GC in Java): il layout contiguo di `CPP_LIB` mantiene una crescita lineare molto più contenuta rispetto al grafo di oggetti Java, e l'istanziazione di 5.000 agenti è **15,5×** più rapida, con rilascio istantaneo della memoria via RAII.»*

### Slide 23 — WB3: Cognitive Stress Scaling (`~1:00`)
*«Sotto stress cognitivo (`WB3`) — 25.000 belief, risoluzioni SLD a 6 hop (`WB3.2`), scansione di 50 piani (`WB3.3`) e flooding di messaggi FIPA-KQML (`WB3.4`) — il motore SLD iterativo con `UnionFind` da 24 byte mantiene uno speedup di **6,5×** su 6-hop SLD e **4,1×** sullo scan dei piani anche a 5.000 agenti.»*

### Slide 24 — WB4 & WB5: Unification, Percept Churn & Multi-Intention (`~1:00`)
*«In `WB4` (termini composti profondi e liste ricorsive `[Head|Tail]`) e `WB5` (10 revisioni sensoriali per frame e scheduling round-robin di 5 intenzioni concorrenti), C++ ottiene **6,6×** sul *Percept Churn* (`WB5.1`) e **13,7×** a $N=5.000$ (fino a **147,2×** a basso $N$) sullo scheduling multi-intenzione (`WB5.2`).»*

### Slide 25 — Global Speedup Overview (`~1:00`)
*«Questo grafico riassume gli speedup globali su tutti i workbench: i guadagni più marcati emergono proprio dove C++ elimina l'allocazione sull'heap JVM e l'interpretazione AST — *plan stepping*, *multi-intention scheduling*, *percept churn* e *deep SLD* — con scaling pulito $\mathcal{O}(N)$ fino a 5.000 agenti.»*

---

## Sezione 6 — Conclusions & Future Work (`~2:30`)

### Slide 26 — Conclusions & Current Boundaries (`~1:15`)
*«Per concludere, abbiamo risposto alle tre Research Questions: compilazione AOT completa di AgentSpeak(L) in C++17 senza VM (RQ1), determinismo zero-GC entro il frame budget real-time (RQ2), e speedup sostanziali fino a 5.000 agenti (RQ3).»*

*«Riconosciamo con chiarezza tre limiti attuali:
1. La Plan Library è statica a build-time (niente `.add_plan` o `tellHow` a runtime, compromesso accettabile nei videogiochi);
2. La notifica di fine azione (`handle.complete()`/`fail()`) è responsabilità esplicita dello sviluppatore lato Godot;
3. Manca ancora il porting end-to-end di un intero gioco narrativo preesistente di VEsNA-Pro / Regia.»*

### Slide 27 — Future Work & Q&A (`~1:15`)
*«Come sviluppi futuri, l'architettura apre tre direzioni naturali: l'integrazione end-to-end con un progetto completo VEsNA-Pro / Regia, la parallelizzazione del tick BDI su più core tramite il **`WorkerThreadPool`** di Godot (come illustrato nello schema) per scalare a decine di migliaia di agenti, e l'adozione di **Coroutine C++20** (`co_await`) direttamente su `BDIActionHandle`.»*

*«Grazie per l'attenzione, sono a disposizione per le vostre domande.»*

---

## Prontuario Rapido per le Domande (Q&A)

1. **«Perché `p95` è maggiore di $\mu + \sigma$ in Tabella 8.2?»** *(Salta a Slide 28 — Backup 1)*
   - $\mu \pm \sigma$ è una sola deviazione standard (in una normale copre fino a ~p84), mentre il 95° percentile cade intorno a $\mu + 1,645\sigma$. Inoltre su $R=10$ run, `np.percentile(..., 95)` interpola tra i due run più lenti, rappresentando quindi il peggior caso tipico osservato.
2. **«Perché in `WB1.4` e `WB3.4` a $N=5.000$ Java va quasi come C++ (~1×)?»**
   - Su migliaia di iterazioni identiche, il JIT HotSpot C2 di OpenJDK 25 compila i loop caldi in codice nativo, e le operazioni su stringhe/mappe (`std::string`, `std::multimap`) hanno costo asintotico comparabile. Ma nei giochi real-time C++ continua a vincere su **varianza, coda `p95`, consumo di memoria e assenza di pause GC**.
3. **«Perché avete scartato il primo prototipo con SWI-Prolog (`libswipl`)?»**
   - Incorporare la WAM di SWI-Prolog in Godot spostava solo il problema dalla JVM a un'altra VM con proprio GC, string marshaling e dipendenze dinamiche esterne. Re-ingegnerizzare il motore in C++17 puro ha eliminato del tutto il problema.
4. **«Come gestite le percezioni in 3D con ostacoli (es. guardia e pilastro)?»**
   - I segnali push di `Area3D` scattano solo all'ingresso/uscita del volume, quindi non rilevano un'occlusione *dentro* il cono visivo: in quel caso si affiancano raycast on-demand accelerati da BVH/Octree in $\mathcal{O}(\log K)$, che è un compromesso del layer sensoriale del game engine e non del transpiler.
