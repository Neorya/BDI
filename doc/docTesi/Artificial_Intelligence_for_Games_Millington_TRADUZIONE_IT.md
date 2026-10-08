# Intelligenza Artificiale per i Videogiochi
## Traduzione Accademica ed Estesa dei Capitoli Chiave in Lingua Italiana

**Titolo Originale:** *Artificial Intelligence for Games* (Third Edition)  
**Autori:** Ian Millington e John Funge  
**Pubblicazione:** *CRC Press*, Taylor & Francis Group, Boca Raton, FL, USA, 2019.  
**ISBN:** 978-1-138-48397-2  

---

### Abstract dell'Opera
Nei moderni videogiochi, l'Intelligenza Artificiale (Game AI) non persegue necessariamente la simulazione cognitiva perfetta o l'ottimizzazione ideale della teoria dei giochi accademica, ma ha lo scopo primario di creare l'illusione convincente di intelligenza, garantendo divertimento per il giocatore umano, reattività in tempo reale e rispetto inflessibile dei vincoli hardware della CPU. Questa trattazione traduce ed espone approfonditamente i capitoli e le sezioni fondamentali dell'opera citati nella tesi di laurea: l'architettura a livelli della Game AI e il frame budget temporale (Capitoli 1 e 2), la matematica dei comportamenti di movimento reattivo (*Steering Behaviors*) (Capitolo 3), le macchine a stati finiti (FSM) e il collasso combinatorio delle transizioni (Capitolo 5), i Behavior Trees (BT) con la semantica formale del Tick e la pianificazione regressiva orientata agli obiettivi (*Goal-Oriented Action Planning* - GOAP) (Capitolo 6).

---

### Capitolo 1 e 2: Architettura della Game AI e il Vincolo del Frame Budget

#### 1.1 La Natura della Game AI rispetto all'IA Accademica
Ian Millington definisce preliminarmente la differenza epistemologica tra l'Intelligenza Artificiale accademica classica e la Game AI applicata nell'industria dei videogiochi:
- L'IA accademica tradizionale cerca prevalentemente la soluzione **ottima** o la correttezza logico-deduttiva assoluta (ad esempio nel gioco degli scacchi, nella dimostrazione di teoremi o nella pianificazione robotica non vincolata nel tempo).
- La Game AI persegue invece la **plausibilità percettiva** (*believability*), la **stabilità del framerate** e la **trattabilità computazionale deterministica**. Un personaggio non giocante (NPC) che calcolasse il piano ideale spendendo 200 millisecondi di tempo della CPU provocherebbe un blocco visivo intollerabile (*frame drop* o *stuttering*) che distruggerebbe l'esperienza interattiva dell'utente.

#### 1.2 La Struttura Architetturale a Tre Livelli
La Game AI è universalmente strutturata su tre strati funzionali gerarchici:
1. **Livello di Movimento (Movement / Steering Layer):**
   - Si occupa di tradurre le decisioni logiche in forze fisiche, velocità e traiettorie geometriche nello spazio tridimensionale (inseguire un bersaglio, evitare ostacoli, mantenere la coesione di gruppo).
   - È lo strato più vicino alla fisica e al motore di simulazione, eseguito a ogni singolo fotogramma (60 Hz).
2. **Livello Decisionale (Decision Making Layer):**
   - Seleziona *cosa* il personaggio deve fare in ogni momento (ad esempio: attaccare, fuggire verso una copertura, perlustrare un corridoio, ricaricare l'arma).
   - Utilizza modelli quali Macchine a Stati Finiti (FSM), Behavior Trees, GOAP o architetture BDI.
   - Può essere eseguito a frequenza ridotta (ad esempio ogni 5 o 10 frame, oppure ripartito a fette temporali - *time-slicing*).
3. **Livello Tattico e Strategico (Tactical / Strategic Layer):**
   - Esegue analisi spaziali globali del campo di battaglia (identificazione di posizioni di vantaggio tattico su NavMesh, mappe di influenza, coordinamento di squadra multi-agente).

#### 1.3 Il Vincolo Invalicabile del Frame Budget
Per garantire un rendering fluido a **60 FPS** (standard contemporaneo per videogiochi e simulazioni interattive), ciascun frame dispone tassativamente di:
$$\Delta t_{\text{frame}} = \frac{1000 \text{ ms}}{60} \approx 16.66 \text{ millisecondi}$$
All'interno di questo intervallo temporale, la CPU deve ripartire le risorse di calcolo tra tutti i sottosistemi:
- Aggiornamento della fisica e collisioni: $\approx 3 - 4 \text{ ms}$
- Gestione delle animazioni e scheletri: $\approx 2 - 3 \text{ ms}$
- Preparazione dei comandi di rendering (draw calls): $\approx 4 - 6 \text{ ms}$
- Gestione dell'audio e dello streaming di asset: $\approx 1 - 2 \text{ ms}$
- Elaborazione dell'Input e logica di gioco generale: $\approx 1 - 2 \text{ ms}$

Ne consegue che il **budget computazionale residuo per l'Intelligenza Artificiale** di tutti gli NPC della scena è rigidamente limitato a:
$$\Delta t_{\text{AI}} \in [1.0, 2.5] \text{ millisecondi per frame}$$
Se una scena contiene 50 NPC autonomi contemporanei, ciascun agente dispone in media di una frazione temporale microscopica:
$$\Delta t_{\text{NPC}} = \frac{2.0 \text{ ms}}{50} = 0.04 \text{ ms} = 40 \text{ microsecondi per agente}$$
Questo vincolo hardware rende tassativa l'adozione di linguaggi compilati nativi (C++), strutture dati orientate ai dati (Data-Oriented Design) ed eliminazione assoluta di allocazioni dinamiche o interpretazioni logiche lente nel runtime.

---

### Capitolo 3: Comportamenti di Movimento Reattivo (Steering Behaviors)

#### 3.1 Movimento Cinematico vs. Dinamico
Millington distingue due modelli fisici di attuazione:
- **Movimento Cinematico (Kinematic Movement):** Modifica istantaneamente la velocità del personaggio senza considerare l'inerzia o la massa:
  $$\vec{p}_{t+1} = \vec{p}_t + \vec{v} \cdot \Delta t$$
  Sebbene computazionalmente banale, produce traiettorie a scatti irrealistiche con accelerazioni infinite agli angoli.
- **Movimento Dinamico (Dynamic Steering):** Calcola **accelerazioni lineari e angolari** generate da forze di sterzata (forze di Reynolds). La velocità viene integrata numericamente nel tempo:
  $$\vec{v}_{t+1} = \vec{v}_t + \vec{a} \cdot \Delta t$$
  $$\vec{p}_{t+1} = \vec{p}_t + \vec{v}_{t+1} \cdot \Delta t$$

#### 3.2 Formule Matematiche dei Principali Steering Behaviors

##### 1. Inseguimento Diretto (Seek)
Dati la posizione corrente del personaggio $\vec{p}$, la posizione del bersaglio $\vec{p}_{\text{target}}$ e la velocità massima consentita $v_{\text{max}}$:
1. Calcolo del vettore direzione desiderata:
   $$\vec{d} = \vec{p}_{\text{target}} - \vec{p}$$
2. Normalizzazione e scalatura alla velocità massima:
   $$\vec{v}_{\text{desired}} = \frac{\vec{d}}{\|\vec{d}\|} \cdot v_{\text{max}}$$
3. Calcolo dell'accelerazione di sterzata applicata alla massa del personaggio:
   $$\vec{a}_{\text{steer}} = \frac{\vec{v}_{\text{desired}} - \vec{v}}{t_{\text{target}}}$$
   limitata superiormente da $\|\vec{a}_{\text{steer}}\| \le a_{\text{max}}$.

##### 2. Fuga Reattiva (Flee)
Inverte esattamente la direzione del vettore di inseguimento per fuggire dal pericolo:
$$\vec{v}_{\text{desired}} = -\frac{\vec{p}_{\text{target}} - \vec{p}}{\|\vec{p}_{\text{target}} - \vec{p}\|} \cdot v_{\text{max}}$$

##### 3. Arrivo Smorzato (Arrive)
L'algoritmo Seek classico genera fastidiose oscillazioni quando il personaggio raggiunge il bersaglio, poiché continua a tentare di muoversi a $v_{\text{max}}$ mancando il punto esatto. Il comportamento *Arrive* introduce una zona di decelerazione circolare definita dal raggio di rallentamento $r_{\text{slow}}$ e dal raggio di arresto $r_{\text{target}}$:
- Sia $d = \|\vec{p}_{\text{target}} - \vec{p}\|$ la distanza corrente:
  $$v_{\text{desired\_speed}} = \begin{cases}
  0 & \text{se } d < r_{\text{target}} \\
  v_{\text{max}} \cdot \left( \frac{d}{r_{\text{slow}}} \right) & \text{se } r_{\text{target}} \le d \le r_{\text{slow}} \\
  v_{\text{max}} & \text{se } d > r_{\text{slow}}
  \end{cases}$$
- La velocità desiderata è:
  $$\vec{v}_{\text{desired}} = \frac{\vec{p}_{\text{target}} - \vec{p}}{d} \cdot v_{\text{desired\_speed}}$$
Questo garantisce un arresto vellutato e cinematicamente perfetto senza sovra-elongazione (*overshoot*).

##### 4. Inseguimento Predittivo (Pursuit) ed Evasione (Evade)
Se il bersaglio è in movimento con velocità $\vec{v}_{\text{target}}$, l'agente non insegue la posizione attuale, ma prevede la posizione futura $\vec{p}_{\text{future}}$:
1. Tempo di predizione stimato:
   $$T = \frac{\|\vec{p}_{\text{target}} - \vec{p}\|}{v_{\text{max}}}$$
   (limitato da una soglia massima $T \le T_{\text{max}}$).
2. Posizione stimata del punto di intercettazione:
   $$\vec{p}_{\text{future}} = \vec{p}_{\text{target}} + \vec{v}_{\text{target}} \cdot T$$
3. Applicazione del Seek verso $\vec{p}_{\text{future}}$.

##### 5. Evitamento degli Ostacoli (Obstacle Avoidance)
Il personaggio proietta uno o più raggi di rilevamento (*raycasts* o baffi geometrici) lungo il vettore di velocità corrente:
- Se un raggio interseca un collider geometrico a distanza $d_{\text{collision}}$, viene calcolata la normale alla superficie $\vec{n}$.
- Viene applicata una forza repulsiva perpendicolare:
  $$\vec{a}_{\text{avoid}} = \vec{n} \cdot a_{\text{max}} \cdot \left( 1 - \frac{d_{\text{collision}}}{L_{\text{ray}}} \right)$$

---

### Capitolo 5: Processo Decisionale: Macchine a Stati Finiti (FSM)

#### 5.1 Anatomia di una Macchina a Stati Finiti
Una Macchina a Stati Finiti classica per un NPC è una tupla:
$$\langle S, s_0, T, \Sigma, A \rangle$$
dove $S$ è l'insieme finito degli stati interni, $s_0$ è lo stato iniziale, $T: S \times \Sigma \to S$ è la funzione di transizione deterministica in risposta a eventi $\Sigma$, e $A$ sono le azioni associate agli stati.
In un'architettura completa, ciascuno stato modella:
- **Azione di Ingresso (Entry Action):** eseguita una sola volta all'atto della transizione nello stato;
- **Azione di Aggiornamento (Update / Execute Action):** eseguita ciclicamente a ogni tick di aggiornamento;
- **Azione di Uscita (Exit Action):** eseguita una sola volta all'abbandono dello stato.

#### 5.2 L'Esplosione Combinatoria delle Transizioni ($O(N^2)$)
Millington espone con rigore la debolezza fatale delle FSM nell'industria dei videogiochi complessi:
- In una FSM in cui ogni stato può teoricamente transitare verso altri stati al mutare delle condizioni ambientali, il numero potenziale di transizioni cresce quadraticamente:
  $$|T| \approx |S| \times (|S| - 1) = O(N^2)$$
- Se un NPC di base possiede 5 stati (Patrol, Investigate, Attack, TakeCover, Flee), vi sono al massimo 20 transizioni gestibili.
- Se l'NPC deve gestire comportamenti tattici realistici con 30 stati (ricaricare, chiamare rinforzi, curarsi, aggirare, arrendersi, scappare da granate, usare armi pesanti), le transizioni superano quota 800!
- Il codice collassa nel fenomeno del "grafo a spaghetti", in cui aggiungere un nuovo stato richiede di modificare decine di funzioni preesistenti, introducendo bug subdoli e stati irraggiungibili o cicli infiniti.

#### 5.3 Macchine a Stati Finiti Gerarchiche (HFSM)
Per mitigare l'esplosione delle transizioni, vengono introdotte le **HFSM**:
- Gli stati vengono raggruppati all'interno di **Super-Stati** (es. il super-stato `Combat` racchiude `Attack`, `TakeCover` e `Reload`).
- Se si verifica un evento globale (es. `Health < 10%`), la transizione di fuga può essere agganciata all'intero super-stato `Combat`, ereditata automaticamente da tutti i sotto-stati interni.
- *Limiti:* Sebbene riduca le transizioni duplicate, l'HFSM non risolve la rigidità del flusso di controllo e non consente la composizione modulare riutilizzabile tra progetti diversi.

---

### Capitolo 6: Processo Decisionale Avanzato: Behavior Trees e GOAP

#### 6.1 Behavior Trees (BT)
Nati per superare i limiti delle FSM (adottati pionieristicamente da Bungie per *Halo 2*), i Behavior Trees modellano il processo decisionale come un albero gerarchico orientato attraversato ciclicamente da un impulso denominato **Tick**:

##### Stati di Ritorno dei Nodi:
Ogni nodo che riceve il Tick restituisce al genitore uno tra tre valori:
1. `SUCCESS`: il nodo ha completato con successo il proprio compito.
2. `FAILURE`: il nodo non è riuscito a compiere l'operazione.
3. `RUNNING`: l'operazione richiede più fotogrammi nel tempo per essere conclusa (es. una camminata o un'animazione).

##### Tassonomia dei Nodi Compositi:
- **Sequence (Sequenza):** Esegue i nodi figli da sinistra a destra. Se un figlio fallisce (`FAILURE`), la sequenza si arresta immediatamente e restituisce `FAILURE`. Restituisce `SUCCESS` solo se tutti i figli hanno avuto successo.
- **Selector / Fallback (Selettore):** Tenta le alternative da sinistra a destra. Se un figlio ha successo (`SUCCESS`), il selettore si arresta immediatamente e restituisce `SUCCESS`. Restituisce `FAILURE` solo se tutti i figli falliscono.
- **Parallel (Parallelo):** Invia il tick simultaneamente a più rami per coordinare azioni congiunte (es. camminare mentre si spara).
- **Decorators:** Nodi a singolo figlio che ne alterano l'esito (Inverter, Limiter di tentativi, Repeater, Timer di timeout).

##### Critica ai Behavior Trees: Il Problema del "Tree Bloat"
Sebbene i BT garantiscano una modularità eccezionale (*one-way control flow*), Millington evidenzia un limite strutturale intrinseco:
- Non possiedono memoria deliberativa di intenzioni né ragionamento mezzi-fini.
- Per modellare risposte flessibili a contesti ambientali mutevoli, gli sviluppatori sono costretti a duplicare enormi porzioni di sotto-alberi protetti da nodi decorator condizionali, portando all'ipertrofia dell'albero (*Tree Bloat*).

---

#### 6.2 Goal-Oriented Action Planning (GOAP)
Pionierizzato da Jeff Orkin per *F.E.A.R.* (Monolith Productions), GOAP separa completamente gli **Obiettivi** dalle **Azioni**:

##### Struttura Formale di GOAP:
1. **Stato del Mondo (World State):** Un vettore compatto di variabili di stato (tipicamente una maschera di bit o una mappa chiave-valore):
   $$\mathcal{W} = \{ \text{k}_1: v_1, \dots, \text{k}_n: v_n \}$$
2. **Obiettivi (Goals):** Una condizione desiderata su $\mathcal{W}$ (es. `TargetDead == true`). Ciascun obiettivo possiede una priorità o utilità dinamica.
3. **Azioni Atomiche (Actions):** Ciascuna azione dichiara:
   - **Precondizioni ($\text{Pre}(A)$):** condizioni che devono essere soddisfatte in $\mathcal{W}$ affinché l'azione sia eseguibile;
   - **Effetti ($\text{Eff}(A)$):** mutazioni applicate allo stato del mondo $\mathcal{W}$ al compimento dell'azione;
   - **Costo ($C(A)$):** costo numerico di esecuzione.

##### L'Algoritmo di Pianificazione A* Regressivo (Regressive Planning):
Quando l'agente adotta un obiettivo non soddisfatto dallo stato attuale del mondo:
1. Il pianificatore opera a ritroso (*backward search*) a partire dallo stato obiettivo desiderato;
2. Individua tutte le azioni i cui effetti soddisfano una o più condizioni obiettivo;
3. Per ciascuna azione candidata, le sue precondizioni non ancora vere nello stato attuale diventano nuovi sotto-obiettivi da risolvere ricorsivamente;
4. L'algoritmo di ricerca su grafi **A\*** esplora lo spazio degli stati minimizzando la funzione di costo totale:
   $$f(n) = g(n) + h(n)$$
   dove $g(n)$ è la somma dei costi delle azioni accumulate e $h(n)$ è una funzione euristica che stima il numero di condizioni residue non ancora soddisfatte rispetto allo stato reale corrente;
5. La sequenza ottima trovata viene restituita come **Piano sequenziale** da eseguire.

---

### Capitolo 12 e 13: Architetture Real-Time e Confronto con i Sistemi BDI
Millington conclude confrontando l'efficacia dei modelli deliberativi nei motori grafici contemporanei:
- Le FSM sono velocissime ma rigide;
- I Behavior Trees sono modulari ma statici e inclini al bloat;
- GOAP è flessibile e dinamico, ma la ricerca A\* a runtime consuma cicli CPU preziosi e può introdurre picchi di latenza se lo spazio degli stati cresce.

L'architettura **BDI (Belief-Desire-Intention)** compilata ed eseguita nativamente in C++ (come formalizzato nel progetto **VESNAPRO**) offre la sintesi perfetta tra questi mondi:
1. Utilizza librerie di piani modulari precompilate (eliminando la ricerca A* a runtime di GOAP);
2. Mantiene una semantica logica rigorosa su credenze e contesti dinamici (superando l'assenza di stato mentale dei Behavior Trees);
3. Esegue pattern matching compile-time ad altissima frequenza rispettando il frame budget di 1.5 millisecondi imposto dai moderni motori di gioco.
