# Warren's Abstract Machine: A Tutorial Reconstruction

**Autore:** Hassan Aït-Kaci  
**Anno:** 1991  
**Editore:** MIT Press, Cambridge, Massachusetts  
**ISBN:** 978-0-262-01123-5  
**File Associato:** `Warrens_Abstract_Machine_A_Tutorial_Reconstruction_Ait-Kaci.pdf`

---

## 1. Obiettivo e Tesi Principale
Il libro di Hassan Aït-Kaci è universalmente considerato la ricostruzione didattica ed esegetica più chiara, rigorosa e accessibile della **Warren Abstract Machine (WAM)**. Aït-Kaci guida il lettore attraverso una serie incrementale di macchine astratte (dalla Macchina 0 per l'unificazione pura fino alla Macchina 4 completa con variabili permanenti e indicizzazione), spiegando passo dopo passo la logica ingegneristica alla base di ogni singola istruzione WAM e di ogni scelta del layout di memoria.

---

## 2. Architettura e Concetti Chiave

### 2.1 Ricostruzione Incrementale delle Macchine Astratte
1. **Machine 0 (Unification of Term Trees):** Unificazione di strutture ad albero senza variabili condivise né predicati multipli.
2. **Machine 1 (Flat Structures and Registers):** Introduzione dei registri macchina $A_i$ e appiattimento delle strutture complesse tramite variabili temporanee (*Flattening*).
3. **Machine 2 (Pure Horn Clauses without Backtracking):** Gestione di predicati con corpi a clausola singola, gestione delle chiamate e ritorno (`call`, `proceed`).
4. **Machine 3 (Disjunction and Backtracking):** Introduzione dei *Choice Points* sullo stack e del *Trail* per ripristinare lo stato e dereferenziare le variabili al fallimento (`try_me_else`, `retry_me_else`, `trust_me`).
5. **Machine 4 (Permanence, Environments and Indexing):** Introduzione dei frame di ambiente (*Environments*) per variabili permanenti ($Y_i$) che sopravvivono tra chiamate nidificate, e tabelle hash per il salto istantaneo sul primo argomento (`switch_on_term`, `switch_on_constant`).

### 2.2 Il Meccanismo del Dereferencing e del Trail
- Una variabile legata a un'altra punta ad essa tramite un riferimento a puntatore. L'operazione `deref(ptr)` risale la catena fino a trovare la variabile unbound o la struttura concreta.
- Quando una variabile viene legata, se il suo indirizzo è più vecchio del choice point corrente, viene inserita nel Trail per essere azzerata al backtracking.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Guida Metodologica alla Compilazione:** L'approccio di appiattimento dei termini (*flattening*) e l'eliminazione delle variabili ridondanti spiegati da Aït-Kaci hanno ispirato il processo di compilazione del transpiler Python di *VESNAPRO*.
2. **Struttura dei Frame di Intenzione:** Sebbene AgentSpeak non richieda il complesso backtracking esaustivo del Prolog (preferendo il *committed-choice* sui piani applicabili), l'architettura degli ambienti di Aït-Kaci ha guidato la creazione dei frame di stack per i sotto-obiettivi nelle classi `Intention` di *VESNAPRO C++*.
