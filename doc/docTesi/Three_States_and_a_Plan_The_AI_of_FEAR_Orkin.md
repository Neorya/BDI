# Three States and a Plan: The AI of F.E.A.R.

**Autore:** Jeff Orkin (Lead AI Engineer presso Monolith Productions)  
**Anno:** 2006  
**Atti di Conferenza:** *Proceedings of the Game Developers Conference (GDC 2006)*, San Jose, California  
**File Associato:** `Three_States_and_a_Plan_The_AI_of_FEAR_Orkin.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 2005, lo studio Monolith Productions pubblica lo sparatutto in prima persona *F.E.A.R.*, universalmente acclamato dalla critica e dalla stampa specializzata come una pietra miliare storica per l'eccezionale intelligenza artificiale dei soldati cloni nemici. I giocatori restano sbalorditi da nemici che si coordinano vocalmente via radio, eseguono manovre di aggiramento a tenaglia, si ritirano sotto copertura e ribaltano tavoli per creare barricate. Alla GDC 2006, Jeff Orkin svela il segreto dell'architettura: lungi dall'essere una mostruosa macchina a stati infinita, l'intero sistema era governato da **soli tre stati di alto livello** combinati con un pianificatore automatico ad azioni guidate da obiettivi (**Goal-Oriented Action Planning**, GOAP).

---

## 2. Struttura e Analisi Dettagliata per Sezioni della Presentazione

### Sezione 1: The AI Problem in F.E.A.R.
- **Le Aspettative di Gameplay:** Creare nemici che non si limitino a sparare a vista, ma si comportino come un'unità di forze speciali addestrata.
- **Il Fallimento delle FSM Tradizionali:** Durante lo sviluppo dei titoli precedenti (*No One Lives Forever 2*), Monolith aveva costruito FSM con centinaia di stati. Il risultato era un codice ingarbugliato, impossibile da mantenere, dove ogni minima modifica a uno stato rompeva decine di transizioni in altri comportamenti.

### Sezione 2: The Three States Architecture
Orkin compie una semplificazione radicale: riduce la macchina a stati finiti a soli **3 stati primitivi universali**:
1. **`Goto` (Movimento nello Spazio):** Esegue il pathfinding e sposta il bot verso la posizione di destinazione richiesta dal piano;
2. **`Animate` (Esecuzione Azione):** Riproduce l'animazione fisica e l'effetto di gameplay (sparare, lanciare una granata, ricaricare, scavalcare una ringhiera);
3. **`UseSmartObject` (Interazione con l'Ambiente):** Manipola un oggetto contestuale dotato di intelligenza nella mappa (ribaltare un tavolo, spegnere la luce, aprire una porta).
Tutti i comportamenti complessi dell'NPC sono semplicemente sequenze composte di questi tre stati atomici calcolate da un pianificatore.

### Sezione 3: Goal-Oriented Action Planning (GOAP)
Orkin formalizza l'architettura GOAP, ispirata al pianificatore STRIPS della robotica accademica:
- **World State (Stato del Mondo):** Un vettore compatto di coppie chiave-valore booleane o intere (es. `TargetIsDead = false`, `InCover = false`, `WeaponLoaded = true`, `ArmedWithWeapon = true`).
- **Goal Pool (Insieme degli Obiettivi):** Gli scopi che l'NPC vuole raggiungere, con priorità dinamiche (es. `KillEnemy`, `Survive`, `DodgeDamage`).
- **Action Pool (Libreria delle Azioni):** Ogni azione autonoma specifica:
  - *Preconditions (Precondizioni):* Lo stato del mondo richiesto per eseguirla;
  - *Effects (Effetti):* Come l'azione modifica lo stato del mondo;
  - *Cost (Costo):* Il costo computazionale o tattico dell'azione.
- **Pianificazione tramite Ricerca A\* a Ritroso:**
  Quando l'agente seleziona un obiettivo (es. `TargetIsDead = true`), il motore esegue una ricerca A* a ritroso a partire dallo stato di obiettivo desiderato fino allo stato corrente del mondo, trovando la sequenza di azioni a costo totale minimo che soddisfa tutte le precondizioni.

### Sezione 4: Dynamic Vocalization and Squad Coordination
- **La Comunicazione Tattica Dinamica:** Uno degli elementi più geniali dell'AI di *F.E.A.R.*: i nemici non recitano dialoghi hard-coded. Quando il pianificatore genera un piano di aggiramento per un soldato, il sistema emette un evento vocale associato al piano (es. *"Flanking around the back!"*). Gli altri soldati ascoltano l'evento e scelgono piani compatibili di copertura (*"Covering you!"*), creando nel giocatore l'illusione realistica di una mente collettiva brillante.

### Sezione 5: Results and Lessons Learned
- **Vantaggi di GOAP:** Separazione totale tra cosa l'agente vuole ottenere (Goal) e come lo ottiene (Azioni). Aggiungere una nuova azione (es. ribaltare tavoli) non richiede di modificare alcuna riga di codice esistente: il pianificatore A* la integrerà automaticamente nei piani futuri se conveniente.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **GOAP vs. BDI: Il Confronto del Capitolo 3:**
   La tesi analizza l'opera di Orkin nel Capitolo 3 (`TEXsi/related.tex:83`): sia GOAP che BDI decoupling la deliberazione dalle azioni. Tuttavia, la ricerca A* di GOAP ha complessità combinatoria nel caso pessimo sull'intero spazio degli stati; al contrario, il modello BDI seleziona piani gerarchici mediante unificazione logica $O(\alpha(N))$, risultando infinitamente più scalabile e deterministico per decine di agenti concorrenti a 60 FPS.
2. **Smart Objects e Comunicazione Tattica in Godot 4:**
   I concetti di Smart Objects e comunicazione tattica decentralizzata di Orkin sono stati presi a modello nello scenario dimostrativo di *VESNAPRO C++* in Godot 4 per coordinare bot tattici che comunicano via messaggi FIPA-ACL e manipolano nodi della scena fisica.
