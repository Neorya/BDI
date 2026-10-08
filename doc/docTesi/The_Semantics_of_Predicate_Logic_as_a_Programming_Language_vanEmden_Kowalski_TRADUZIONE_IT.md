# La Semantica della Logica dei Predicati come Linguaggio di Programmazione
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *The Semantics of Predicate Logic as a Programming Language*  
**Autori:** Maarten H. van Emden e Robert A. Kowalski  
**Affiliazioni:** University of Waterloo (Canada) e Imperial College London (UK)  
**Pubblicazione:** *Journal of the ACM (JACM)*, Vol. 23, No. 4, pp. 733–742, Ottobre 1976.  
**DOI:** 10.1145/321978.321991  

---

### Nota Introduttiva del Traduttore
Questo lavoro congiunto di Maarten van Emden e Robert Kowalski ha fornito la solida impalcatura matematica teorica della programmazione logica. Gli autori definiscono le tre semantiche canoniche dei programmi a clausole di Horn: la **semantica dei modelli** (teoria dei modelli di Herbrand), la **semantica di punto fisso** (tramite l'operatore continuo $T_P$) e la **semantica operazionale** (basata sulla deduzione SLD). Il risultato cardinale del paper è la dimostrazione della loro perfetta equivalenza formale.

---

### Abstract
In questo articolo stabiliamo le fondamenta semantiche per l'uso della logica dei predicati come linguaggio di programmazione. Per un programma logico costituito da clausole di definite di Horn, definiamo tre nozioni semantiche indipendenti: (1) una semantica della teoria dei modelli basata sulle interpretazioni di Herbrand e sull'esistenza di un unico Modello Minimo; (2) una semantica di punto fisso derivata dall'iterazione di un operatore monotono continuo $T_P$ su reticoli completi; (3) una semantica operazionale derivata dalla risoluzione lineare guidata da query (risoluzione SLD). Dimostriamo il teorema fondamentale secondo cui queste tre semantiche coincidono perfettamente, stabilendo la correttezza e la completezza della programmazione logica.

---

### 1. Introduzione (Introduction)
Nei linguaggi formali, comprendere il significato esatto di un programma richiede una semantica rigorosa. Nei linguaggi funzionali o imperativi, si impiegano tradizionalmente la semantica operazionale, assiomatica (Hoare) o denotazionale (Scott-Strachey).
Nei programmi logici a clausole di Horn, la natura matematica intrinseca delle formule del primo ordine consente una formulazione straordinariamente elegante: non è necessario postulare complessi domini di continuità astratti, poiché la semantica emerge direttamente dalle proprietà algebriche dell'Universo e della Base di Herbrand.

---

### 2. Universo di Herbrand e Semantica dei Modelli (Model-Theoretic Semantics)

#### 2.1 Universo e Base di Herbrand
Sia $P$ un programma logico (un insieme finito di clausole di Horn definite $A \leftarrow B_1, \dots, B_n$).
- L'**Universo di Herbrand** $U_P$ è l'insieme di tutti i termini ground (privi di variabili) costruibili utilizzando le costanti e i simboli funzionali che compaiono in $P$. (Se $P$ non contiene costanti, si introduce una costante arbitraria $a$).
- La **Base di Herbrand** $B_P$ è l'insieme di tutti gli atomi predicativi ground $p(t_1, \dots, t_k)$ dove $p$ è un predicato in $P$ e $t_1, \dots, t_k \in U_P$.
- Un'**Interpretazione di Herbrand** $I$ per $P$ è un sottoinsieme della Base di Herbrand: $I \subseteq B_P$. Gli atomi appartenenti a $I$ sono interpretati come veri, quelli non appartenenti a $I$ come falsi.

#### 2.2 Proprietà di Intersezione dei Modelli e Modello Minimo
Un'interpretazione $I$ è un **Modello** per $P$ ($I \models P$) se per ogni clausola ground istanziata $A \leftarrow B_1, \dots, B_n$ di $P$, qualora $\{ B_1, \dots, B_n \} \subseteq I$, allora anche $A \in I$.
- **Teorema di Intersezione dei Modelli:** Se $\{ M_j \}_{j \in J}$ è una famiglia non vuota di modelli di Herbrand per $P$, allora la loro intersezione insiemistica:
  $$M = \bigcap_{j \in J} M_j$$
  è anch'essa un modello di Herbrand per $P$.
- **Il Modello Minimo di Herbrand ($M_P$):** Poiché l'intera Base di Herbrand $B_P$ è banalmente un modello di $P$, l'intersezione di *tutti* i modelli di Herbrand di $P$ forma un unico modello minimale:
  $$M_P = \bigcap \{ M \subseteq B_P \mid M \models P \}$$
  $M_P$ rappresenta l'insieme di tutti e soli i fatti ground logicamente implicati da $P$.

---

### 3. Semantica di Punto Fisso e l'Operatore di van Emden-Kowalski (Fixpoint Semantics)

#### 3.1 Il Reticolo Completo $(\mathcal{P}(B_P), \subseteq)$
L'insieme delle parti della Base di Herbrand $\mathcal{P}(B_P)$, ordinato per inclusione insiemistica $\subseteq$, costituisce un reticolo completo con elemento minimo $\emptyset$ ed elemento massimo $B_P$.

#### 3.2 L'Operatore di Conseguenza Immediata $T_P$
van Emden e Kowalski definiscono la mappa di trasformazione $T_P: \mathcal{P}(B_P) \to \mathcal{P}(B_P)$ come:
$$T_P(I) = \{ A \in B_P \mid \text{esiste un'istanza ground } (A \leftarrow B_1, \dots, B_n) \text{ di una clausola in } P \text{ tale che } \{ B_1, \dots, B_n \} \subseteq I \}$$

#### 3.3 Continuità e Minimo Punto Fisso
Gli autori dimostrano che:
1. $T_P$ è **monotono**: $I_1 \subseteq I_2 \implies T_P(I_1) \subseteq T_P(I_2)$.
2. $T_P$ è **finitario e continuo** secondo Scott: per ogni catena diretta di interpretazioni $I_0 \subseteq I_1 \subseteq \dots$, si ha:
   $$T_P\left( \bigcup_{i=0}^\infty I_i \right) = \bigcup_{i=0}^\infty T_P(I_i)$$
3. In base al Teorema del Punto Fisso di Kleene, $T_P$ ammette un **Minimo Punto Fisso** denotato con $\text{lfp}(T_P)$, calcolabile per iterazione a partire dall'insieme vuoto:
   $$T_P \uparrow 0 = \emptyset$$
   $$T_P \uparrow (k+1) = T_P(T_P \uparrow k)$$
   $$\text{lfp}(T_P) = T_P \uparrow \omega = \bigcup_{k=0}^\infty T_P \uparrow k$$

---

### 4. Equivalenza delle Tre Semantiche (The Equivalence Theorem)
van Emden e Kowalski enunciano e dimostrano il teorema cardinale di equivalenza:

$$\text{Per ogni programma di clausole di Horn } P, \quad M_P = \text{lfp}(T_P) = \text{Success-Set}(P)$$

dove:
- $M_P$ è il Modello Minimo della teoria dei modelli;
- $\text{lfp}(T_P)$ è il Minimo Punto Fisso dell'operatore continuo;
- $\text{Success-Set}(P)$ è l'insieme di tutti gli atomi ground $A \in B_P$ per cui esiste una derivazione per risoluzione SLD che termina con successo con la clausola vuota $\Box$.

Questo risultato dimostra in modo ineccepibile che:
- La deduzione operazionale della macchina di calcolo (SLD) è sia **corretta** (deriva solo verità appartenenti al modello minimo) sia **completa** (è in grado di derivare qualsiasi verità implicata dal programma).
