# An Efficient Unification Algorithm

**Autori:** Alberto Martelli e Ugo Montanari  
**Anno:** 1982  
**Rivista:** *ACM Transactions on Programming Languages and Systems (TOPLAS)*, Vol. 4, Fascicolo 2, pp. 258–282  
**DOI / Link:** [10.1145/357162.357169](https://doi.org/10.1145/357162.357169)  
**File Associato:** `An_Efficient_Unification_Algorithm_Martelli_Montanari.pdf`

---

## 1. Obiettivo e Tesi Principale
Martelli e Montanari riformulano il problema dell'unificazione non come una sequenza di sostituzioni sintattiche (modello Robinson), bensì come la **risoluzione di un insieme di equazioni multiequazionali** operante su strutture a grafo orientato aciclico (DAG). Il paper introduce un algoritmo di unificazione quasi-lineare $O(n \cdot G(n))$ (dove $G(n)$ cresce più lentamente di $\log n$) che abbatte drasticamente il costo sia temporale che spaziale, garantendo la compattezza dei termini condivisi.

---

## 2. Architettura e Concetti Chiave

### 2.1 Riformulazione ad Insieme di Equazioni
L'unificazione consiste nel trasformare un insieme iniziale di equazioni $E = \{s_1 = t_1, \dots, s_k = t_k\}$ in una forma risolta equivalente mediante l'applicazione non deterministica di 6 regole di trasformazione:
1. **Term Reduction (Decomposizione):**
   $$f(u_1, \dots, u_m) = f(v_1, \dots, v_m) \implies \{u_1 = v_1, \dots, u_m = v_m\}$$
2. **Clash Failure:**
   $$f(\dots) = g(\dots) \implies \text{Fallimento (simboli costruttori differenti)}$$
3. **Variable Deletion:**
   $$x = x \implies \emptyset \quad \text{(eliminazione delle tautologie)}$$
4. **Variable Swap:**
   $$t = x \implies x = t \quad \text{se } t \text{ non è una variabile}$$
5. **Variable Elimination:**
   Se $x = t$ e $x$ compare altrove in $E$, sostituisci $x$ con $t$ in tutte le altre equazioni (richiede check $x \notin \text{vars}(t)$).

### 2.2 Struttura a Multi-Equazioni e Condivisione dei Grafi (DAG)
Per evitare l'esplosione esponenziale della memoria:
- I termini sono rappresentati come nodi di un grafo;
- Le variabili appartenenti alla medesima classe di equivalenza sono raggruppate in una **multi-equazione** $V = M$, dove $V$ è un insieme di variabili e $M$ è un insieme di termini non-variabile;
- L'algoritmo effettua l'unione di multi-equazioni e controlla l'aciclicità del grafo per prevenire infiniti ciclici (*occur-check* ottimizzato a fine computazione).

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Decomposizione Strutturale dei Termini in C++:** Il motore di pattern matching in *VESNAPRO C++* adotta la logica di decomposizione ricorsiva (*Term Reduction*) di Martelli-Montanari: se i predicati o i funtori non coincidono per nome e arità, l'unificazione fallisce immediatamente prima di valutare gli argomenti (*Early Exit*).
2. **Classi di Equivalenza:** L'idea di manipolare classi di equivalenza tra variabili è alla base del nostro unificatore Union-Find, che raggruppa variabili legate nello stesso set evitando la copia fisica delle strutture termiche.
