# An Abstract Prolog Instruction Set (WAM)

**Autore:** David H. D. Warren  
**Anno:** 1983  
**Report Tecnico:** SRI International Technical Note 309  
**File Associato:** `An_Abstract_Prolog_Instruction_Set_Warren.pdf`

---

## 1. Obiettivo e Tesi Principale
David H. D. Warren introduce la **Warren Abstract Machine (WAM)**, l'architettura a registri e bytecode standard de facto per la compilazione e l'esecuzione efficiente del linguaggio Prolog. Il paper definisce il set di istruzioni, il modello di memoria e i meccanismi di dereferenziazione, binding e backtracking che consentono alla programmazione logica di competere in velocità con i linguaggi imperativi convenzionali.

---

## 2. Architettura e Concetti Chiave

### 2.1 Modello di Memoria della WAM
La WAM suddivide lo spazio di memoria in cinque aree principali:
1. **Code Area:** Contiene le istruzioni WAM compilate del programma.
2. **Heap (o Global Stack):** Memorizza le strutture complesse (functor e argomenti) e le variabili non locali (*unbound variables* che sopravvivono all'attivazione di un predicato).
3. **Local Stack (Environment & Choice Point Stack):**
   - *Environments ($E$):* Frame di attivazione per clausole con chiamate nidificate, salvando variabili permanenti ($Y_1, \dots, Y_n$) e puntatori di rientro ($CP$).
   - *Choice Points ($B$):* Salvano l'intero stato della macchina (registri di argomenti, puntatore all'heap, puntatore al trail, indirizzo della clausola alternativa) per consentire il backtracking.
4. **Trail:** Vettore di indirizzi di variabili condizionate che devono essere "slegate" (*unbound*) in caso di fallimento e backtracking.
5. **PDL (Push-Down List):** Stack rapido utilizzato durante l'unificazione generale ricorsiva di due strutture composte.

### 2.2 Famiglie di Istruzioni WAM
- **Clause Navigation & Choice:** `try_me_else`, `retry_me_else`, `trust_me`, `switch_on_term` (indicizzazione hash sul primo argomento per evitare rami impossibili).
- **Get Instructions:** `get_variable`, `get_value`, `get_structure`, `get_constant` (unificano i registri di input con i pattern della testa della clausola).
- **Put Instructions:** `put_variable`, `put_value`, `put_structure`, `put_constant` (costruiscono gli argomenti prima di una chiamata).
- **Unify Instructions:** `unify_variable`, `unify_value`, `unify_void` (operano in modalità *Read* o *Write* a seconda che l'argomento sia dereferenziato o da istanziare).

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Principio di Compilazione AOT:** La WAM dimostra che la logica simbolica non deve essere interpretata tramite parsing testuale o grafi dinamici non tipizzati: può essere tradotta *Ahead-of-Time* in istruzioni specializzate.
2. **Architettura dei Registri e Variabili Locali:** Il transpiler Python di *VESNAPRO* emette codice C++17 che mappa i termini logici direttamente su strutture compatte e array contigui, ispirandosi all'efficienza di indicizzazione e gestione delle variabili introdotta dalla WAM, ma specializzata per il modello deliberativo BDI senza il costoso overhead del backtracking esaustivo.
