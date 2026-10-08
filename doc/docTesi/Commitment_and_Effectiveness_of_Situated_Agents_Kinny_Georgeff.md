# Commitment and Effectiveness of Situated Agents

**Autori:** David Kinny e Michael Georgeff  
**Anno:** 1991  
**Atti di Conferenza:** *Proceedings of the 12th International Joint Conference on Artificial Intelligence (IJCAI-91)*, pp. 82–88, Sydney, Australia, Morgan Kaufmann Publishers  
**File Associato:** `Commitment_and_Effectiveness_of_Situated_Agents_Kinny_Georgeff.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 1991, David Kinny e Michael Georgeff (Australian Artificial Intelligence Institute) pubblicano su IJCAI uno dei primi e più influenti studi sperimentali quantitativi nella storia dell'IA per agenti situati. Gli autori affrontano una questione fondamentale sollevata dalla filosofia dell'azione di Bratman: **qual è il grado ottimale di impegno (commitment) che un agente a risorse limitate deve mantenere verso i propri piani in un ambiente dinamico?** Attraverso rigorosi esperimenti empirici condotti nell'ambiente simulato *Tileworld*, il paper dimostra che non esiste una strategia di impegno universalmente superiore, ma che l'efficacia dipende in modo critico dal rapporto tra la velocità di mutamento del mondo e la velocità computazionale dell'agente.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction and Problem Statement
- Il dilemma della razionalità pratica: un agente situato in un mondo dinamico deve decidere quando riconsiderare i propri piani.
- Se è troppo fedele ai propri piani, rischia di persistere in azioni inutili dopo che l'ambiente è cambiato (*eccesso di stabilità*);
- Se riconsidera continuamente i propri piani, spreca la maggior parte del proprio tempo in deliberazione computazionale anziché agire (*eccesso di reattività*).

### Sezione 2: The Architectural Model and Commitment Strategies
Kinny e Georgeff formalizzano l'architettura dell'agente (basata su PRS) e definiscono due strategie polari di commitment:
1. **Bold Agents (Agenti Audaci):**
   - Hanno un forte impegno verso le proprie intenzioni;
   - Non riconsiderano mai le proprie intenzioni durante l'esecuzione del piano: rivalutano le opzioni solo al completamento del piano o al suo totale fallimento;
   - **Vantaggio:** Riducono al minimo il tempo computazionale speso in deliberazione;
   - **Svantaggio:** Rischiano di sprecare energia eseguendo azioni obsolete.
2. **Cautious Agents (Agenti Cauti):**
   - Hanno un impegno debole verso i piani;
   - Riconsiderano costantemente le proprie intenzioni ad ogni singolo passo del ciclo decisionale, verificando se il piano corrente è ancora l'opzione migliore;
   - **Vantaggio:** Massima reattività alle opportunità o minacce ambientali;
   - **Svantaggio:** Enorme sovraccarico computazionale di deliberazione (*deliberation overhead*).

### Sezione 3: The Experimental Framework (The Tileworld Domain)
- **L'Ambiente Tileworld:** Una griglia bidimensionale dinamica in cui compaiono buche (*holes*), ostacoli e piastrelle (*tiles*). L'agente ottiene punti spingendo le piastrelle nelle buche prima che queste scompaiano.
- **I Parametri Sperimentali Controllati:**
  - $\gamma$ (World Dynamism / Tasso di Mutamento Ambientale): La frequenza con cui compaiono e scompaiono buche e piastrelle rispetto alla velocità di clock dell'agente;
  - Costo computazionale della deliberazione rispetto al costo dell'azione fisica;
  - Efficacia dell'agente: Misurata come il punteggio accumulato per unità di tempo.

### Sezione 4: Experimental Results and Critical Analysis
Gli autori presentano i grafici dei risultati sperimentali e ne traggono conclusioni matematiche fondamentali:
- **In Ambienti a Basso Mutamento (Basso $\gamma$):** Gli agenti **Bold** dominano nettamente gli agenti Cautious in termini di efficacia: il risparmio di tempo derivante dal non riconsiderare i piani permette di compiere molte più azioni fisiche utili.
- **In Ambienti ad Alto Mutamento (Alto $\gamma$):** L'efficacia degli agenti Bold degrada rapidamente perché troppi piani diventano obsoleti prima di essere completati. Gli agenti **Cautious** diventano necessari, ma solo fino a quando il costo della deliberazione non supera il beneficio della reattività.
- **La Scoperta Cruciale:** Se il costo computazionale della deliberazione è elevato, gli agenti Cautious falliscono catastroficamente anche in mondi iper-dinamici, perché il tempo speso a riconsiderare paralizza l'agente.

### Sezione 5: Conclusions and Implications for Design
- L'impegno verso i piani non è solo una proprietà psicologica, ma un meccanismo computazionale indispensabile per risparmiare risorse;
- Gli agenti devono poter regolare dinamicamente il proprio grado di audacia in base al dinamismo percepito dell'ambiente.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Scelta Architetturale in VESNAPRO C++:**
   Nei videogiochi 3D a 60 FPS, l'ambiente è iper-dinamico. Se i nostri NPC BDI rivalutassero l'intero grafo di piani e l'unificazione ad ogni singolo frame, il *deliberation overhead* distruggerebbe il frame rate. *VESNAPRO* adotta una strategia ibrida ottimizzata:
   - È un agente **Bold** durante l'avanzamento sequenziale dei passi imperativi interni del piano (esecuzione a zero costo);
   - Diventa reattivamente **Cautious** solo al verificarsi di segnali di interruzione hardware/fisica di Godot 4 (`Area3D`, sensori di pericolo).
2. **Abbattimento del Costo di Deliberazione:**
   Compilando i piani Ahead-of-Time in C++, il costo di rivalutazione del contesto si riduce da millisecondi a frazioni di microsecondo, permettendo di ottenere i benefici di reattività degli agenti cauti senza pagarne il tradizionale prezzo computazionale scoperto da Kinny e Georgeff.
