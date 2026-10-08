# The Semantics of Predicate Logic as a Programming Language

**Autori:** Maarten H. van Emden e Robert A. Kowalski  
**Anno:** 1976  
**Rivista:** *Journal of the ACM (JACM)*, Vol. 23, Fascicolo 4, pp. 733–742  
**DOI / Link:** [10.1145/321978.321991](https://doi.org/10.1145/321978.321991)  
**File Associato:** `The_Semantics_of_Predicate_Logic_as_a_Programming_Language_vanEmden_Kowalski.pdf`

---

## 1. Obiettivo e Tesi Principale
Questo è l'articolo monumentale che ha stabilito formalmente la semantica matematica della programmazione logica. Van Emden e Kowalski dimostrano che per i programmi a clausole definite (clausole di Horn), la **semantica operazionale** basata sulla risoluzione SLD, la **semantica denotazionale/dei modelli** (modello minimo di Herbrand) e la **semantica di punto fisso** coincidono perfettamente. Il paper dimostra che la logica del primo ordine non è solo un formalismo descrittivo, ma un vero linguaggio di programmazione dotato di una semantica rigorosa e non ambigua.

---

## 2. Architettura e Concetti Chiave

### 2.1 Universo e Base di Herbrand
- **Universo di Herbrand ($U_P$):** L'insieme di tutti i termini ground (senza variabili) costruibili a partire dai simboli di costante e di funzione presenti nel programma logico $P$.
- **Base di Herbrand ($B_P$):** L'insieme di tutti gli atomi ground costruibili applicando i simboli di predicato di $P$ ai termini dell'universo di Herbrand $U_P$.
- **Interpretazione di Herbrand:** Un sottoinsieme $I \subseteq B_P$, che specifica quali atomi ground sono considerati veri.

### 2.2 Il Modello Minimo di Herbrand ($M_P$)
Gli autori dimostrano il celebre **Model Intersection Property**:
- L'intersezione di qualsiasi famiglia di modelli di Herbrand per un insieme di clausole di Horn definite è ancora un modello di Herbrand.
- Di conseguenza, esiste un unico **Modello Minimo di Herbrand** $M_P$:
  $$M_P = \bigcap \{I \subseteq B_P \mid I \text{ è un modello di } P\}$$
- $M_P$ contiene esattamente e solo i fatti ground che sono conseguenze logiche del programma $P$.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Correttezza Semantica della Base di Credenze:** La base di credenze di ogni agente *VESNAPRO C++* è un'interpretazione di Herbrand. Quando l'agente interroga una credenza nel contesto di un piano (`: belief(X, Y)`), la semantica di van Emden e Kowalski garantisce che la risposta corrisponda esattamente all'appartenenza al modello minimo.
2. **Cancellazione delle Credenze e Chiusura Monotona:** In *VESNAPRO*, le credenze ground sono gestite tramite lookup hash ad altissima velocità; la teoria di van Emden e Kowalski assicura che tali atomi mantengano semantica dichiarativa pura priva di effetti collaterali non controllati.
