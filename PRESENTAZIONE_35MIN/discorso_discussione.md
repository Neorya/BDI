# Traccia del Discorso — Discussione di Tesi (30–35 minuti)

**Titolo:** *VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler*  
**Candidato:** Francesco Matano  
**Slide abbinate:** `presentation_vesnapro_cpp_en.pdf` (**33 slide principali + 2 di backup = 35 slide**)

> **Consiglio sul ritmo:** Il totale stimato è di **32–35 minuti** (inclusi ~2 minuti opzionali per un breve video/demo su Godot 4 alla Slide 21). Nella Sezione 5 (Slide 24–31), ogni blocco presenta **prima il protocollo e i risultati numerici chiave**, così sui grafici successivi puoi andare veloce (~25–30 secondi per grafico) indicando solo l'andamento visivo.

---

## Slide 1 — Title Slide (`~0:30`)
*«Buongiorno alla commissione. Oggi presento il mio lavoro di tesi magistrale intitolato **VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler**, svolto sotto la supervisione dei professori Davide Ancona, Viviana Mascardi e Fabio Casale, con il professor Giovanni Lagorio come correlatore.»*

## Slide 2 — Agenda (`~0:40`)
*«La presentazione è divisa in sei parti: partiremo dal contesto della Game AI e dal vincolo del frame budget; vedremo la pipeline del transpiler Ahead-Of-Time; racconterò perché abbiamo scartato SWI-Prolog e come è strutturato il runtime nativo C++17 `CPP_LIB`; passeremo al plugin per Godot 4, all'API lato sviluppatore e al caso di studio 2D; infine vedremo il protocollo equo di benchmark contro Jason 3.3.0, i risultati sui 5 workbench, le conclusioni e i limiti attuali.»*

---

## Sezione 1 — Context & Motivation (`~4:30`)

### Slide 3 — Classical Game AI & The Frame Budget (`~1:15`)
*«Nell'industria videoludica la Game AI si basa tradizionalmente su quattro modelli classici: le **Macchine a Stati Finiti (FSM)**, rapidissime in $\mathcal{O}(1)$ ma soggette a esplosione quadratica $\mathcal{O}(n^2)$ delle transizioni; i **Behavior Trees**, modulari ma privi di memoria simbolica strutturata; e pianificatori come **GOAP** e **HTN**.»*

*«Tutti questi approcci nascono per un vincolo durissimo, mostrato nella barra in basso: a **60 FPS** un intero frame dura **16,66 millisecondi**, e appena **8,33 millisecondi** a 120 FPS. Tolti rendering, fisica e audio, all'intero sottosistema AI restano solo **1,0–2,5 millisecondi per frame**, senza alcuno stallo. Quando però vogliamo NPC con narrazione emergente e credenze persistenti, il paradigma cognitivo **BDI (Belief–Desire–Intention)** e **AgentSpeak(L)** offrono molta più espressività. Il nostro obiettivo è portare il paradigma BDI dentro questa fetta da 1–2,5 ms.»*

### Slide 4 — The UniGe Research Ecosystem (`~1:00`)
*«Questo lavoro si inserisce nella filiera di ricerca del DIBRIS. Nei lavori precedenti (**VEsNA** e **VEsNA-Pro**), gli agenti BDI venivano eseguiti in **Jason** su JVM e collegati a Unity o Godot via WebSocket e JSON. Più recentemente, **Regia** ha introdotto un DSL narrativo ad alto livello per game designer che transpila automaticamente in **AgentSpeak(L)**.»*

*«**VEsNA-ProC++** chiude il divario esecutivo sostituendo completamente il layer JVM e di rete: compiliamo AgentSpeak(L) **Ahead-Of-Time** in C++17 nativo eseguito direttamente dentro **Godot 4**.»*

### Slide 5 — The JVM & IPC Bridge Bottleneck (`~1:15`)
*«Perché Jason fatica a rispettare il frame budget dei videogiochi? Per quattro colli di bottiglia principali:
1. **Pause di Garbage Collection Stop-The-World**, causate dall'allocazione continua di oggetti temporanei sull'heap Java;
2. **Interpretazione dell'AST a runtime** ad ogni ciclo di ragionamento;
3. **Contenzione dei thread OS**, dato che il modello multi-thread di Jason confligge con il main loop sincrono `_process(delta)` di Godot;
4. **Serializzazione IPC testuale** (JSON/WebSocket) tra JVM e motore C++, che introduce latenza di socket ad ogni percezione o azione.»*

### Slide 6 — Research Questions (`~0:55`)
*«Da qui nascono le tre Research Questions della tesi:
1. **Semantic Fidelity & AOT Compilation:** è possibile compilare AOT AgentSpeak(L) in macchine a stati C++17 senza alcuna VM a runtime?
2. **Real-Time Determinism & Frame Budget:** un runtime nativo C++17 può eliminare le pause GC e rispettare il budget di 1–2,5 ms per frame?
3. **Data-Oriented Scalability:** che guadagni di velocità e memoria otteniamo rispetto a Jason 3.3.0 fino a 5.000 agenti?»*

---

## Sezione 2 — AOT Transpiler Pipeline (`~3:30`)

### Slide 7 — Ahead-Of-Time Transpiler Pipeline (`~1:00`)
*«Passiamo al transpiler Python → C++17. Tutto il lavoro pesante avviene **a build-time** in quattro stadi:
1. **Parser:** grammatica **Lark LALR(1)** in tempo lineare;
2. **AST:** conversione del parse tree in un modello dati tipizzato;
3. **Normalizer:** espansione degli `include`, rinomina delle wildcard `_`, iniezione di `[source(self)]` e appiattimento delle regole di Horn;
4. **Synthesis:** template **Jinja2** che generano codice C++17 pronto sia per binari standalone sia per **Godot 4 GDExtension**.»*

### Slide 8 — Coroutine-Like Plan Compilation (1/2) (`~1:25`)
*«Ecco un esempio concreto. A sinistra vedete un classico piano AgentSpeak(L): se una stanza è sporca e la batteria è sopra il 30%, vai nella stanza, puliscila, aggiorna i belief e ispeziona ancora. A destra vedete il codice C++17 generato: il corpo del piano diventa una macchina a stati **`switch(step)`** dentro `execute_step()`. Ogni istruzione corrisponde a un `case`, e per le azioni durative come `move_to(R)` la funzione ritorna `SUSPENDED` senza mai bloccare il thread.»*

### Slide 9 — Coroutine-Like Plan Compilation (2/2) (`~0:55`)
*«Questo schema ci offre tre vantaggi chiave:
1. **1 Step per Tick:** ogni frame esegue una sola istruzione, mantenendo un costo limitato e prevedibile;
2. **Non-Blocking `SUSPENDED`:** le azioni lunghe sospendono il piano senza bloccare il game loop;
3. **Zero Runtime Interpreter:** nessuna VM, solo codice C++17 compilato nativamente.»*

---

## Sezione 3 — Pivot & Native C++17 Runtime (`~8:15`)

### Slide 10 — Architectural Pivot: Why Not Embedded SWI-Prolog? (`~1:20`)
*«All'inizio del progetto abbiamo provato una scorciatoia: incorporare in C++ una libreria Prolog esistente, **SWI-Prolog (`libswipl`)**, per gestire logica e unificazione.»*

*«Abbiamo però scartato quel prototipo per tre motivi concreti: manteneva comunque una VM esterna (la WAM) con il proprio Garbage Collector; convertire stringhe e termini tra C++ e Prolog aveva un costo continuo; e distribuire `libswipl` come libreria dinamica esterna complicava il deploy multipiattaforma in Godot. In pratica spostava solo il problema dalla JVM a Prolog. Per questo abbiamo progettato da zero un runtime C++17 **header-only** (solo file `.hpp`, zero dipendenze esterne): `CPP_LIB`.»*

### Slide 11 — Engineering Challenges & Architectural Choices (`~1:15`)
*«Nel progettare `CPP_LIB` abbiamo risolto tre problemi ingegneristici chiave:
1. La risoluzione SLD ricorsiva rischiava uno **stack overflow C++** su regole profonde → l'abbiamo sostituita con uno **stack iterativo di `ChoicePoint`** senza ricorsione;
2. Le azioni fisiche multi-frame avrebbero **bloccato il game loop** → risolto con **`switch(step)` + `BDIActionHandle`**;
3. Le gerarchie OOP classiche causavano **vtable e frammentazione sull'heap** → risolto con **`std::variant` inline + RAII deterministico**.»*

### Slide 12 — Native C++17 Runtime — Execution Layer (`~0:55`)
*«Ecco lo strato di esecuzione di VesnaPro. Lo strato è gestitio principalemnte dalla classe `bdi::Agent` che ne è il coordinatore centrale. La classe si occupa del reasoning cycle dell'agente e  riceve percezioni, aggiornar la belief base dell'agente  riceve e gestisce i messaggi inviati dalgli altri agenti --next slide-- e invia messaggi FIPA-KQML (timbrando automaticamente `[source(Sender)]`), seleziona i piani dalla `Plan Library` compilata e fa avanzare i frame attivi nello stack delle `Intention`.»*

### Slide 13 — Native C++17 Runtime — Logic & Inference Layer (`~1:10`)
*«Nello strato logico troviamo la `BeliefBase` indicizzata per funtore e arità (che accelera il recupero dei candidati a $\mathcal{O}(\log K + M)$) e il `ResolutionEngine`. Quest'ultimo esegue risoluzione SLD **iterativa** su regole di Horn e *Negation as Failure*, usando un `ChoicePoint` sullo stack esplicito (indice clausola, goal residui e copia da 24 byte della `UnionFind`) per fare backtracking in modo rapido e sicuro.»*

### Slide 14 — Data-Oriented Memory Layout (`~1:05`)
*«Sul fronte memoria, i runtime OOP e Java spargono piccoli oggetti sull'heap con puntatori virtuali e pause GC. In VEsNA-ProC++, `bdi::Term` utilizza `std::variant` per memorizzare numeri, stringhe corte (con Small String Optimization) e variabili **direttamente inline per valore**. Solo i letterali composti annidati usano `std::shared_ptr<const Literal>` immutabili, con rilascio automatico via **RAII** e zero GC.»*

### Slide 15 — 24-Byte `bdi::UnionFind` Unification (`~1:05`)
*«Come gestiamo l'abbinamento delle variabili durante il ragionamento? Di solito si usa una hash map per salvare i valori delle variabili, ma una hash map è pesante e, ogni volta che l'agente prova una regola diversa e deve tornare indietro (backtracking), copiarla costa molto. Abbiamo notato che un piano normale usa solo una manciata di variabili (in genere tra una e otto): così abbiamo sostituito la hash map con un minuscolo vettore Union-Find piatto da soli **24 byte**. Essendo così piccolo, la CPU riesce a tenerlo tutto nella cache più veloce, rendendo rapidissimi sia l'unificazione che il backtracking.»*

### Slide 16 — Deterministic `Agent::reasoningCycle()` (`~1:00`)
*«Ad ogni frame, `Agent::reasoningCycle()` esegue tre fasi semplici e limitate: **1. Ingestion** di percezioni e mail, **2. Deliberation** per scegliere un piano applicabile, e **3. Stepping** di una sola istruzione prima di restituire subito il controllo a Godot.»*

---

## Sezione 4 — Godot 4 Integration & Case Study (`~5:30`)

### Slide 17 — Godot 4 Bridge via GDExtension (`~0:55`)
*«Per collegarci a Godot 4 senza socket di rete abbiamo sviluppato una **GDExtension**. Il nodo `BDIAgentNative` vive direttamente nello SceneTree di Godot e chiama `reasoningCycle()` dentro `_process(delta)`, nello stesso spazio di memoria e con **zero IPC**. C'è una separazione netta di responsabilità: il nostro runtime C++ fa da cervello cognitivo, mentre il programmatore lato Godot collega i sensori della scena per inviare percezioni ed eventi al cervello ed esegue i movimenti fisici nel mondo.»*

### Slide 18 — Non-Blocking Durative Actions (`BDIActionHandle`) (`~1:10`)
*«Ecco come funzionano le azioni multi-frame con `BDIActionHandle`. Al **Frame $t$**, il cervello emette il segnale `environment_action` allegando un handle e ritorna **`SUSPENDED`**. Nei **Frame $t+1 \dots t+k$**, GDScript muove il personaggio fluidamente a 60 FPS mentre il cervello controlla solo un flag booleano. È importante notare che il cervello BDI non può sapere da solo quando un'animazione o un movimento fisico finisce in Godot: quindi lo script Godot deve chiamare esplicitamente `handle.complete()` (o `handle.fail()`), e al frame successivo il piano riprende da `step + 1`.»*

### Slide 19 — Zero-Terminal Godot 4 Editor Plugin (`~0:45`)
*«Per rendere il flusso comodo anche ai game designer, abbiamo creato un plugin nativo per l'editor di Godot 4. Come vedete nei tre screenshot:
1. inietta il bottone **`Transpile ASL`** direttamente nella toolbar in alto;
2. registra il tipo custom **`BDIAgentNode`** nella finestra *Create New Node*;
3. espone nell'Inspector le proprietà `Agent Name`, `Cycles per Frame` e `Active`, senza mai aprire il terminale.»*

### Slide 20 — Godot Developer API: Mind–Body Interface (`~1:00`)
*«Questa slide riassume l'API esatta che lo sviluppatore usa in Godot per far parlare il mondo con il cervello VEsNA-ProC++. A sinistra, nella direzione **World $\to$ Brain**, `BDIAgentNode` offre `add_belief`, `remove_belief`, `check_belief` e `post_event`. A destra, nella direzione **Brain $\to$ World**, il cervello emette il segnale `environment_action(name, args, handle)` e lo script di gioco risponde con `handle.complete()` o `handle.fail()` al termine dell'azione fisica.»*

### Slide 21 — 2D Multi-Agent Case Study (`~1:40` — spazio per eventuale breve video/demo)
*«Abbiamo validato l'intero sistema in un'arena 2D in Godot 4 con due robot AgentSpeak(L) scritti ad hoc sul classico scenario dei robot pulitori: `cleaner_robot.asl` e `smart_robot.asl`. Pattugliano le stanze, puliscono lo sporco e gestiscono la ricarica della batteria tramite azioni durative, monitorati dal vivo da un **White-Box BDI Inspector** a **60 FPS stabili**.»*

---

## Sezione 5 — Empirical Evaluation (`~6:45`)

### Slide 22 — Experimental Setup & Conditions (1/2) (`~0:50`)
*«Passiamo ai benchmark, eseguiti su Linux x86\_64 con CPU Intel Core i7-12700H. Confrontiamo **VEsNA-ProC++** compilato con `GCC -O3 -DNDEBUG` contro **Jason 3.3.0** su **OpenJDK 25 LTS** (HotSpot C2 JIT, G1GC). Abbiamo eseguito 17 sub-test su 10 taglie di popolazione da 1 a **5.000 agenti**, ciascuno ripetuto su 10 run indipendenti più 5 di warm-up, per un totale di **3.400 misurazioni** di latenza e memoria heap live.»*

### Slide 23 — Experimental Setup & Conditions (2/2) (`~1:15`)
*«Per garantire un confronto equo 1-a-1, abbiamo scritto due harness speculari (`multi_agent_bench.cpp` e `MultiAgentBench.java`) applicando tre controlli che **favoriscono deliberatamente Jason**:
1. **Sync Tick:** nessun thread pool OS in Jason, eseguiamo tutti gli agenti in un semplice loop single-thread;
2. **Zero Disk I/O:** pre-parsiamo tutti gli `.asl` una sola volta prima dei timer e li cloniamo in memoria;
3. **Zero IPC:** usiamo un mock in memoria (`FastEnvAgArch`), spegnendo socket, log e Mind Inspector, con warm-up JIT e `System.gc()` prima di ogni run.*

*Quindi in un videogioco reale con socket di rete e thread, il vantaggio di VEsNA-ProC++ sarebbe ancora più grande.»*

### Slide 24 — WB1: Experiment Design & Key Results (`~0:55`)
*«In **WB1** testiamo quattro fasi isolate (`WB1.1–1.4`) più un frame misto realistico (`WB1.5`: 20% eventi, 30% step di piano, 50% idle). I risultati chiave: a **1.000 agenti**, VEsNA-ProC++ impiega **1,035 ms** (pienamente dentro la fetta AI da 1,50 ms, contro 1,748 ms di Jason). A **5.000 agenti**, la nostra coda **p95 è 4,992 ms**, cioè **2,5× più stretta** dei 12,555 ms di Jason. Sullo step dei piani (`WB1.3`) siamo **4,7×–67× più veloci**, mentre su `WB1.4` a 5.000 agenti Java raggiunge ~1× grazie al compilatore JIT HotSpot C2.»*

### Slide 25 — WB1.5: Real-Time Frame Budget Scaling (`~0:25`)
*«Il grafico di `WB1.5` conferma questo scaling lineare pulito: VEsNA-ProC++ resta nettamente sotto i limiti di 60 FPS e 120 FPS fino a 5.000 agenti.»*

### Slide 26 — WB2: Experiment Design & Key Results (`~0:40`)
*«In **WB2** misuriamo la memoria heap live (`mallinfo2()` in C++ vs heap Java post-GC) e il tempo di istanziazione. Grazie al layout contiguo `std::variant`, VEsNA-ProC++ consuma **3,6× meno memoria** per sciami idle e **3,1× meno** per sciami attivi, creando 5.000 agenti **15,5× più velocemente** con rilascio istantaneo RAII.»*

### Slide 27 — WB2: Heap Memory Footprint & RAII (`~0:20`)
*«Il grafico di `WB2` evidenzia questa crescita lineare e contenuta rispetto al grafo di oggetti JVM.»*

### Slide 28 — WB3–WB5: Experiment Design & Key Results (`~0:50`)
*«Nei workbench **WB3–WB5** mettiamo sotto stress estremo i motori con 25.000 belief, catene SLD a 6 hop, scansione di 50 piani, flooding KQML, unificazione annidata, 10 percezioni/frame e 5 intenzioni attive in round-robin. A 5.000 agenti, VEsNA-ProC++ è **6,5× più veloce** su SLD profondo (`WB3.2`), **4,1×** su 50-plan scan (`WB3.3`), **6,6×** sul percept churn (`WB5.1`) e **13,7×** (fino a **147×** a basso $N$) sullo scheduling multi-intenzione (`WB5.2`).»*

### Slide 29 — WB3: Cognitive Stress Scaling (`~0:20`)
*«Qui vediamo le curve di stress cognitivo `WB3`, con il divario netto su SLD iterativo profondo e scansione piani.»*

### Slide 30 — WB4 & WB5: Unification, Churn & Multi-Intention (`~0:20`)
*«Qui `WB4` e `WB5`, che confermano l'efficienza della `BeliefBase` piatta e dello stepping multi-intenzione senza copie.»*

### Slide 31 — Global Speedup Overview (WB1--WB5) (`~0:30`)
*«Questo grafico riassume gli speedup su tutti e cinque i workbench: i guadagni più forti emergono proprio dove C++ elimina l'allocazione JVM e l'interprete AST.»*

---

## Sezione 6 — Conclusions & Current Gaps (`~2:15`)

### Slide 32 — Conclusions & Current Boundaries (`~1:10`)
*«In conclusione, VEsNA-ProC++ risponde alle tre Research Questions: compilazione AOT di AgentSpeak(L) in C++17 senza VM (RQ1), determinismo zero-GC entro il frame budget real-time (RQ2), e forti guadagni di velocità e memoria fino a 5.000 agenti (RQ3).*

*Indichiamo con trasparenza tre limiti: libreria dei piani statica a build-time, chiamata esplicita di `handle.complete()`/`fail()` lato Godot, e porting completo di un gioco VEsNA-Pro / Regia ancora da svolgere.»*

### Slide 33 — Current Gaps, Future Directions & Q&A (`~1:05`)
*«Per chiudere in modo trasparente sulle mancanze attuali e i prossimi passi:
1. **Partial AgentSpeak(L):** la versione attuale non copre il 100% di AgentSpeak(L)/Jason (mancano la meta-programmazione a runtime come `.add_plan`/`tellHow` e alcune internal actions di Jason);
2. **Host-Side Engine Wiring:** la gestione del completamento azioni e del line-of-sight 3D resta esplicitamente lato script Godot;
3. **Next Milestones:** porting end-to-end di un intero gioco narrativo VEsNA-Pro / Regia, parallelizzazione multi-core e coroutine C++20.*

*Grazie per l'attenzione, sono a disposizione per le vostre domande.»*

---

## Prontuario Rapido per le Domande (Q&A)

1. **«Perché `p95` è maggiore di $\mu + \sigma$?»** *(Salta a **Slide 34 — Backup 1**)*
   - $\mu + 1\sigma$ corrisponde circa all'84° percentile (non al massimo), mentre il 95° percentile cade intorno a $\mu + 1,645\sigma$. Inoltre su $R=10$ run, `p95` interpola tra i due run più lenti, indicando il peggior caso tipico osservato.
2. **«Come mai C# funziona bene in Unity/Godot pur avendo un Garbage Collector simile a Java?»**
   - Quattro motivi: (1) il core di Unity/Godot (rendering, fisica) è comunque in C++ nativo; (2) C# offre `struct` (value types), `ref`/`in`, `stackalloc` e `Span<T>` per evitare allocazioni heap nei loop caldi (Java standard no); (3) quando il GC di C# crea comunque picchi, Unity usa Burst + DOTS/ECS (`NativeArray<T>`) per bypassarlo del tutto; (4) C# gira in-process nel motore, mentre Jason unisce un interprete simbolico molto allocativo a una JVM separata con IPC.
3. **«Perché in `WB1.4` e `WB3.4` a 5.000 agenti Java va quasi come C++ (~1×)?»**
   - Dopo il warm-up, il JIT HotSpot C2 compila i loop stretti in codice nativo e le operazioni su stringhe/mappe hanno costo paragonabile, ma C++ resta superiore su `p95`, stabilità, 3× meno RAM e zero pause GC.
4. **«I file `cleaner_robot.asl` e `smart_robot.asl` sono presi dagli esempi di Jason?»**
   - No, sono stati scritti ad hoc per questa tesi (ispirati al classico scenario dei robot pulitori) proprio per testare azioni durative multi-frame (`move_to`, `clean_room`, `recharge`), NAF e gestione batteria in Godot 4.
5. **«Come si confrontano le complessità teoriche tra i paradigmi di Game AI?»** *(Salta a **Slide 35 — Backup 2**)*
   - Mostra direttamente la tabella comparativa.
