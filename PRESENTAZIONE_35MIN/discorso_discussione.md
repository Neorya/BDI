# Traccia del Discorso — Discussione di Tesi (30–35 minuti)

**Titolo:** *VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler*  
**Candidato:** Francesco Matano  
**Slide abbinate:** `presentation_vesnapro_cpp_en.pdf` (**30 slide principali + 2 di backup = 32 slide**)

> **Consiglio sul ritmo:** Il totale stimato è di **33–35 minuti** (inclusi ~2–3 minuti opzionali per un breve video/demo su Godot 4 alla Slide 20). Per tenere alto il ritmo nella parte sperimentale (Slide 23–28), dai più spazio a **Slide 23 (`WB1.5`)** e **Slide 28 (`Global Speedup`)**, e scorri gli altri quattro grafici (`WB1.1–1.4`, `WB2`, `WB3`, `WB4–5`) in 35–45 secondi l'uno citando un solo numero chiave per grafico.

---

## Slide 1 — Title Slide (`~0:30`)
*«Buongiorno alla commissione. Oggi presento il mio lavoro di tesi magistrale intitolato **VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler**, svolto sotto la supervisione dei professori Davide Ancona, Viviana Mascardi e Fabio Casale, con il professor Giovanni Lagorio come correlatore.»*

## Slide 2 — Agenda (`~0:45`)
*«La presentazione è articolata in sei parti: partiremo dal contesto della Game AI e dal vincolo del frame budget; vedremo la pipeline del transpiler Ahead-Of-Time; racconterò il pivot architetturale rispetto a SWI-Prolog e le scelte di design del runtime nativo C++17 `CPP_LIB`; passeremo all'integrazione in Godot 4 via GDExtension e al caso di studio 2D; infine analizzeremo il protocollo sperimentale equo contro Jason 3.3.0, i risultati sui 5 workbench, le conclusioni e gli sviluppi futuri.»*

---

## Sezione 1 — Context & Motivation (`~4:45`)

### Slide 3 — Classical Game AI & The Frame Budget (`~1:15`)
*«Nell'industria videoludica la Game AI si basa tradizionalmente su quattro paradigmi: le **Macchine a Stati Finiti (FSM)**, rapidissime in $\mathcal{O}(1)$ ma soggette a esplosione quadratica $\mathcal{O}(n^2)$ delle transizioni; i **Behavior Trees**, modulari ma privi di memoria simbolica strutturata; e pianificatori come **GOAP** e **HTN**.»*

*«Tutti questi modelli nascono per un vincolo durissimo, mostrato nella barra in basso: a **60 FPS** un intero frame dura **16,66 millisecondi** (**8,33 ms** a 120 FPS). Tolti rendering e fisica, all'intero sottosistema AI restano appena **1,0–2,5 millisecondi per frame**, senza alcuno stallo. Quando vogliamo NPC con narrazione emergente e credenze persistenti entra in gioco il paradigma cognitivo **BDI (Belief–Desire–Intention)** e **AgentSpeak(L)** — la nostra sfida è portarlo dentro questa fetta da 1–2,5 ms.»*

### Slide 4 — The UniGe Research Ecosystem (`~1:15`)
*«Questo lavoro si inserisce direttamente nella filiera di ricerca del DIBRIS. Nei lavori precedenti (**VEsNA** e **VEsNA-Pro**), gli agenti BDI venivano eseguiti in **Jason** su JVM e collegati al motore di gioco via WebSocket/JSON. Più recentemente, **Regia** ha introdotto un DSL narrativo ad alto livello per game designer che transpila automaticamente in **AgentSpeak(L)**.»*

*«**VEsNA-ProC++** sostituisce completamente il layer JVM + rete: compiliamo AgentSpeak(L) **Ahead-Of-Time** in C++17 nativo, eseguendolo direttamente dentro **Godot 4** tramite GDExtension.»*

### Slide 5 — The JVM & IPC Bridge Bottleneck (`~1:15`)
*«Perché Jason non regge il frame budget dei videogiochi? Per quattro colli di bottiglia strutturali evidenziati in questo schema:
1. **Pause di Garbage Collection Stop-The-World** dovute al continuo ricambio di oggetti sull'heap Java;
2. **Interpretazione dell'AST a runtime** ad ogni ciclo di ragionamento;
3. **Contenzione dei thread OS**, dato che il modello multi-thread di Jason confligge con il game loop sincrono `_process(delta)` di Godot;
4. **Serializzazione IPC testuale** (JSON/WebSocket) tra JVM e motore C++, che introduce latenza di socket e copia dati ad ogni percezione o azione.»*

### Slide 6 — Research Questions (`~1:00`)
*«Da qui nascono le tre Research Questions della tesi:
1. **Semantic Fidelity & AOT Compilation:** è possibile compilare AOT la semantica operativa di AgentSpeak(L) in macchine a stati C++17 senza alcun interprete o VM a runtime?
2. **Real-Time Determinism & Frame Budget:** un runtime nativo C++17 può eliminare le pause GC e rispettare il budget di 1–2,5 ms per frame?
3. **Data-Oriented Scalability:** che guadagni di throughput e memoria otteniamo combinando layout contigui e unificazione Union-Find rispetto a Jason 3.3.0 fino a 5.000 agenti?»*

---

## Sezione 2 — AOT Transpiler Pipeline (`~3:45`)

### Slide 7 — Ahead-Of-Time Transpiler Pipeline (`~1:15`)
*«Passiamo al transpiler Python → C++17. Tutto il lavoro pesante avviene **a build-time** in quattro stadi deterministici:
1. **Parser:** grammatica **Lark LALR(1)** in tempo lineare $\mathcal{O}(n)$ senza backtracking;
2. **AST:** abbassamento del parse tree in un modello dati tipizzato;
3. **Normalizer:** espansione ricorsiva degli `include`, rinomina delle wildcard `_` in variabili anonime univoche, iniezione di `[source(self)]` e appiattimento delle regole di Horn;
4. **Synthesis:** generazione via template **Jinja2** di sorgenti C++17 pronti sia per binari standalone sia per librerie dinamiche **Godot 4 GDExtension**.»*

### Slide 8 — Coroutine-Like Plan Compilation (1/2) (`~1:30`)
*«Ecco un esempio concreto di compilazione: a sinistra un piano AgentSpeak(L) con trigger, contesto e corpo sequenziale (`move_to`, `clean_room`, aggiornamento belief, sub-goal). A destra la sottoclasse C++17 `bdi::Plan` generata automaticamente: il corpo del piano diventa una macchina a stati **`switch(step)`** dentro `execute_step()`. Ogni istruzione è un `case`, e per le azioni esterne durative come `move_to(R)` il piano controlla lo stato dell'azione asincrona senza mai bloccare il thread.»*

### Slide 9 — Coroutine-Like Plan Compilation (2/2) (`~1:00`)
*«Questo meccanismo garantisce tre proprietà essenziali per i videogiochi:
1. **1 Step per Tick:** ogni chiamata esegue una sola istruzione, mantenendo il costo per frame limitato;
2. **Non-Blocking `SUSPENDED`:** le azioni multi-frame sospendono l'intenzione e cedono subito il controllo a Godot;
3. **Zero Runtime Interpreter:** non esiste alcuna VM o visita di AST a runtime, è codice C++17 compilato nativamente.»*

---

## Sezione 3 — Pivot & Native C++17 Runtime (`~9:00`)

### Slide 10 — Architectural Pivot: Why Not Embedded SWI-Prolog? (`~1:30`)
*«Prima di arrivare al runtime C++17 definitivo, abbiamo esplorato una strada apparentemente più breve: incorporare in C++ una libreria Prolog esistente, **SWI-Prolog (`libswipl`)**, per delegare unificazione e risoluzione SLD.»*

*«Abbiamo però scartato quel prototipo per tre motivi chiari:
1. **WAM esterna + Garbage Collector di Prolog**, che reintroducevano pause non deterministiche;
2. **Overhead di marshaling C++ ↔ Prolog** per convertire continuamente stringhe e termini attraverso il confine C;
3. **Dipendenza dinamica esterna** (`libswipl.so`/`.dll`), scomoda da distribuire dentro una GDExtension multipiattaforma.*

*Incorporare SWI-Prolog spostava solo il problema dalla JVM alla WAM di Prolog: da qui la scelta di re-ingegnerizzare l'intero motore inferenziale in C++17 puro (`CPP_LIB`).»*

### Slide 11 — Engineering Challenges & Architectural Choices (`~1:30`)
*«Nel progettare `CPP_LIB` da zero abbiamo affrontato quattro problemi concreti, ognuno risolto con una scelta architetturale precisa:
1. **Stack overflow C++ su grafi SLD profondi** → risolto con uno stack esplicito iterativo di `ChoicePoint` (zero ricorsione);
2. **`std::unordered_map` per le variabili (>80 byte + allocazioni heap ad ogni backtrack)** → sostituito con una `bdi::UnionFind` contigua da 24 byte che entra in una cache line L1;
3. **Azioni multi-frame che bloccano il game loop** → risolte con `switch(step)` e `BDIActionHandle` asincrono;
4. **Frammentazione heap e vtable OOP** → eliminate con `std::variant` inline e deallocazione deterministica RAII.»*

### Slide 12 — Native C++17 Runtime — Execution Layer (`~1:00`)
*«Vediamo ora la struttura di `CPP_LIB`. Nello strato di esecuzione, `bdi::Agent` funge da coordinatore centrale: riceve percezioni e messaggi FIPA-KQML timbrati con `[source(Sender)]`, gestisce la coda degli `Event`, seleziona i piani dalla `Plan Library` compilata e fa avanzare i frame attivi sullo stack delle `Intention`.»*

### Slide 13 — Native C++17 Runtime — Logic & Inference Layer (`~1:15`)
*«Nello strato logico e inferenziale troviamo la `BeliefBase` indicizzata per funtore e arità — che riduce il recupero dei candidati da $\mathcal{O}(B)$ a $\mathcal{O}(\log K + M)$ — e il `ResolutionEngine`. Quest'ultimo esegue risoluzione SLD **iterativa** appoggiandosi allo stack esplicito di `ChoicePoint`: ad ogni scelta salva l'indice di clausola, i goal residui e una copia da 24 byte della `UnionFind`, supportando *Standardize Apart*, regole di Horn ricorsive e *Negation as Failure*.»*

### Slide 14 — Data-Oriented Memory Layout (`~1:15`)
*«Sul fronte memoria, in alto vedete il limite dei runtime OOP/JVM: ogni termine è un puntatore verso oggetti sparsi sull'heap con vtable e overhead di Garbage Collection. In basso vedete `bdi::Term` in VEsNA-ProC++: utilizza `std::variant` per memorizzare **inline per valore** numeri `double`, stringhe (con Small String Optimization) e variabili. Solo i letterali composti annidati usano `std::shared_ptr<const Literal>` immutabili, garantendo copie economiche e rilascio deterministico via **RAII**.»*

### Slide 15 — 24-Byte `bdi::UnionFind` Unification (`~1:15`)
*«Ecco in dettaglio l'ottimizzazione dell'unificatore: mentre `std::unordered_map` nel prototipo sforava gli 80 byte e allocava bucket sull'heap ad ogni `ChoicePoint`, la versione finale usa un semplice `std::vector<Node>` da soli **24 byte**. Dato che un piano usa in media 1–8 variabili, l'intera struttura entra comodamente dentro **una singola cache line L1 da 64 byte**: una scansione lineare in L1 batte l'hashing, e la *path compression* iterativa garantisce complessità $\mathcal{O}(n\alpha(n))$.»*

### Slide 16 — Deterministic `Agent::reasoningCycle()` (`~1:15`)
*«Il ciclo `Agent::reasoningCycle()` esegue tre fasi limitate ad ogni tick:
1. **Ingestion:** acquisisce percezioni e mail KQML con `[source(Sender)]`;
2. **Deliberation:** estrae un evento, filtra i piani con `match()` e valuta `check_context()` via SLD;
3. **Stepping:** avanza l'intenzione attiva di un solo step tramite `execute_step()`, cedendo subito il controllo a Godot fino al frame successivo.»*

---

## Sezione 4 — Godot 4 Integration & Case Study (`~5:30`)

### Slide 17 — Godot 4 Bridge via GDExtension (`~1:00`)
*«L'integrazione in Godot 4 avviene tramite **GDExtension**: il nodo `BDIAgentNative` vive direttamente nello SceneTree e richiama `reasoningCycle()` in modo sincrono dentro `_process(delta)`, nello stesso spazio di memoria del motore — **zero IPC e zero serializzazione**.»*

### Slide 18 — Non-Blocking Durative Actions (`BDIActionHandle`) (`~1:15`)
*«Per le azioni fisiche che durano più frame usiamo `BDIActionHandle`:
- al **Frame $t$**, il piano emette il segnale `environment_action` allegando l'handle e ritorna **`SUSPENDED`**;
- nei **Frame $t+1 \dots t+k$**, GDScript anima l'NPC a 60 FPS mentre il lato C++ controlla un semplice flag booleano in $\mathcal{O}(1)$;
- al **Frame $t+k+1$**, GDScript invoca `handle.complete()` (o `handle.fail()`), e l'intenzione riprende esattamente da `step + 1`.»*

### Slide 19 — Zero-Terminal Godot 4 Editor Plugin (`~0:45`)
*«Per rendere il workflow immediato ai game designer abbiamo integrato un plugin nativo nella toolbar di Godot 4: il bottone **`Transpile ASL`** compila gli script `.asl` con un solo clic senza aprire il terminale.»*

### Slide 20 — 2D Multi-Agent Case Study (`~2:30` — spazio per eventuale breve video/demo)
*«Abbiamo validato l'intera pipeline in un caso di studio 2D in Godot 4: due robot autonomi (`cleaner_robot.asl` e `smart_robot.asl`) condividono un'arena con stanze, sporco e stazione di ricarica, monitorati dal vivo da un **White-Box BDI Inspector** a **60 FPS stabili**.»*

---

## Sezione 5 — Empirical Evaluation (`~7:30`)

### Slide 21 — Experimental Setup & Conditions (1/2) (`~1:00`)
*«Passiamo alla valutazione sperimentale, eseguita su macchina Linux x86\_64 con Intel Core i7-12700H (14 core / 20 thread). Confrontiamo **VEsNA-ProC++** compilato con `GCC -O3 -DNDEBUG -std=c++17` contro **Jason 3.3.0** su **OpenJDK 25 LTS** (HotSpot C2 JIT e G1GC). La suite copre 17 sub-test su 10 livelli di popolazione da $N=1$ fino a $5.000$ agenti, con 10 run indipendenti (+ 5 di warm-up), per un totale di **3.400 misurazioni** di tempo wall-clock e memoria heap live.»*

### Slide 22 — Experimental Setup & Conditions (2/2) (`~1:30`)
*«Un punto metodologico fondamentale: **come abbiamo garantito un confronto equo 1-a-1** tra un motore C++ compilato e Jason, che di default usa thread OS, parser da disco, socket e GUI?*

*Abbiamo scritto due harness speculari (`multi_agent_bench.cpp` e `MultiAgentBench.java`) applicando tre controlli che **favoriscono deliberatamente Jason**:
1. **Sync Tick:** nessun thread pool OS in Jason — chiamiamo `ts.reasoningCycle()` direttamente in un loop single-thread identico ad `agent.step()`;
2. **Zero Disk I/O:** pre-parsiamo tutti gli `.asl` una sola volta (`initTemplates()`) e cloniamo gli AST in memoria prima di far partire i timer;
3. **Zero IPC:** usiamo un mock in memoria (`FastEnvAgArch`) spegnendo socket, logging e Mind Inspector, con warm-up JIT e `System.gc()` prima di ogni run.*

*Quindi i guadagni che vedremo ora sono misurati nelle condizioni più favorevoli possibili a Jason: in un gioco reale con rete e thread il divario sarebbe ancora più ampio.»*

### Slide 23 — WB1.5: Real-Time Frame Budget Scaling (`~1:30`)
*«In `WB1.5` (il tick misto realistico), a **1.000 agenti** VEsNA-ProC++ impiega **1,035 ms** (pienamente dentro la fetta AI da 1,50 ms), contro **1,748 ms** di Jason (`p95 = 3,443 ms`). A **5.000 agenti**, C++ impiega **4,718 ms** con una coda `p95` molto stretta (**4,992 ms**, $\sigma = 0,21\,\text{ms}$), rispettando sia 60 che 120 FPS; Jason sale a **8,055 ms** con `p95 = 12,555 ms`, sforando i 120 FPS.»*

### Slide 24 — WB1.1–WB1.4: Isolated Reasoning Phases (`~0:45`)
*«Nelle fasi isolate, lo stepping dei piani (`WB1.3`) è **4,7×** più veloce a $N=5.000$ (fino a **67×** a $N=1$). In `WB1.4` (SLD + NAF) a $N=5.000$ Java raggiunge la parità (~1×) grazie al warm-up completo del JIT HotSpot C2 sui loop ripetitivi — risultato trasparente e atteso, mentre C++ resta superiore su varianza e memoria.»*

### Slide 25 — WB2: Heap Memory Footprint & RAII (`~0:45`)
*«In `WB2`, il layout contiguo di `CPP_LIB` riduce il footprint di memoria live di oltre **3×** rispetto all'heap Java post-GC, e l'istanziazione di 5.000 agenti è **15,5×** più rapida, con rilascio istantaneo RAII.»*

### Slide 26 — WB3: Cognitive Stress Scaling (`~0:45`)
*«Sotto stress cognitivo (`WB3`: 25.000 belief, 6-hop SLD, 50 piani, flooding KQML), la risoluzione SLD iterativa con `UnionFind` da 24 byte mantiene **6,5×** di speedup su 6-hop SLD (`WB3.2`) e **4,1×** sullo scan dei piani (`WB3.3`) a 5.000 agenti.»*

### Slide 27 — WB4 & WB5: Unification, Churn & Multi-Intention (`~0:45`)
*«Su termini composti profondi, liste ricorsive `[H|T]`, percept churn e scheduling round-robin di 5 intenzioni, C++ raggiunge **6,6×** su `WB5.1` (Percept Churn) e **13,7×** a $N=5.000$ (fino a **147,2×** a basso $N$) su `WB5.2` (Multi-Intention).»*

### Slide 28 — Global Speedup Overview (`~0:45`)
*«In sintesi, lo speedup globale premia esattamente le operazioni dove C++ elimina l'allocazione JVM e l'interprete AST, con scaling lineare pulito $\mathcal{O}(N)$ fino a 5.000 agenti.»*

---

## Sezione 6 — Conclusions & Future Work (`~2:30`)

### Slide 29 — Conclusions & Current Boundaries (`~1:15`)
*«Per concludere, abbiamo risposto alle tre Research Questions: compilazione AOT completa di AgentSpeak(L) in C++17 senza VM (RQ1), determinismo zero-GC dentro il frame budget real-time (RQ2) e speedup significativi fino a 5.000 agenti (RQ3).*

*Riconosciamo con chiarezza tre limiti attuali: la Plan Library è statica a build-time (niente `.add_plan` o `tellHow` a runtime), la chiamata `handle.complete()`/`fail()` è responsabilità esplicita dello sviluppatore lato Godot, e manca ancora il porting end-to-end di un intero gioco narrativo preesistente di VEsNA-Pro / Regia.»*

### Slide 30 — Future Work & Q&A (`~1:15`)
*«Come sviluppi futuri: parallelizzazione multi-core dei tick BDI tramite **`WorkerThreadPool`** di Godot (come mostrato nello schema), adozione di **Coroutine C++20 (`co_await`)** direttamente su `BDIActionHandle`, e integrazione end-to-end con un progetto completo VEsNA-Pro / Regia.*

*Grazie per l'attenzione, sono a disposizione per le vostre domande.»*

---

## Prontuario Rapido per le Domande (Q&A)

1. **«Perché `p95` è maggiore di $\mu + \sigma$ in Tabella 8.2?»** *(Salta a **Slide 31 — Backup 1**)*
   - $\mu \pm \sigma$ è una sola deviazione standard (in una normale copre fino a ~p84), mentre il 95° percentile cade intorno a $\mu + 1,645\sigma$. Inoltre su $R=10$ run, `np.percentile(..., 95)` interpola tra i due run più lenti, rappresentando quindi il peggior caso tipico osservato.
2. **«Come si confrontano le complessità teoriche con FSM, BT, GOAP, HTN, Jason e LightBDI?»** *(Salta a **Slide 32 — Backup 2**)*
   - Mostra direttamente la tabella comparativa: VEsNA-ProC++ è l'unico a combinare FOL AgentSpeak(L), unificazione $\mathcal{O}(n\alpha(n))$, zero GC e zero IPC.
3. **«Perché in `WB1.4` e `WB3.4` a $N=5.000$ Java va quasi come C++ (~1×)?»**
   - Su migliaia di iterazioni identiche il JIT HotSpot C2 compila i loop caldi in codice nativo e le operazioni su stringhe/mappe hanno costo paragonabile, ma nei giochi real-time C++ resta superiore su **varianza, coda `p95`, memoria e assenza di pause GC**.
4. **«Come gestite le percezioni 3D con ostacoli (es. guardia e pilastro)?»**
   - I segnali push `Area3D` scattano solo all'ingresso/uscita del volume, quindi si affiancano raycast on-demand accelerati da BVH/Octree in $\mathcal{O}(\log K)$ (compromesso del layer sensoriale del game engine, non del transpiler).
