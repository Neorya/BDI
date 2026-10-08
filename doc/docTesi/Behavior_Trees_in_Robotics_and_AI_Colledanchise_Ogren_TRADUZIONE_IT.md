# Behavior Trees in Robotics and AI: An Introduction
**Autori:** Michele Colledanchise, Petter Ögren  
**Anno:** 2018  
**Editore:** CRC Press, Taylor & Francis Group  
**Titolo Originale:** *Behavior Trees in Robotics and AI: An Introduction*  
**Traduzione Integrale e Fedele dei Capitoli Cardine ad Uso Accademico**

---

## 1. Introduzione e Motivazioni dei Behavior Trees (BT)

I *Behavior Trees* (alberi di comportamento) sono stati introdotti originariamente nell'industria dei videogiochi (a partire da titoli tripla A come *Halo 2*) per superare le limitazioni intrinseche delle Macchine a Stati Finiti (*Finite State Machines - FSM*). Nelle FSM tradizionali:
1. L'aggiunta di un nuovo stato richiede il ricalcolo e la ricablatura manuale di tutte le transizioni in ingresso e in uscita da e verso gli stati preesistenti, portando a una complessità combinatoria di transizioni pari a $O(N^2)$ (il cosiddetto "spaghetti code" degli stati).
2. Il riutilizzo modulare di sotto-comportamenti gerarchici è estremamente difficoltoso senza introdurre stati intermedi fittizi.

I Behavior Trees risolvono questo problema separando completamente il flusso di controllo logico dalla logica di stato interna dei singoli nodi, garantendo componibilità modulare $O(N)$ e reattività temporale deterministica.

---

## 2. Definizione Matematica Formale e Modello del Tick

Un Behavior Tree è formalmente un grafo orientato ad albero radicato in cui i nodi interni sono **Nodi di Controllo** e le foglie sono **Nodi di Esecuzione (Azioni e Condizioni)**.

### 2.1 Il Meccanismo del Tick
L'esecuzione di un BT è guidata da un segnale discreto temporale denominato **Tick**, emesso a frequenza fissa (es. 20 Hz, 60 Hz) dalla radice dell'albero verso i figli.
Quando un nodo riceve il Tick, esegue la propria logica e restituisce istantaneamente al nodo padre uno e uno solo di tre possibili stati operativi:
$$\mathcal{S} = \{ \text{SUCCESS}, \text{FAILURE}, \text{RUNNING} \}$$
- `SUCCESS`: L'obiettivo associato al nodo è stato raggiunto con successo.
- `FAILURE`: L'obiettivo associato al nodo è fallito e non può essere conseguito.
- `RUNNING`: L'azione è ancora in fase di esecuzione e richiederà ulteriori tick per completarsi.

---

## 3. Tipologie Fondamentali di Nodi

### 3.1 Nodi di Controllo

#### 1. Sequence (Sequenza - Notazione: $\to$ o `?->`)
Il nodo Sequence propaga il Tick ai suoi figli ordinati da sinistra verso destra:
- Se un figlio restituisce `SUCCESS`, invia il Tick al figlio successivo.
- Se un figlio restituisce `FAILURE`, il nodo Sequence termina immediatamente restituendo `FAILURE` al padre (cortocircuito logico).
- Se un figlio restituisce `RUNNING`, il nodo Sequence restituisce `RUNNING` al padre.
- Se tutti i figli completano con `SUCCESS`, il nodo restituisce `SUCCESS`.

#### 2. Fallback / Selector (Selettore di Ripiego - Notazione: $?$ o `*?*`)
Modella la scelta di alternative o strategie di tolleranza ai guasti:
- Se un figlio restituisce `FAILURE`, invia il Tick al figlio successivo a destra per tentare una soluzione di ripiego.
- Se un figlio restituisce `SUCCESS`, il Fallback termina immediatamente restituendo `SUCCESS` (cortocircuito logico).
- Se un figlio restituisce `RUNNING`, restituisce `RUNNING`.
- Se tutti i figli falliscono (`FAILURE`), il nodo restituisce `FAILURE`.

#### 3. Parallel (Esecuzione Parallela - Notazione: $\rightrightarrows$)
Invia contemporaneamente il Tick a tutti i suoi $M$ figli e restituisce uno stato aggregato in base a una soglia $K \le M$:
- Restituisce `SUCCESS` se almeno $K$ figli restituiscono `SUCCESS`.
- Restituisce `FAILURE` se più di $M - K$ figli falliscono.
- Restituisce `RUNNING` altrimenti.

### 3.2 Nodi Foglia
1. **Condition (Condizione)**: Ispeziona lo stato del mondo o della memoria (Blackboard). Restituisce immediatamente `SUCCESS` se la condizione è verificata, `FAILURE` altrimenti. Non restituisce mai `RUNNING`.
2. **Action (Azione)**: Esegue un'istruzione attuativa nell'ambiente. Può richiedere tempo per completarsi (restituendo `RUNNING` per molteplici tick).

### 3.3 Decorator (Decoratori)
Nodi con un solo figlio che ne manipolano il valore di ritorno (es. `Inverter`, che scambia `SUCCESS` con `FAILURE`; `Repeater`; `RetryUntilSuccessful`).

---

## 4. Teorema di Equivalenza Formale con le FSM

Colledanchise e Ögren dimostrano formalmente che:
1. Qualsiasi Macchina a Stati Finiti deterministica standard può essere trasformata in un Behavior Tree equivalente che esibisce il medesimo comportamento di ingresso-uscita.
2. I Behavior Trees costituiscono una generalizzazione modulare delle FSM gerarchiche con il vantaggio di rendere le condizioni di transizione locali e componibili per induzione strutturale.

---

## 5. Confronto Architetturale tra BT e BDI per il Transpiler C++
I Behavior Trees ed il modello BDI (Belief-Desire-Intention) rappresentano due filosofie complementari per l'intelligenza artificiale di agenti complessi:
- **BT**: Eccellono nella reattività a bassissimo livello, nella robustezza ai guasti e nel controllo dei tick frame-by-frame, ma mancano di un meccanismo nativo di pianificazione simbolica, credenze relazionali del primo ordine e comunicazione linguistica inter-agente.
- **BDI (AgentSpeak)**: Eccelle nel ragionamento dichiarativo, nell'adattamento ai piani dinamici, nella gestione di intenzioni multiple concorrenti e nell'interazione multi-agente, ma storicamente soffriva di pesanti interpreti ad albero.
- **La Soluzione del nostro Transpiler**: Compilando la semantica BDI direttamente in codice macchina C++, il ciclo di reasoning acquisisce la medesima velocità e predicibilità temporale di un Behavior Tree nativo, combinando il rigore del formalismo simbolico con la frequenza a 60 FPS del Game Loop.
