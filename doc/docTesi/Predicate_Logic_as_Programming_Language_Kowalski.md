# Predicate Logic as Programming Language

**Autore:** Robert A. Kowalski  
**Anno:** 1974  
**Atti di Conferenza:** *Proceedings of the IFIP Congress 74*, Vol. 74, pp. 569–574, North-Holland Publishing  
**File Associato:** `Predicate_Logic_as_Programming_Language_Kowalski.pdf`

---

## 1. Obiettivo e Tesi Principale
In questo storico articolo fondativo, Robert Kowalski formula l'intuizione che ha dato vita al paradigma della **programmazione logica** e al linguaggio Prolog. Kowalski dimostra che la logica dei predicati del primo ordine in forma a clausole di Horn possiede una duplice lettura naturale: una **lettura dichiarativa** (come relazioni formali di verità) e una **lettura procedurale** (dove le clausole agiscono come definizioni di procedure e i letterali come chiamate di sotto-routine con passaggio di parametri bidirezionale tramite unificazione).

---

## 2. Architettura e Concetti Chiave

### 2.1 La Dualità Procedurale/Dichiarativa
Una clausola di Horn definita della forma:
$$A \leftarrow B_1, B_2, \dots, B_n$$
è interpretata contemporaneamente in due modi:
- **Interpretazione Dichiarativa:** $A$ è vero se $B_1$ e $B_2$ e $\dots$ e $B_n$ sono tutti veri.
- **Interpretazione Procedurale:** Per eseguire la procedura $A$, esegui prima la sotto-procedura $B_1$, poi $B_2$, fino a $B_n$.

### 2.2 Equazione Fondamentale di Kowalski
Kowalski sintetizzerà successivamente la sua teoria nella celeberrima formula:
$$\textbf{Algorithm} = \textbf{Logic} + \textbf{Control}$$
- **Logic:** La specifica delle relazioni, dei fatti e dei vincoli del problema (indipendente dal meccanismo di esecuzione).
- **Control:** La strategia di ricerca e risoluzione utilizzata dal motore di inferenza (es. SLD-resolution con selezione depth-first o breadth-first).

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Riconnessione con la Semantica dei Piani BDI:** I piani in AgentSpeak(L) sono la derivazione diretta della visione procedurale di Kowalski: un piano `+!goal(X) : context(X) <- action; !subgoal(X)` è una procedura guidata da eventi dove la testa è il trigger, la guardia è la precondizione logica e il corpo è la sequenza di chiamate di procedura.
2. **Separazione di Logica e Controllo in VESNAPRO C++:** Il transpiler compila la *Logic* del codice AgentSpeak in C++ statico, mentre il runtime *VESNAPRO* fornisce il *Control* (scheduling deterministico, gestione delle intenzioni e aggiornamento del mondo), massimizzando la velocità di esecuzione.
