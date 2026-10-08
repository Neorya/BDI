# Predicate Logic as Programming Language

**Autore:** Robert A. Kowalski  
**Anno:** 1974  
**Atti di Conferenza:** *Proceedings of the IFIP Congress 74*, Vol. 74, pp. 569–574, North-Holland Publishing Company  
**File Associato:** `Predicate_Logic_as_Programming_Language_Kowalski.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Presentato a Stoccolma durante il congresso mondiale IFIP del 1974, questo articolo è il manifesto storico che ha fondato la **Programmazione Logica** (*Logic Programming*). Fino ad allora, la logica formale era considerata esclusivamente un linguaggio descrittivo o un formalismo astratto per specificare teoremi matematici, ma totalmente disgiunto dalla nozione di calcolo eseguibile. Robert Kowalski compie un balzo intellettuale rivoluzionario: dimostra che le clausole di Horn della logica dei predicati possiedono un'interpretazione procedurale diretta, agendo come definizioni di procedure informatiche eseguibili in cui il passaggio dei parametri e l'assegnamento sono governati dall'unificazione.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction and the Dual Nature of Logic
- **La Dichiaratività vs. Proceduralità:** La programmazione convenzionale (Fortran, Algol, Lisp) obbliga il programmatore a specificare *come* il computer deve risolvere un problema (controllo imperativo).
- **La Proposta di Kowalski:** Utilizzare la logica come linguaggio di programmazione di altissimo livello in cui il programmatore specifica *cosa* è vero (la logica del problema), lasciando a un motore di inferenza (la risoluzione) il compito di ricavare il controllo computazionale.

### Sezione 2: The Procedural Interpretation of Horn Clauses
Kowalski formalizza l'interpretazione procedurale delle tre forme ammesse di clausole di Horn:
1. **Definizione di Procedura (Clausola Definita non vuota):**
   $$A \leftarrow B_1, B_2, \dots, B_n$$
   - *Lettura Dichiarativa:* $A$ è vero se $B_1$ e $B_2$ e $\dots$ e $B_n$ sono veri.
   - *Lettura Procedurale:* *"Per eseguire la procedura $A$, esegui la sequenza ordinata di chiamate di procedura $B_1$, poi $B_2$, fino a $B_n$"*.
2. **Fatto o Procedura Primitiva (Asserzione Ground):**
   $$A \leftarrow \emptyset$$
   - *Lettura Procedurale:* Un'istruzione o procedura che termina immediatamente con successo senza invocare ulteriori sotto-procedure.
3. **Goal Statement o Query (Clausola Negativa / Direttiva di Esecuzione):**
   $$\leftarrow B_1, B_2, \dots, B_n$$
   - *Lettura Procedurale:* L'invocazione del programma principale: *"Esegui la sequenza di compiti $B_1, \dots, B_n$"*.

### Sezione 3: Parameter Passing and Unification
- Nel modello procedurale di Kowalski:
  - Il passaggio di parametri non è unidirezionale (come nei linguaggi imperativi dove si passano parametri per valore o riferimento da chiamante a chiamato);
  - È un **passaggio bidirezionale simmetrico** governato dall'unificazione: gli argomenti della chiamata si fondono con gli argomenti della procedura, consentendo al medesimo programma logico di essere eseguito in modalità diverse (es. calcolare l'output dato l'input, o calcolare l'input che genera un dato output).

### Sezione 4: Non-Determinism and Control
- Kowalski analizza le due dimensioni del non-determinismo nella programmazione logica:
  1. *Non-determinismo di Don't-Know:* La scelta tra clausole alternative con la stessa testa per risolvere un goal (risolta tramite backtracking);
  2. *Non-determinismo di Don't-Care:* La libertà di scegliere quale letterale risolvere per primo all'interno della congiunzione del corpo (indipendenza dalla regola di selezione).
- Da questa analisi nascerà la celebre equazione formulata da Kowalski:
  $$\mathbf{Algorithm} = \mathbf{Logic} + \mathbf{Control}$$

### Sezione 5: Comparison with Conventional Languages
- Confronto con i linguaggi imperativi e funzionali: dimostrazione che le clausole di Horn possono implementare strutture dati ricorsive (liste, alberi), cicli iterativi e calcoli numerici con grande economia sintattica e assenza di side effect non controllati.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Lettura Procedurale dei Piani BDI:**
   I piani in AgentSpeak(L) sono gli eredi diretti della lettura procedurale di Kowalski. Un piano BDI:
   ```agentspeak
   +!clean_room(Room) : dirty(Room) <- !find_vacuum; !vacuum(Room).
   ```
   è esattamente una procedura di Horn di Kowalski attivata da un evento (`+!`), con precondizione logica (`dirty`) e sequenza di chiamate di procedura (`!find_vacuum; !vacuum`).
2. **Separazione tra Logica e Controllo:**
   In *VESNAPRO C++*, il programmatore dell'NPC scrive la *Logic* pura in AgentSpeak. Il transpiler converte questa logica in C++17, mentre il runtime e il motore Godot forniscono il *Control* (scheduling dei tick a 60 FPS, chiamate alle API fisiche e aggiornamento deterministico dello stato mentale).
