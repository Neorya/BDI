# Behavior Trees in Robotics and AI: An Introduction

**Autori:** Michele Colledanchise e Petter Ögren  
**Anno:** 2018  
**Editore:** CRC Press (Taylor & Francis Group), Boca Raton, Florida  
**ISBN:** 978-1-138-59373-2  
**File Associato:** `Behavior_Trees_in_Robotics_and_AI_Colledanchise_Ogren.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Originariamente inventati nell'industria dei videogiochi (da Damian Isla durante lo sviluppo di *Halo 2* per Bungie nel 2004) per superare i limiti di modularità delle macchine a stati finiti (FSM), i **Behavior Trees (BT)** sono rapidamente divenuti lo standard de facto industriale per la progettazione dell'IA nei videogiochi commerciali (nativamente integrati in Unreal Engine e Unity) e nella robotica autonoma. Michele Colledanchise e Petter Ögren (KTH Royal Institute of Technology) offrono il primo trattato matematicamente rigoroso e unificato sui Behavior Trees, formalizzandone la semantica operazionale come sistemi di controllo a tempo discreto ed esaminandone le proprietà formali di modularità, reattività e sicurezza.

---

## 2. Struttura e Analisi Dettagliata per Capitoli del Libro

### Chapter 1: Introduction and History
- **Dalle FSM ai Behavior Trees:** Perché l'industria dei giochi ha abbandonato le FSM: l'impossibilità di comporre gerarchie di stati senza creare dipendenze circolari (*state transition spaghetti*).
- **L'Idea Guida dei BT:** Separare il flusso di controllo logico dall'esecuzione delle azioni fisiche, rendendo ogni sotto-albero una scatola nera autosufficiente riutilizzabile.

### Chapter 2: Classical Control Architectures (FSM vs. BT)
- Analisi formale delle macchine a stati finiti (FSM), HFSM, e architetture di sussunzione.
- Dimostrazione matematica di come la complessità del grafo degli archi nelle FSM cresca quadraticamente rispetto al numero di stati ($O(N^2)$), mentre nei Behavior Trees la complessità cresce linearmente con il numero di nodi ($O(N)$).

### Chapter 3: Formal Definition of Behavior Trees
Gli autori formalizzano rigorosamente la sintassi e la semantica dei BT:
- **Il Segnale di Tick:** Un segnale periodico propagato dalla radice verso le foglie a una frequenza fissa (es. 20–60 Hz).
- **I Tre Stati di Ritorno Standard:**
  - `SUCCESS`: L'obiettivo o l'azione è stata completata con successo;
  - `FAILURE`: L'azione o la condizione è fallita;
  - `RUNNING`: L'azione è in corso e richiede ulteriori tick per completarsi.
- **Control Flow Nodes (Nodi di Controllo Interni):**
  1. **Fallback / Selector ($?$):** Esegue i figli in ordine; ritorna `SUCCESS` al primo figlio che ha successo; ritorna `RUNNING` se un figlio è in esecuzione; ritorna `FAILURE` solo se tutti falliscono (implementa scelte alternative e fallback difensivi).
  2. **Sequence ($\to$):** Esegue i figli in ordine; ritorna `FAILURE` al primo figlio che fallisce; ritorna `RUNNING` se un figlio è in esecuzione; ritorna `SUCCESS` solo se tutti hanno successo (implementa sequenze di compiti dipendenti).
  3. **Parallel ($\rightrightarrows$):** Esegue tutti i figli concorrentemente, con soglie di successo $M$ su $N$.
- **Execution Nodes (Foglie):**
  - *Condition Nodes:* Verificano una proposizione (ritornano solo `SUCCESS` o `FAILURE` istantaneamente);
  - *Action Nodes:* Manipolano l'ambiente (possono ritornare `RUNNING`).
- **Decorator Nodes:** Nodi unari che modificano il codice di ritorno del figlio (es. `Inverter`, `Retry`, `ForceSuccess`).

### Chapter 4: Formal Properties of Behavior Trees
- **Teorema di Equivalenza:** Gli autori dimostrano che qualsiasi FSM può essere tradotta in un BT equivalente, ma con proprietà di componibilità e modularità nettamente superiori.
- **Stabilità e Reattività:** Analisi di come i BT gestiscano interruzioni reattive ad ogni tick valutando costantemente i sotto-alberi prioritari a sinistra.

### Chapter 5: Design Principles and The "Tree Bloat" Problem
- Gli autori analizzano le buone pratiche di progettazione e ammettono il limite strutturale principale dei BT:
  - **Il Problema del Tree Bloat:** Quando un agente deve gestire decine di condizioni di interruzione dinamica, eccezioni e cambi di piano, i rami dell'albero si moltiplicano a dismisura;
  - La manutenzione visiva di alberi con centinaia di nodi Decorator e Selector nidificati diventa difficile da debuggare e priva di una memoria dichiarativa esplicita.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Confronto Cardine della Tesi:**
   I Behavior Trees rappresentano la tecnologia con cui *VESNAPRO C++* si confronta direttamente nel Capitolo 3 (`TEXsi/related.tex:44`). La tesi mette in risalto che, mentre i BT eccellono nell'esecuzione di compiti reattivi a breve termine, diventano caotici e rigonfi (*bloated*) per la pianificazione a lungo termine.
2. **BDI come Livello Superiore ai BT:**
   *VESNAPRO C++* dimostra come il modello BDI risolva il problema del Tree Bloat: la deliberazione BDI seleziona ad alto livello i piani tramite unificazione logica pura, lasciando la memoria dichiarativa nella base di credenze anziché sparpagliata nei nodi dell'albero.
