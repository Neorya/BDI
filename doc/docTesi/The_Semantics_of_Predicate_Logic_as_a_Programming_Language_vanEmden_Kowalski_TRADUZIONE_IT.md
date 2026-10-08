# The Semantics of Predicate Logic as a Programming Language
**Autori:** M. H. van Emden, R. A. Kowalski  
**Anno:** 1976  
**Pubblicazione:** *Journal of the ACM (JACM)*, Vol. 23, No. 4, pp. 733–742  
**Titolo Originale:** *The Semantics of Predicate Logic as a Programming Language*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Nel presente lavoro pionieristico viene definita la semantica formale della logica dei predicati del primo ordine quando essa viene impiegata come linguaggio di programmazione. Si dimostra l'equivalenza fondamentale tra tre approcci semantici distinti:
1. La **semantica teorico-modellistica** basata sulla nozione di modello di Herbrand minimo;
2. La **semantica di punto fisso** basata sull'operatore di trasformazione di insiemi di enunciati di van Emden-Kowalski;
3. La **semantica operazionale** basata sulla teoria della dimostrazione e sulla risoluzione SLD.

L'accordo perfetto tra queste tre formulazioni fornisce il fondamento matematico rigoroso per la correttezza, la completezza e la terminazione dei programmi logici espressi in clausole di Horn definite.

---

## 1. Clausole di Horn e Programmi Logici Definiti

Un programma logico è un insieme finito di clausole di Horn definite. Una clausola definita è una formula disgiuntiva del primo ordine avente esattamente un letterale positivo (la testa della clausola):
$$A \lor \neg B_1 \lor \neg B_2 \lor \dots \lor \neg B_n \quad (n \ge 0)$$
convenzionalmente riscritta nella notazione ad implicazione logica:
$$A \leftarrow B_1 \land B_2 \land \dots \land B_n$$
dove $A$ è la testa (*head*) e $B_1, \dots, B_n$ costituiscono il corpo (*body*). Se $n = 0$, la clausola $A \leftarrow \top$ è un fatto assiomatico unitario.

Un goal (o query) è una clausola priva di letterali positivi:
$$\leftarrow A_1 \land \dots \land A_m$$
che denota l'intenzione di confutare la negazione della congiunzione dei sotto-obiettivi mediante reductio ad absurdum.

---

## 2. Semantica Teorico-Modellistica e Modello di Herbrand

### 2.1 Universo e Base di Herbrand
Sia $P$ un programma logico definito.
- L'**Universo di Herbrand** $U_P$ è l'insieme di tutti i termini ground (privi di variabili) costruibili a partire dai simboli di costante ed i simboli di funzione presenti in $P$. (Se $P$ non contiene costanti, si introduce una costante arbitraria $a$).
- La **Base di Herbrand** $B_P$ è l'insieme di tutti gli atomi ground della forma $p(t_1, \dots, t_k)$, dove $p$ è un simbolo di predicato presente in $P$ e ciascun $t_i \in U_P$.

### 2.2 Interpretazioni e Modelli di Herbrand
Un'**interpretazione di Herbrand** $I$ per $P$ è un sottoinsieme della Base di Herbrand ($I \subseteq B_P$), interpretato come l'insieme di tutti gli atomi ground assegnati al valore di verità Vero.
Un'interpretazione $I$ è un **modello** di $P$ (denotato $I \models P$) se e solo se, per ogni clausola ground $A \leftarrow B_1, \dots, B_n$ ottenuta come istanza di una clausola in $P$:
$$\{B_1, \dots, B_n\} \subseteq I \implies A \in I$$

### 2.3 Teorema dell'Intersezione dei Modelli
**Teorema 1:** Se $M_1$ e $M_2$ sono modelli di Herbrand per $P$, allora la loro intersezione $M_1 \cap M_2$ è anch'essa un modello di Herbrand per $P$.  
*Dimostrazione:* Sia $A \leftarrow B_1, \dots, B_n$ un'istanza ground di una clausola in $P$. Se $\{B_1, \dots, B_n\} \subseteq M_1 \cap M_2$, allora $\{B_1, \dots, B_n\} \subseteq M_1$ e $\{B_1, \dots, B_n\} \subseteq M_2$. Poiché $M_1$ e $M_2$ sono modelli, segue che $A \in M_1$ e $A \in M_2$, e di conseguenza $A \in M_1 \cap M_2$. $\blacksquare$

### 2.4 Il Modello di Herbrand Minimo $M_P$
Poiché l'intera Base di Herbrand $B_P$ è banalmente un modello di $P$, la classe di tutti i modelli di Herbrand è non vuota. Definiamo:
$$M_P = \bigcap \{ M \subseteq B_P \mid M \models P \}$$
$M_P$ costituisce il **minimo modello di Herbrand** di $P$ rispetto all'inclusione insiemistica, e caratterizza esattamente l'insieme di tutte le conseguenze logiche ground di $P$:
$$M_P = \{ A \in B_P \mid P \models A \}$$

---

## 3. Semantica di Punto Fisso: L'Operatore $T_P$

### 3.1 Definizione dell'Operatore di Conseguenza Immediata
Sia $\mathcal{P}(B_P)$ l'insieme delle parti della Base di Herbrand, costituente un reticolo completo rispetto all'ordinamento di inclusione $\subseteq$.
L'operatore di van Emden-Kowalski $T_P : \mathcal{P}(B_P) \to \mathcal{P}(B_P)$ è definito formalmente come:
$$T_P(I) = \{ A \in B_P \mid \exists (A \leftarrow B_1, \dots, B_n) \in \text{ground}(P) \text{ con } \{B_1, \dots, B_n\} \subseteq I \}$$

### 3.2 Monotonia e Continuità
**Teorema 2:** L'operatore $T_P$ è:
1. **Monotono**: $I_1 \subseteq I_2 \implies T_P(I_1) \subseteq T_P(I_2)$.
2. **Continuo secondo Scott**: Per ogni catena infinita non decrescente di interpretazioni $I_0 \subseteq I_1 \subseteq I_2 \subseteq \dots$, si ha:
$$T_P\left( \bigcup_{i=0}^\infty I_i \right) = \bigcup_{i=0}^\infty T_P(I_i)$$
*Dimostrazione:* Poiché ogni clausola ha un numero finito di premesse nel corpo ($n$ finito), se tutti i $B_1, \dots, B_n$ appartengono all'unione $\bigcup I_i$, deve esistere un indice finito $k$ tale che $\{B_1, \dots, B_n\} \subseteq I_k$. Di conseguenza $A \in T_P(I_k)$, il che prova la continuità. $\blacksquare$

### 3.3 Caratterizzazione del Minimo Punto Fisso
In virtù del Teorema del Punto Fisso di Kleene, ogni operatore continuo su un reticolo completo possiede un minimo punto fisso, denotato $lfp(T_P)$, calcolabile tramite iterazione transfinita a partire dall'insieme vuoto $\emptyset$:
$$T_P \uparrow 0 = \emptyset$$
$$T_P \uparrow (k+1) = T_P(T_P \uparrow k)$$
$$lfp(T_P) = T_P \uparrow \omega = \bigcup_{k=0}^\infty T_P \uparrow k$$

---

## 4. Teorema di Equivalenza Fondamentale

**Teorema 3 (Equivalenza tra Modello Minimo, Punto Fisso e Risoluzione):**  
Per ogni programma logico definito $P$, i seguenti tre insiemi coincidono:
1. Il minimo modello di Herbrand: $M_P$;
2. Il minimo punto fisso dell'operatore di conseguenza immediata: $lfp(T_P) = T_P \uparrow \omega$;
3. Il successo ground della risoluzione SLD: l'insieme degli atomi ground $A \in B_P$ per cui esiste una confutazione SLD a partire da $\leftarrow A$.

$$M_P = lfp(T_P) = \{ A \in B_P \mid P \cup \{\neg A\} \vdash_{\text{SLD}} \square \}$$

---

## 5. Rilevanza Architetturale per il Reasoning BDI
Nel transpiler e nel core C++, la base di credenze (`BeliefBase`) opera secondo una semantica assimilabile a $T_P \uparrow \omega$:
- Le credenze atomiche rappresentano i fatti di base $T_P \uparrow 0$.
- Le regole di inferenza e i contesti dei piani (`Plan::context`) valutano formule logiche su clausole definite, garantendo che le unificazioni convergano al punto fisso minimale senza generare stati inconsistenti.
