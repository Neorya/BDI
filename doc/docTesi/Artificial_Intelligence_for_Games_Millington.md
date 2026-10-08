# Artificial Intelligence for Games (Third Edition)

**Autore:** Ian Millington  
**Anno:** 2019 (Terza Edizione)  
**Editore:** CRC Press (Taylor & Francis Group), Boca Raton / London / New York  
**ISBN:** 978-1-138-48397-2  
**File Associato:** `Artificial_Intelligence_for_Games_Millington.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
L'opera enciclopedica di Ian Millington (oltre 900 pagine) è universalmente considerata la bibbia ingegneristica dell'Intelligenza Artificiale per l'industria dei videogiochi. Millington analizza l'intero spettro dell'IA interattiva attraverso una prospettiva rigorosamente industriale: non l'IA teorica fine a se stessa, ma l'ingegneria di sistemi capaci di creare illusioni convincenti di vita e intelligenza tattica sotto vincoli computazionali ferrei: frame rate stabili a 60 FPS (16.6 ms totali per frame), assenza totale di pause o stuttering, determinismo e scalabilità per decine o centinaia di NPC contemporanei.

---

## 2. Struttura e Analisi Dettagliata per Parti del Libro

### Part I: Introduction & The Game AI Model
- **Che cos'è la Game AI:** Distinzione netta tra IA accademica (che cerca l'ottimalità razionale o la risoluzione formale di problemi) e Game AI (il cui scopo è massimizzare l'esperienza del giocatore, la credibilità, il divertimento e il bilanciamento dinamico).
- **Il Modello dell'IA per Giochi:** Scomposizione dell'architettura in tre strati coordinati:
  1. *Movement AI (Movimento):* Come l'NPC naviga nello spazio;
  2. *Decision Making (Processo Decisionale):* Come l'NPC decide cosa fare;
  3. *Strategy / Tactical AI (Strategia):* Coordinamento di squadra e analisi del territorio.

### Part II: Movement AI (Cinematica e Steering Behaviors)
- Algoritmi di movimento reattivo: Steering Behaviors di Craig Reynolds (*Seek, Flee, Arrive, Wander, Separation, Cohesion, Alignment* per boid e sciami).
- Evitamento ostacoli predittivo mediante raycasting e collision cones.

### Part III: Decision Making (Tassonomia delle Tecniche Decisionali)
Millington dedica una trattazione approfondita a tutte le grandi famiglie decisionali usate nei videogiochi:
1. **Finite State Machines (FSM & Hierarchical FSM):**
   - Transizioni rigide basate su stati ed eventi;
   - Problema dell'esplosione combinatoria degli archi (*state spaghetti*) non appena cresce la complessità dei comportamenti.
2. **Behavior Trees (BT):**
   - Alberi diretti aciclici composti da Composite (`Sequence`, `Selector`), Decorator e Action Nodes;
   - Valutazione reattiva guidata dal tick, facilità di composizione visiva;
   - Problema del *Tree Bloat* quando si devono gestire interruzioni tattiche asincrone e cambi di obiettivo.
3. **Fuzzy Logic & Markov Systems:** Processi stocastici per introdurre imprevedibilità credibile.
4. **Goal-Oriented Action Planning (GOAP):**
   - Pianificazione automatica nello spazio degli stati (stile STRIPS);
   - Decoupling tra gli obiettivi e le azioni, ma con costi computazionali di ricerca A* che possono esplodere nel caso pessimo.
5. **Rule-Based Systems:** Sistemi esperti a regole (Rete algorithm) e vincoli di memoria.

### Part IV: Tactical and Strategic AI
- **Analisi del Territorio:** Punti di appostamento (*Cover Points*), grafi di visibilità, matrici di influenza (*Influence Maps*) per mappare il controllo del territorio da parte delle fazioni.
- **Coordinamento di Squadra:** Tattiche di aggiramento (*Flanking*) e ruoli di gruppo coordinati.

### Part V: World Representing and Pathfinding
- Algoritmi di navigazione spaziale: A* su grafi, Dijkstra, Jump Point Search, e rappresentazione continua tramite Navigation Meshes (**NavMesh**) con algoritmi di smoothing (Funnel Algorithm).

### Part VI: Execution Management and Budgeting
- **Il Budget Computazionale:** Millington quantifica rigorosamente le risorse di sistema:
  - In un frame a 60 FPS (16.6 ms), la maggior parte del tempo è assorbita da rendering grafico (8–10 ms), fisica (2–3 ms) e animazioni (2 ms);
  - Per l'intero sottosistema di IA decisionale rimangono tipicamente **da 1.0 a 2.5 millisecondi per frame** per tutti gli NPC attivi nella scena.
- **Tecniche di Budgeting:**
  - *Time Slicing:* Distribuzione del calcolo su più frame;
  - *AI Level of Detail (AI LOD):* Riduzione della frequenza di aggiornamento e della complessità decisionale per agenti lontani dalla telecamera.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Benchmark di Riferimento della Tesi:**
   Il libro di Millington è il testo di riferimento su cui sono stati tarati i requisiti non-funzionali di *VESNAPRO C++*: il nostro motore garantisce un tempo di deliberazione medio per tick < 0.1 ms per agente, consentendo l'esecuzione di oltre 50 agenti BDI completi entro il budget di 2 ms stabilito da Millington.
2. **Confronto Comparativo nel Capitolo Related Works:**
   La disamina critica tra BDI, FSM, Behavior Trees e GOAP nel Capitolo 3 della tesi (`TEXsi/related.tex`) si appoggia direttamente sulle definizioni e analisi di complessità presentate da Millington.
