# Un Set di Istruzioni Astratto per Prolog
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *An Abstract Prolog Instruction Set*  
**Autore:** David H. D. Warren  
**Affiliazione:** Artificial Intelligence Center, SRI International, Menlo Park, California, USA  
**Pubblicazione:** *SRI International Technical Note 309*, Ottobre 1983.  

---

### Nota Introduttiva del Traduttore
Il celebre rapporto tecnico TN-309 di David H. D. Warren descrive l'architettura della **Warren's Abstract Machine (WAM)**, la macchina astratta che ha rivoluzionato l'implementazione pratica della programmazione logica. Prima della WAM, i sistemi Prolog erano considerati interpreti accademici lenti e voraci di memoria. Warren ha dimostrato che un programma logico dichiarativo può essere compilato direttamente in codice macchina ad altissima velocità, paragonabile alle prestazioni del linguaggio C e Lisp. La WAM è divenuta lo standard universale di esecuzione per Prolog, Mercury e numerosi motori BDI.

---

### Abstract
In questo rapporto tecnico presentiamo un'architettura astratta per l'esecuzione compilata del linguaggio di programmazione Prolog. La macchina astratta definisce un set di registri, layout di memoria lineare specializzati e un repertorio di istruzioni a basso livello ottimizzate per l'unificazione e la gestione del flusso di controllo non-deterministico. L'architettura realizza il passaggio dei parametri nei registri di macchina, compila l'unificazione in sequenze specializzate di istruzioni di lettura/scrittura (modalità Read/Write), gestisce il backtracking mediante frame compatti di punti di scelta (*choice points*) sul trail stack e implementa l'indicizzazione delle clausole tramite tabelle hash a due livelli.

---

### 1. Architettura della Memoria e Registri (Memory Areas and Registers)
La WAM mappa l'esecuzione logica su cinque aree lineari di memoria disgiunte:

1. **Codice (Code Area):** Contiene le istruzioni compilate del programma Prolog.
2. **Heap (o Global Stack):** Memorizza le strutture composte (termini) e le variabili logiche non vincolate che sopravvivono al ciclo di vita delle singole clausole (*variabili globali*). Cresce verso l'alto.
3. **Stack Locale (Local Stack / Environment Stack):** Contiene due tipi di frame:
   - **Environment Frames ($E$):** Record di attivazione per clausole non banali, contenenti i puntatori di rientro e le variabili locali di una clausola;
   - **Choice Point Frames ($B$):** Strutture dati allocate quando un predicato ammette più clausole alternative, salvando lo stato completo dei registri per consentire il backtracking.
4. **Trail Stack ($TR$):** Uno stack ausiliario in cui vengono annotati gli indirizzi delle variabili logiche condizionali istanziate durante la computazione. In caso di backtracking, il runtime scandisce il Trail e ripristina le variabili a non legate (*unbinding*).
5. **PDL (Push-Down List):** Una piccola pila temporanea impiegata dall'algoritmo di unificazione generale per analizzare ricorsivamente strutture nidificate.

#### Registri Chiave della Macchina:
- $P$: Program Counter (puntatore all'istruzione corrente);
- $CP$: Continuation Pointer (indirizzo di ritorno al chiamante);
- $E$: Puntatore all'ambiente locale corrente;
- $B$: Puntatore all'ultimo Choice Point attivo sul Local Stack;
- $H$: Puntatore alla cima dell'Heap (prossima cella libera);
- $HB$: Copia di $H$ salvata nell'ultimo choice point (usata per reclamation di memoria);
- $TR$: Puntatore alla cima del Trail;
- $S$: Puntatore alla struttura corrente sull'Heap (usato durante la modalità di unificazione);
- $A_1, A_2, \dots, A_n$: Registri argomenti, utilizzati per passare parametri alle procedure e ospitare variabili temporanee $X_i$.

---

### 2. Le Istruzioni di Clausola e Unificazione (The WAM Instruction Set)
Warren suddivide il set di istruzioni in famiglie funzionali rigorose:

#### 2.1 Istruzioni "Put" (Preparazione dei Parametri di Chiamata)
Eseguite dal chiamante prima di invocare un predicato per caricare i registri $A_i$:
- `put_variable Xn, Ai`: Alloca una nuova variabile non legata sull'Heap e ne memorizza il riferimento in $X_n$ e nell'argomento $A_i$.
- `put_value Xn, Ai`: Copia il valore della variabile o del termine da $X_n$ nel registro $A_i$.
- `put_structure Functor/Arity, Ai`: Alloca la testa di una struttura sull'Heap e ne assegna il puntatore ad $A_i$.

#### 2.2 Istruzioni "Get" (Pattern Matching della Testa della Clausola)
Eseguite all'inizio della clausola chiamata per unificare gli argomenti $A_i$ con i parametri formali:
- `get_variable Xn, Ai`: Assegna semplicemente il valore contenuto in $A_i$ al registro locale $X_n$.
- `get_value Xn, Ai`: Invoca l'unificazione completa tra il valore presente in $X_n$ e il registro $A_i$.
- `get_structure Functor/Arity, Ai`: Ispeziona il registro $A_i$:
  - Se $A_i$ punta a una variabile libera: imposta la macchina in **Modalità Scrittura (Write Mode)**, costruisce la struttura sull'Heap e lega la variabile.
  - Se $A_i$ punta a una struttura con lo stesso funtore e arietà: imposta la macchina in **Modalità Lettura (Read Mode)**, posiziona il registro $S$ sui sotto-argomenti.
  - Se il funtore differisce: **FALLIMENTO** (innesca il backtracking immediato).

#### 2.3 Istruzioni "Unify" (Manipolazione Sequenziale degli Argomenti)
Eseguite in sequenza dopo una `get_structure` o `put_structure`:
- Operano bi-modalmente: se il flag è in *Read Mode*, unificano l'argomento della cella puntata da $S$ con il registro indicato; se in *Write Mode*, costruiscono la nuova cella direttamente sulla cima dell'Heap ($H$).

---

### 3. Controllo, Backtracking e Scelta (Control and Choice Points)
La gestione delle alternative non-deterministiche è implementata tramite quattro istruzioni cardinali:
1. `try_me_else Label`: Alloca un nuovo Choice Point sul Local Stack, salvando tutti i registri correnti ($A_i, E, CP, TR, H$), imposta il puntatore di fallimento alternativo a `Label` e procede con la prima clausola.
2. `retry_me_else Label`: Riattiva il Choice Point corrente ripristinando i registri salvati, aggiorna il puntatore alternativo alla nuova etichetta e tenta la clausola successiva.
3. `trust_me`: Tenta l'ultima clausola alternativa ed elimina (*dealloca*) il Choice Point dal Local Stack.
4. `fail`: Istruzione forzata di fallimento: arretra al Choice Point puntato da $B$, ripristina $H$ a $HB$, unwinda il Trail fino a $TR$ e salta all'etichetta alternativa.

---

### 4. Indicizzazione delle Clausole (Clause Indexing)
Warren introduce l'indicizzazione basata sul tipo e sul valore del primo argomento ($A_1$):
- `switch_on_term Lv, Lc, Ll, Ls`: Ispeziona il tag di tipo del dato in $A_1$: salta istantaneamente a $L_v$ se è una variabile, a $L_c$ se è una costante, a $L_l$ se è una lista (`./2`), a $L_s$ se è una struttura generica.
- `switch_on_constant` e `switch_on_structure`: Tabelle hash compilate che riducono il tempo di selezione della clausola da $O(n)$ a $O(1)$.

---

### 5. Conclusioni e Valutazione
La WAM ha trasformato Prolog da un interprete ingenuo a un linguaggio industriale competitivo, dimostrando che la programmazione dichiarativa può essere eseguita ad altissima velocità mediante un'attenta architettura di memoria lineare.
