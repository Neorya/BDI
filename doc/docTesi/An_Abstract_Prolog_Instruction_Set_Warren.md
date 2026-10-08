# An Abstract Prolog Instruction Set (The WAM Architecture)

**Autore:** David H. D. Warren  
**Anno:** 1983  
**Report Tecnico:** Technical Note 309, Artificial Intelligence Center, SRI International, Menlo Park, California  
**File Associato:** `An_Abstract_Prolog_Instruction_Set_Warren.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Pubblicato nell'ottobre del 1983 come Technical Note 309 di SRI International, questo report è il documento fondativo che ha reso possibile l'era moderna della programmazione logica. Fino ad allora, il Prolog era considerato un linguaggio affascinante ma irrimediabilmente lento, confinato all'interpretazione pura ad albero. David H. D. Warren progetta un'architettura a registri astratta—la celeberrima **Warren Abstract Machine (WAM)**—dotata di un set di istruzioni specializzato per la compilazione statica di clausole di Horn in bytecode ad altissime prestazioni, dimostrando che il Prolog compilato poteva eguagliare la velocità di esecuzione del linguaggio Lisp ed avvicinarsi ai linguaggi imperativi come il C.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Report

### Sezione 1: Introduction and Design Philosophy
- **La Filosofia dell'Architettura:** La WAM unisce l'architettura a registri tipica dei processori hardware convenzionali (come PDP-10 o VAX) con le primitive concettuali della logica del primo ordine: unificazione, passaggio di parametri bidirezionale, allocazione dinamica di strutture composte e backtracking non-deterministico.
- **Rappresentazione a Bytecode:** Il codice sorgente Prolog viene tradotto Ahead-of-Time in istruzioni WAM compatte, eseguibili tramite un interprete a ciclo di fetch-decode rapido o traducibili direttamente in codice macchina nativo.

### Sezione 2: Data Types and Memory Organization
Warren formalizza l'organizzazione della memoria suddividendola in aree rigorosamente distinte:
1. **Registri della Macchina ($A_i$ e $X_i$):**
   - Registri di argomento ($A_1, \dots, A_n$): trasmettono i parametri durante l'invocazione di predicati;
   - Registri temporanei ($X_1, \dots, X_n$): contengono variabili locali la cui vita utile è ristretta a una singola istruzione o chiamata.
2. **Heap (o Global Stack):**
   - Memorizza i termini composti (strutture con funtore ed arità) e le variabili non vincolate che sopravvivono all'attivazione di una singola clausola (*unbound variables* globali).
3. **Stack dei Frame di Attivazione (Local Stack):**
   Gestisce due tipi distinti di record di attivazione:
   - **Environments ($E$):** Frame dedicati alle clausole che contengono chiamate nidificate; allocano le **variabili permanenti** ($Y_1, \dots, Y_m$) e salvano il puntatore di ritorno al codice chiamante ($CP$ - Continuation Pointer).
   - **Choice Points ($B$):** Frame creati prima di eseguire una clausola appartenente a un predicato con definizioni alternative; salvano lo snapshot completo dello stato della WAM per consentire il backtracking.
4. **Trail ($TR$):**
   - Array di indirizzi di memoria delle variabili condizionate che sono state vincolate dopo la creazione del choice point corrente. In caso di fallimento, il Trail indica quali variabili devono essere ripristinate allo stato di non vincolate (*unbound*).
5. **Push-Down List (PDL):**
   - Piccola area di stack utilizzata come memoria di lavoro temporanea dall'algoritmo di unificazione generale durante la ricorsione su sotto-strutture composte.

### Sezione 3: The Instruction Set (Il Set di Istruzioni WAM)
Warren raggruppa le istruzioni in cinque famiglie funzionali:
1. **Procedural Instructions (Controllo e Flusso):**
   - `allocate` / `deallocate`: Creano e distruggono un frame di Environment nello stack;
   - `call Predicate, N`: Invoca un predicato preservando gli argomenti;
   - `execute Predicate`: Chiamata terminale (*Tail-Call Optimization / Last-Call Optimization*), che ricicla il frame corrente senza consumare spazio sullo stack;
   - `proceed`: Ritorno con successo da una clausola unitaria (fatto).
2. **Get Instructions (Pattern Matching nella Testa della Clausola):**
   - `get_variable X_i, A_j`: Vincola il registro temporaneo al valore dell'argomento;
   - `get_value X_i, A_j`: Unifica il valore preesistente di $X_i$ con $A_j$;
   - `get_structure Functor, A_j`: Verifica che $A_j$ contenga la struttura indicata (imposta la macchina in modalità *Read*) oppure alloca la struttura sull'Heap (modalità *Write*).
3. **Put Instructions (Costruzione degli Argomenti prima della Chiamata):**
   - `put_variable X_i, A_j`, `put_value X_i, A_j`, `put_structure Functor, A_j`.
4. **Unify Instructions (Trattamento degli Argomenti delle Strutture):**
   - `unify_variable`, `unify_value`, `unify_void` (operano in modalità bidirezionale Read/Write a seconda dello stato della WAM).
5. **Choice Point Instructions (Gestione del Non-Determinismo e Backtracking):**
   - `try_me_else Label`: Crea un Choice Point e tenta la prima clausola;
   - `retry_me_else Label`: Ripristina lo stato dal Choice Point e tenta la clausola successiva;
   - `trust_me`: Tenta l'ultima clausola disponibile e dealloca il Choice Point.

### Sezione 4: Clause Indexing and Filtering
- Warren introduce una delle tecniche più celebri per abbattere i tempi di ricerca: l'**indicizzazione sul primo argomento**.
- Le istruzioni `switch_on_term`, `switch_on_constant` e `switch_on_structure` esaminano il tipo del primo argomento ($A_1$):
  - Se è una costante o struttura, calcolano un hash per saltare istantaneamente alla clausola candidata, escludendo a priori tutte le clausole incompatibili senza creare inutili choice point sullo stack.

### Sezione 5: Translation Examples and Execution Traces
- Trascrizione dettagliata della compilazione di programmi classici (es. predicato `append/3`), con diagrammi precisi dello stato dei puntatori di memoria (`H`, `TR`, `E`, `B`, `CP`) passo dopo passo.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Modello Mentale per la Compilazione AOT:**
   Il transpiler Python di *VESNAPRO* trae ispirazione diretta dalla WAM di Warren: trasforma le regole logiche dei piani AgentSpeak in codice C++ compilato staticamente, evitando il parsing di stringhe a runtime.
2. **Indicizzazione Rapida dei Piani:**
   La tecnica di `switch_on_term` di Warren è implementata nel nostro runtime C++ indicizzando i piani per funtore e arità tramite tabelle hash statiche: quando si verifica un evento `+!goto(X)`, il runtime seleziona immediatamente il sottoinsieme di piani pertinenti in tempo $O(1)$.
3. **Differenza Architetturale: Tail-Call vs. Stack BDI:**
   Mentre la WAM è progettata per il backtracking esaustivo del Prolog (tramite Choice Points e Trail), *VESNAPRO C++* adotta una semantica BDI *committed-choice*: le intenzioni avanzano in avanti senza backtracking sui fallimenti, utilizzando stack dedicati per i sotto-obiettivi (`Intention::push_frame`) conformi alla semantica di AgentSpeak.
