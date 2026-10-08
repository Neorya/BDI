# Contributions to the Theory of Logic Programming

**Autori:** Krzysztof R. Apt e Maarten H. van Emden  
**Anno:** 1982  
**Rivista:** *Journal of the ACM (JACM)*, Vol. 29, Fascicolo 3, pp. 841–862  
**DOI / Link:** [10.1145/322326.322339](https://doi.org/10.1145/322326.322339)  
**File Associato:** `Contributions_to_the_Theory_of_Logic_Programming_Apt_vanEmden.pdf`

---

## 1. Obiettivo e Tesi Principale
In questo celeberrimo lavoro fondazionale, Apt e van Emden consolidano e unificano la teoria semantica della programmazione logica. Gli autori stabiliscono formalmente l'equivalenza fondamentale tra tre approcci semantici distinti: la **semantica dei modelli** (*Model-Theoretic Semantics*), la **semantica del punto fisso** (*Fixpoint Semantics*) e la **semantica operazionale** (*Operational / Proof-Theoretic Semantics*) per programmi a clausole di Horn definite.

---

## 2. Architettura e Concetti Chiave

### 2.1 L'Operatore di Conseguenza Immediata ($T_P$)
Per un programma logico $P$, gli autori definiscono l'operatore $T_P$ che mappa un'interpretazione di Herbrand $I$ in un'altra interpretazione:
$$T_P(I) = \{A \in B_P \mid \exists (A \leftarrow B_1, \dots, B_n) \in P \text{ tale che } \{B_1, \dots, B_n\} \subseteq I\}$$
dove $B_P$ è la base di Herbrand del programma.

### 2.2 Proprietà del Punto Fisso e Modello Minimo di Herbrand
1. **Monotonicità e Continuità:** $T_P$ è un operatore monotono e continuo secondo il reticolo completo delle interpretazioni di Herbrand ordinato per inclusione insiemistica ($\subseteq$).
2. **Teorema del Punto Fisso di Kleene:** Il minimo punto fisso di $T_P$, indicato con $\text{lfp}(T_P)$, è raggiungibile come limite della sequenza iterativa:
   $$\text{lfp}(T_P) = \bigcup_{n=0}^{\infty} T_P^n(\emptyset) = T_P \uparrow \omega$$
3. **Equivalenza Fondamentale:** Viene dimostrato che il modello minimo di Herbrand $M_P$ coincide esattamente con:
   $$M_P = \bigcap \{M \mid M \text{ è modello di } P\} = \text{lfp}(T_P) = \{A \in B_P \mid P \vdash_{SLD} A\}$$

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Consistenza della Base di Credenze:** La base di credenze di un agente AgentSpeak(L) è un insieme di clausole di Horn. La semantica del punto fisso di Apt e van Emden garantisce la correttezza formale delle interrogazioni logiche effettuate dalle guardie dei piani (`Context`).
2. **Valutazione Statica e Chiusura Monotona:** In *VESNAPRO C++*, la consultazione delle credenze non-ground e la valutazione delle regole logiche si basano sulla garanzia che la deduzione coincida con il modello minimo, permettendo indicizzazioni statiche che accelerano la query evaluation nel runtime.
