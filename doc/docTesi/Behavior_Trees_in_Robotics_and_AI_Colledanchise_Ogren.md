# Behavior Trees in Robotics and AI: An Introduction

**Autori:** Michele Colledanchise e Petter Ögren  
**Anno:** 2018  
**Editore:** CRC Press (Taylor & Francis Group)  
**ISBN:** 978-1-138-59373-2  
**File Associato:** `Behavior_Trees_in_Robotics_and_AI_Colledanchise_Ogren.pdf`

---

## 1. Obiettivo e Tesi Principale
Questo libro è il testo formale di riferimento per la teoria e l'applicazione dei **Behavior Trees (BT)** nella robotica autonoma e nei videogiochi. Gli autori formalizzano la sintassi e la semantica dei BT come sistemi dinamici guidati da segnali di *tick* periodici, dimostrando la loro equivalenza funzionale e i loro vantaggi di modularità e riutilizzabilità rispetto alle macchine a stati finiti (FSM).

---

## 2. Architettura e Concetti Chiave

### 2.1 Tipologie di Nodi e Codici di Ritorno
Ogni nodo in un Behavior Tree riceve periodicamente un segnale di `Tick()` dal nodo padre e restituisce uno dei tre stati standard:
- `SUCCESS`: L'azione o la condizione è stata soddisfatta con successo.
- `FAILURE`: L'azione o la condizione è fallita.
- `RUNNING`: L'operazione è in corso e richiederà ulteriori tick per completarsi.

### 2.2 Categorie di Nodi
1. **Control Flow Nodes:**
   - **Sequence ($	o$):** Esegue i figli in ordine; ritorna `FAILURE` al primo fallimento, `RUNNING` se un figlio è in esecuzione, `SUCCESS` solo se tutti hanno successo.
   - **Fallback / Selector ($?$):** Esegue i figli in ordine; ritorna `SUCCESS` al primo successo, `RUNNING` se un figlio è in esecuzione, `FAILURE` solo se tutti falliscono.
   - **Parallel ($ightrightarrows$):** Esegue tutti i figli concorrentemente con politiche di successo basate su soglie ($M$ out of $N$).
2. **Execution Nodes (Leaves):**
   - **Condition Nodes:** Interrogano lo stato (non ritornano mai `RUNNING`, solo `SUCCESS` o `FAILURE`).
   - **Action Nodes:** Interagiscono con l'ambiente e gli attuatori fisici.
3. **Decorator Nodes:** Nodi a figlio singolo che modificano il flusso (es. `Inverter`, `RetryUntilSuccessful`, `Timeout`).

### 2.3 Vantaggi e Limiti Formali
- **Modularità:** Alta componibilità e facilità di riuso dei sotto-alberi.
- **Limiti nei Contesti Dinamici:** Assenza di una base dichiarativa unificata di credenze e ragionamento simbolico; difficoltà nella gestione della memoria condivisa (solitamente delegata a *Blackboard* non tipizzate); problema del *Tree Bloat* quando si moltiplicano le condizioni di interruzione reattiva.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Benchmark Comparativo:** I Behavior Trees rappresentano lo standard industriale con cui la tesi confronta *VESNAPRO C++* sia in termini di espressività decisionale sia di sovraccarico di memoria.
2. **Complementarità Architetturale:** La tesi dimostra come il modello BDI possa sostituire o orchestrare a livello gerarchico superiore i Behavior Trees, lasciando ai BT l'esecuzione di comportamenti motori a breve termine e al BDI la deliberazione logico-simbolica a lungo termine.
