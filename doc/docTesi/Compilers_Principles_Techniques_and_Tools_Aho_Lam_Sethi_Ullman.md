# Compilers: Principles, Techniques, and Tools (Dragon Book)

**Autori:** Alfred V. Aho, Monica S. Lam, Ravi Sethi, Jeffrey D. Ullman  
**Anno:** 2006 (Seconda Edizione)  
**Editore:** Addison-Wesley / Pearson Education  
**ISBN:** 978-0-321-48681-3  
**File Associato:** `Compilers_Principles_Techniques_and_Tools_Aho_Lam_Sethi_Ullman.pdf`

---

## 1. Obiettivo e Tesi Principale
Il *Dragon Book* è il testo fondamentale e l'autorità mondiale sulla teoria e l'ingegneria dei compilatori e degli interpreti. Il manuale copre l'intera pipeline di traduzione da codice sorgente a linguaggio macchina: dall'analisi lessicale e sintattica (grammatiche context-free, parser LL/LR), alla rappresentazione intermedia (AST, Three-Address Code), alle analisi del flusso di controllo e dei dati, fino alla generazione e ottimizzazione del codice target.

---

## 2. Architettura e Concetti Chiave

### 2.1 Fasi della Compilazione
1. **Analisi Lessicale (Scanning):** Riconoscimento di token mediante automi a stati finiti deterministici (DFA) ed espressioni regolari.
2. **Analisi Sintattica (Parsing):** Generazione dell'Abstract Syntax Tree (AST) tramite parser ricorsivi discendenti, LL(k), LALR(1) o GLR.
3. **Analisi Semantica e Type Checking:** Verifica della conformità dei tipi e binding delle definizioni nelle tabelle dei simboli (*Symbol Tables*).
4. **Intermediate Representation (IR):** Rappresentazione indipendente dal target (es. grafi di controllo di flusso, TAC, SSA - Static Single Assignment).
5. **Ottimizzazione del Codice:** Eliminazione del codice morto, constant folding, loop invariant code motion, register allocation (colorazione di grafi).
6. **Code Generation:** Emissione delle istruzioni target per l'architettura finale.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Pipeline del Transpiler Python (`bdi_transpiler.py`):** Il nostro transpiler implementa precisamente l'architettura a fasi descritta nel Dragon Book:
   - Lexer con espressioni regolari per tokenizzare la sintassi di AgentSpeak(L);
   - Parser ricorsivo discendente che costruisce un AST tipizzato (nodi `PlanNode`, `TriggerNode`, `TermNode`, `LiteralNode`);
   - Semantic validation per identificare variabili non vincolate o costrutti non validi;
   - Code Generator specializzato che emette codice sorgente C++17 moderno.
2. **Trasformazione da Dichiarativo a Imperativo:** Il transpiler risolve il problema della traduzione di costrutti logico-dichiarativi (pattern matching, guardie) in efficienti strutture dati C++ con dispatch statico e funzioni inline.
