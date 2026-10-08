# Compilers: Principles, Techniques, and Tools (Second Edition)

**Autori:** Alfred V. Aho (Columbia University), Monica S. Lam (Stanford University), Ravi Sethi (Avaya Labs), Jeffrey D. Ullman (Stanford University)  
*(Aho e Ullman sono i vincitori del Premio Turing ACM 2020 per i contributi fondamentali alla teoria dei compilatori)*  
**Anno:** 2006 (Seconda Edizione, celebre come il "Dragon Book")  
**Editore:** Addison-Wesley / Pearson Education, Boston, Massachusetts  
**ISBN:** 978-0-321-48681-3  
**File Associato:** `Compilers_Principles_Techniques_and_Tools_Aho_Lam_Sethi_Ullman.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Universalmente noto a generazioni di scienziati informatici come il **Dragon Book** (per il drago che compare sulla copertina), questo testo è l'autorità accademica mondiale indiscussa sulla teoria, la progettazione e l'ingegneria dei compilatori e dei traduttori di linguaggi. Gli autori coprono l'intero ciclo di vita della compilazione: dai fondamenti teorici dell'elaborazione del testo (automi a stati finiti, grammatiche context-free, algoritmi di parsing LL e LR), all'analisi semantica, alla generazione di codice intermedio, fino alle moderne tecniche di ottimizzazione orientate alla memoria cache e al parallelismo dei processori.

---

## 2. Struttura e Analisi Dettagliata per Capitoli del Trattato

### Chapter 1: Introduction to Compiling
- L'architettura modulare di un compilatore: Front-End (indipendente dalla macchina target) e Back-End (specifico per l'architettura).
- Concetto di traduzione sorgente-sorgente (*Source-to-Source Translator* o **Transpiler**).

### Chapter 2: A Simple Syntax-Directed Translator
- Introduzione didattica alla traduzione guidata dalla sintassi: schemi di traduzione, parsing ricorsivo discendente e generazione di codice sequenziale.

### Chapter 3: Lexical Analysis (Scanning)
- Teoria dei token, pattern e lessemi;
- Espressioni regolari e loro traduzione in Automi a Stati Finiti Non-Deterministici (NFA) tramite l'algoritmo di Thompson;
- Determinizzazione di NFA in Automi Finiti Deterministici (DFA) tramite costruzione per sottoinsiemi (*Subset Construction*) e minimizzazione degli stati di Hopcroft.

### Chapter 4: Syntax Analysis (Parsing)
Trattazione enciclopedica delle grammatiche libere da contesto (Context-Free Grammars, CFG):
- Parsing Top-Down: grammatiche $LL(1)$, eliminazione della ricorsione sinistra e fattorizzazione a sinistra;
- Parsing Bottom-Up: Shift-Reduce, algoritmi $LR(0)$, $SLR(1)$, $LR(1)$ canonico e $LALR(1)$ (la base di strumenti come Yacc e Bison).
- Costruzione dell'**Abstract Syntax Tree (AST)**: rappresentazione gerarchica della struttura sintattica depurata dai dettagli di punteggiatura.

### Chapter 5 & 6: Syntax-Directed Translation & Intermediate Code Generation
- Attributi sintetizzati ed ereditati ($S$-attributed e $L$-attributed grammars).
- Rappresentazioni intermedie: Three-Address Code (TAC), grafi orientati aciclici (DAG) e Static Single Assignment (SSA).

### Chapter 7: Run-Time Environments
- Gestione dello spazio di memoria a tempo di esecuzione: allocazione di stack, frame di attivazione, scoping statico e dinamico, e gestione dell'heap con deallocazione manuale o garbage collection.

### Chapter 8 & 9: Code Generation & Machine-Independent Optimizations
- Tecniche di ottimizzazione del codice: eliminazione di sotto-espressioni comuni, propagazione delle costanti, dead-code elimination, e ottimizzazione dei cicli (*loop unrolling* e *invariant code motion*).

### Chapter 10 & 11: Instruction-Level Parallelism & Optimizing for Parallelism
- Tecniche avanzate introdotte da Monica Lam per ottimizzare la gerarchia di memoria: *Loop Tiling* e trasformazioni affini per massimizzare la cache locality su hardware moderno.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **L'Ingegneria del Transpiler Python (`bdi_transpiler.py`):**
   Il nostro transpiler implementa l'architettura esatta descritta nel Dragon Book:
   - **Lexer (Capitolo 3):** Scanner basato su espressioni regolari che tokenizza atomi, variabili, connettivi (`:`, `<-`, `&`) e annotazioni;
   - **Parser (Capitolo 4):** Parser ricorsivo discendente che traduce il codice AgentSpeak nell'Abstract Syntax Tree tipizzato;
   - **Syntax-Directed Code Generator (Capitolo 5 & 8):** Visita dell'AST tramite pattern Visitor ed emissione del codice C++17 target.
2. **Ottimizzazione del Codice Emesso:**
   I principi di ottimizzazione di Aho, Lam, Sethi e Ullman sono applicati nel nostro generatore di codice per emettere strutture C++ inline, costanti `constexpr` e lookup statici, consentendo al compilatore GCC/Clang di ottimizzare al massimo il binario finale.
