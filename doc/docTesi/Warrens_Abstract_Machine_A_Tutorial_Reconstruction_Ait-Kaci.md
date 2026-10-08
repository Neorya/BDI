# Warren's Abstract Machine: A Tutorial Reconstruction

**Autore:** Hassan Aït-Kaci  
**Anno:** 1991  
**Editore:** The MIT Press, Cambridge, Massachusetts / London, England  
**ISBN:** 978-0-262-01123-5 (Versione Open Access autorizzata dall'autore)  
**File Associato:** `Warrens_Abstract_Machine_A_Tutorial_Reconstruction_Ait-Kaci.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nonostante l'enorme impatto storico del report originale di Warren del 1983, la WAM era notoriamente considerata una delle architetture più dense, complesse ed oscure da comprendere appieno nella sua interezza. Nel 1991, Hassan Aït-Kaci pubblica questa magistrale opera tutoriale: una vera e propria **ricostruzione esegetica ed incrementale** dell'architettura. Invece di presentare l'intera WAM monolitica, Aït-Kaci guida il lettore attraverso una sequenza progressiva di cinque macchine astratte (dalla Macchina 0 alla Macchina 4), isolando una singola responsabilità ingegneristica per ciascun capitolo.

---

## 2. Struttura e Analisi Dettagliata per Capitoli del Libro

### Chapter 1: Introduction and Conceptual Overview
- **Il Paradosso del Compilatore Prolog:** Come tradurre la ricerca non-deterministica e l'unificazione bidirezionale in istruzioni lineari deterministiche.
- **La Metodologia Incrementale:** Aït-Kaci spiega l'approccio didattico: partire da un modello elementare di unificazione pura e aggiungere strato su strato registri, predicati definiti, backtracking, gestione della memoria e indicizzazione.

### Chapter 2: Machine 0 (Term Unification)
- **Obiettivo:** Formalizzare la memoria e le istruzioni minime per unificare due termini composti.
- **Layout di Memoria:** Un'unica area di memoria lineare (lo Heap / Memory Array).
- **Rappresentazione dei Termini (Tag-Value Cells):**
  - Ogni cella di memoria è una coppia $\langle \text{tag}, \text{value} \rangle$:
    - `REF`: Variabile (il valore è un puntatore alla cella vincolata, o a se stessa se *unbound*);
    - `STR`: Termine composto (il valore punta alla cella dell'Heap contenente il funtore);
    - `CON`: Costante atomica o numerica.
- **Le Istruzioni Fondamentali:**
  - `put_structure`, `set_variable`, `set_value`;
  - `get_structure`, `unify_variable`, `unify_value`.
- **L'Algoritmo di Dereferenziazione (`deref`):** Spiegazione formale della funzione che risale le catene di puntatori `REF` fino a trovare la variabile unbound o la struttura dereferenziata.

### Chapter 3: Machine 1 (Flat Structures and Registers)
- **Il Concetto di Flattening:** Una clausola complessa come $p(f(g(X)), h(X))$ viene scomposta appiattendo i termini nidificati mediante l'introduzione di variabili temporanee intermedie:
  $$p(T_1, T_2) \text{ con } T_1 = f(T_3), T_3 = g(X), T_2 = h(X)$$
- **Introduzione dei Registri Macchina ($X_1, \dots, X_n$):** Assegnazione sistematica delle variabili temporanee ai registri della CPU per eliminare l'allocazione di strutture nidificate sull'heap prima del necessario.

### Chapter 4: Machine 2 (Pure Horn Clauses without Backtracking)
- **Obiettivo:** Estendere la macchina per eseguire predicati definiti con clausole singole (chiamate e ritorni di procedura).
- **Introduzione dei Registri di Controllo:**
  - `P` (Program Counter): Indirizzo dell'istruzione corrente;
  - `CP` (Continuation Pointer): Indirizzo dell'istruzione a cui tornare dopo il successo della chiamata.
- **Istruzioni di Controllo:**
  - `call Predicate, N`: Salva l'indirizzo della prossima istruzione in `CP` e salta al codice di `Predicate`;
  - `proceed`: Termina la clausola e assegna $P \leftarrow CP$.

### Chapter 5: Machine 3 (Disjunction and Backtracking)
- **Obiettivo:** Gestire predicati non-deterministici con definizioni multiple mediante ricerca depth-first con backtracking.
- **Strutture Dati Aggiunte:**
  1. **Choice Point Record ($B$):** Struttura allocata sullo stack prima di eseguire clausole alternative, contenente lo snapshot completo dei registri ($A_1 \dots A_n$), del program counter alternativo, dell'indirizzo del frame genitore e dei puntatori correnti di Heap (`H`) e Trail (`TR`).
  2. **The Trail ($TR$):** Vettore che tiene traccia delle variabili vincolate dopo la creazione del choice point.
- **Istruzioni:** `try_me_else`, `retry_me_else`, `trust_me`.
- **L'Algoritmo di Backtracking:** Ripristino atomico dei registri, svuotamento dell'heap e reset a *unbound* di tutte le variabili registrate sul Trail (*Untrailing*).

### Chapter 6: Machine 4 (Environments, Permanent Variables, and Indexing)
- **Variabili Permanenti ($Y_i$):** Variabili che compaiono in più di una chiamata nel corpo della clausola e che devono sopravvivere alle chiamate nidificate.
- **Environments ($E$):** Frame dedicati allocati sullo stack tramite `allocate` e deallocati tramite `deallocate`.
- **Tail-Call Optimization:** Dimostrazione di come l'istruzione `execute` permetta di deallocare l'ambiente prima dell'ultima chiamata, trasformando predicati ricorsivi in loop iterativi a spazio di stack $O(1)$.
- **Indicizzazione Hash:** Istruzioni `switch_on_term`, `switch_on_constant` e `switch_on_structure` per il filtraggio deterministico delle clausole in tempo $O(1)$.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Decostruzione dei Termini nel Transpiler:**
   La tecnica di *flattening* di Aït-Kaci è applicata nel nostro compilatore Python per trasformare i termini nidificati dei piani AgentSpeak in sequenze di costruttori C++ compatti.
2. **Architettura dell'Intention Frame:**
   Sebbene *VESNAPRO C++* non implementi il backtracking non-deterministico (inutile per il modello deliberativo di AgentSpeak), la distinzione operata da Aït-Kaci tra registri temporanei e variabili permanenti conservate nell'Environment ha guidato la progettazione della classe `IntentionFrame`, che salva lo stato locale delle variabili logiche durante l'invocazione di sotto-obiettivi (`!subgoal`).
