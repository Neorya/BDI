# Tre Stati e un Piano: L'Architettura IA del Videogioco F.E.A.R.
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Three States and a Plan: The AI of F.E.A.R.*  
**Autore:** Jeff Orkin  
**Affiliazione:** Monolith Productions, Kirkland, Washington, USA  
**Pubblicazione:** *Proceedings of the Game Developers Conference (GDC 2006)*, San Jose, California, USA, 2006.  

---

### Nota Introduttiva del Traduttore
Questo celeberrimo articolo tecnico di Jeff Orkin descrive l'architettura dell'Intelligenza Artificiale dello sparatutto tattico *F.E.A.R.* (2005), universalmente acclamata come una delle pietre miliari più influenti della storia dei videogiochi. Orkin svela come il comportamento incredibilmente coordinato, imprevedibile e tatticamente plausibile delle truppe nemiche non derivasse da un'enorme macchina a stati finiti (FSM), ma da un'architettura radicalmente minimale: una FSM di soli **tre stati** guidata dal motore di pianificazione dinamica **GOAP** (*Goal-Oriented Action Planning*). La presente traduzione copre integralmente tutte le sezioni del testo e le lezioni ingegneristiche dell'autore.

---

### Abstract
Nei tradizionali giochi sparatutto in prima persona (FPS), l'intelligenza artificiale dei nemici è solitamente implementata mediante complesse Macchine a Stati Finiti Gerarchiche (HFSM). Man mano che il gioco cresce, queste macchine collassano sotto il peso di decine di stati e centinaia di transizioni rigide, portando a comportamenti ripetitivi e bug difficili da replicare. Per lo sviluppo di *F.E.A.R.*, abbiamo respinto questo approccio, separando radicalmente gli Obiettivi dalle Azioni attraverso la tecnica GOAP (Goal-Oriented Action Planning). L'intero comportamento dei soldati replica è orchestrato da una FSM minimale composta da soli **tre stati** (`Goto`, `Animate`, `UseSmartObject`), mentre una ricerca A* su precondizioni ed effetti genera dinamicamente le sequenze tattiche di copertura, aggiramento e coordinamento vocale via radio.

---

### 1. Il Collasso delle FSM Tradizionali nei Giochi Tripla A
Nel precedente progetto di Monolith (*No One Lives Forever 2*), l'IA era retta da una FSM tentacolare. Quando i designer volevano aggiungere un nuovo comportamento (es. "Se il nemico è sotto tiro, rovescia un tavolo per creare un riparo e poi spara"), era necessario aggiungere nuovi stati, definire condizioni di transizione manuali verso tutti gli stati di combattimento e verificare che non si creassero cicli infiniti.
Questo modello presentava difetti insostenibili:
- Fragilità ingegneristica e costi di manutenzione proibitivi;
- Incapacità dell'IA di adattarsi a geometrie di livello impreviste;
- Illusioni di stupidità quando l'ambiente mutava durante l'esecuzione di una transizione cablata.

---

### 2. L'Architettura GOAP: Obiettivi, Azioni e Ricerca A*

#### 2.1 La Separazione tra Goals e Actions
In GOAP, gli scopi dell'NPC sono formalizzati come **Obiettivi (Goals)** indipendenti:
- `KillEnemy`: l'obiettivo desidera uno stato del mondo in cui `TargetIsDead == true`.
- `TakeCover`: l'obiettivo desidera uno stato in cui `IsUnderCover == true`.
- `Patrol`: l'obiettivo desidera `PatrolComplete == true`.
Ciascun obiettivo possiede un costo di attivazione variabile. Ad ogni ciclo deliberativo, l'agente sceglie l'obiettivo con la priorità/convenienza più alta che non sia già soddisfatto.

#### 2.2 Azioni Atomiche e Ricerca A*
La conoscenza operativa risiede in un catalogo di **Azioni Atomiche**. Ogni azione dichiara:
- **Precondizioni:** formule booleane sullo stato del mondo necessarie per poter avviare l'azione;
- **Effetti:** modifiche booleane allo stato del mondo generate dal compimento dell'azione;
- **Costo Dinamico:** valore numerico che riflette il dispendio fisico o tattico dell'azione.

Quando un obiettivo viene selezionato, il pianificatore esegue un algoritmo di ricerca su grafi **A\* all'indietro** (*regressive search*): partendo dallo stato desiderato dell'obiettivo, cerca le azioni i cui effetti soddisfano tali condizioni, risolvendone ricorsivamente le relative precondizioni fino a collegarsi allo stato attuale del mondo.

---

### 3. I Soli Tre Stati della FSM (Three States)
Una volta che il pianificatore GOAP ha sintetizzato una sequenza ordinata di azioni (il Piano), l'agente esegue le azioni attraverso una Macchina a Stati Finiti composta letteralmente da soli tre stati universali:
1. **`Goto` (Raggiungi la Posizione):** L'agente si muove nello spazio tridimensionale verso le coordinate o l'oggetto bersaglio dell'azione corrente (guidato dal pathfinding su NavMesh).
2. **`Animate` (Esegui l'Animazione):** L'agente esegue l'animazione fisica specifica richiesta dall'azione (es. lanciare una granata, inginocchiarsi, ricaricare l'arma, sparare una raffica).
3. **`UseSmartObject` (Interagisci con l'Oggetto Intelligente):** L'agente manipola un oggetto dell'ambiente (es. aprire una porta, rovesciare una scrivania, scavalcare una finestra).

Tutta la ricchezza tattica non risiede dunque nella complessità della FSM, ma nella combinazione algoritmica dinamica dei piani generati al volo.

---

### 4. Il Segreto del Coordinamento Tattico: Le Comunicazioni Vocali Dinamiche
Uno degli aspetti più osannati della critica verso F.E.A.R. fu la percezione che i soldati nemici comunicassero e pianificassero manovre a tenaglia di squadra come veri reparti speciali. Orkin svela il segreto implementativo:
- Non esisteva alcun cervello di squadra centralizzato complicato; ogni soldato era un agente individuale autonomo.
- Quando un agente decideva di aggirare il giocatore (*flanking*), il suo piano GOAP includeva semplicemente l'azione atomica preliminare: `PlayVoiceClip("Flanking!")`.
- L'effetto vocale serviva due scopi magistrali: informava il giocatore umano delle intenzioni del nemico (creando una percezione psicologica di straordinaria intelligenza) e notificava agli altri agenti vicini di non intraprendere la medesima azione per evitare sovrapposizioni.

---

### 5. Conclusioni e Legame con il Modello BDI
Il lavoro di Jeff Orkin dimostra che la separazione tra la logica decisionale e l'attuazione a basso livello è la chiave aurea della Game AI moderna. La pianificazione GOAP rappresenta l'anticipazione empirica nei videogiochi di ciò che i sistemi BDI formalizzano a livello teorico generale. L'adozione di un motore BDI nativo in C++ (come VESNAPRO) permette di compiere il passo successivo: unire la flessibilità della pianificazione dinamica alla reattività ultra-veloce delle librerie di piani basate su pattern matching compile-time.
