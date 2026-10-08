# The Semantics of Predicate Logic as a Programming Language

**Autori:** Maarten H. van Emden e Robert A. Kowalski  
**Anno:** 1976  
**Rivista:** *Journal of the ACM (JACM)*, Vol. 23, Fascicolo 4, pp. 733–742  
**DOI / Link:** [10.1145/321978.321991](https://doi.org/10.1145/321978.321991)  
**File Associato:** `The_Semantics_of_Predicate_Logic_as_a_Programming_Language_vanEmden_Kowalski.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 1976, Maarten van Emden (University of Edinburgh) e Robert Kowalski pubblicano su JACM l'articolo che stabilisce per sempre i fondamenti matematici e la consistenza semantica della programmazione logica. Fino ad allora, mancava una formalizzazione che dimostrasse che l'esecuzione di un programma logico tramite dimostrazione automatica producesse esattamente i risultati predetti dalla teoria dei modelli formale. Van Emden e Kowalski raggiungono un risultato di straordinaria eleganza: dimostrano che per i programmi a clausole di Horn definite, la **semantica operazionale** (risoluzione SLD), la **semantica dei modelli** (*Model-Theoretic*) e la **semantica di punto fisso** (*Fixpoint*) coincidono in modo perfetto ed assoluto.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction and Motivation
- Necessità di definire una semantica formale rigorosa per il Prolog che colleghi l'algebra delle clausole di Horn alla teoria dei modelli di Tarski e alla teoria del punto fisso di Scott.
- Il focus ristretto sulle clausole di Horn definite (senza negazione classica nel corpo) consente di ottenere proprietà algebriche di stabilità uniche, precluse alla logica del primo ordine generale.

### Sezione 2: Syntax and Declarative Semantics (Herbrand Interpretations)
Gli autori definiscono l'apparato formale dell'universo di Herbrand:
- **Universo di Herbrand ($U_P$):** L'insieme di tutti i termini *ground* (privi di variabili) costruibili a partire dall'insieme delle costanti e dei simboli di funzione presenti nel programma logico $P$.
- **Base di Herbrand ($B_P$):** L'insieme di tutti gli atomi ground costruibili combinando i predicati di $P$ con i termini di $U_P$.
- **Interpretazione di Herbrand:** Un sottoinsieme $I \subseteq B_P$, che definisce quali atomi ground sono considerati veri.
- **Modello di Herbrand:** Un'interpretazione $I$ che soddisfa tutte le clausole del programma $P$.

### Sezione 3: The Model Intersection Property and the Least Herbrand Model
Van Emden e Kowalski dimostrano il celeberrimo teorema dell'intersezione dei modelli:
- **Model Intersection Property:** Se $\{M_i\}_{i \in \Lambda}$ è una famiglia non vuota di modelli di Herbrand per un programma definito $P$, allora la loro intersezione insiemistica:
  $$M = \bigcap_{i \in \Lambda} M_i$$
  è anch'essa un modello di Herbrand per $P$.
- **Teorema del Modello Minimo ($M_P$):** Poiché l'intera base $B_P$ è banalmente un modello, l'intersezione di *tutti* i modelli di Herbrand di $P$ definisce un unico, inequivocabile **Modello Minimo di Herbrand** $M_P$:
  $$M_P = \bigcap \{I \subseteq B_P \mid I \models P\}$$
  $M_P$ contiene tutti e soli gli atomi ground che sono conseguenze logiche necessarie del programma.

### Sezione 4: The Fixpoint Semantics and the Operator $T_P$
Gli autori introducono l'operatore di conseguenza immediata $T_P$, che mappa interpretazioni in interpretazioni:
$$T_P(I) = \{A \in B_P \mid \exists (A \leftarrow B_1, \dots, B_n) \in \text{ground}(P) \text{ tale che } \{B_1, \dots, B_n\} \subseteq I\}$$
- Proprietà matematiche di $T_P$:
  - $T_P$ è **monotono**: $I \subseteq J \implies T_P(I) \subseteq T_P(J)$;
  - $T_P$ è **continuo** secondo il reticolo completo ordinato per inclusione insiemistica;
  - Applicando il Teorema del Punto Fisso di Kleene, il minimo punto fisso $\text{lfp}(T_P)$ è raggiungibile mediante l'iterazione a partire dall'insieme vuoto $\emptyset$:
    $$\text{lfp}(T_P) = \bigcup_{n=0}^{\infty} T_P^n(\emptyset) = T_P \uparrow \omega$$
- **Il Teorema di Equivalenza Punto Fisso / Modelli:**
  Gli autori dimostrano che:
  $$\text{lfp}(T_P) = M_P$$

### Sezione 5: Operational Semantics (SLD-Resolution)
- Formalizzazione della procedura di dimostrazione per confutazione mediante risoluzione lineare con funzione di selezione per clausole definite (risoluzione SLD).
- **Teorema di Correttezza e Completezza:** Un atomo ground $A$ ha successo mediante risoluzione SLD da $P$ se e solo se $A \in M_P$.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Semantica della Belief Base:**
   La base di credenze di ogni agente *VESNAPRO* rappresenta un'interpretazione di Herbrand. La teoria di van Emden e Kowalski assicura che quando l'agente verifica le condizioni di contesto di un piano (`: belief(X, Y)`), la risposta calcolata dal motore inferenziale C++ coincide perfettamente con il modello minimo, senza ambiguità denotazionale.
2. **Determinismo e Consistenza Epistemica:**
   Grazie alla proprietà di intersezione dei modelli, la base di credenze non soffre delle oscillazioni e contraddizioni tipiche delle logiche non monotone generali: l'aggiunta di credenze positive garantisce la monotonicità della deduzione, permettendo al runtime C++ di indicizzare i predicati con array contigui ad alta velocità.
