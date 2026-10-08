# An Efficient Unification Algorithm

**Autori:** Alberto Martelli e Ugo Montanari  
**Anno:** 1982  
**Rivista:** *ACM Transactions on Programming Languages and Systems (TOPLAS)*, Vol. 4, Fascicolo 2, pp. 258–282  
**DOI / Link:** [10.1145/357162.357169](https://doi.org/10.1145/357162.357169)  
**File Associato:** `An_Efficient_Unification_Algorithm_Martelli_Montanari.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 1982, gli scienziati italiani Alberto Martelli e Ugo Montanari (Università di Pisa) pubblicano su TOPLAS uno dei contributi più brillanti e influenti nella storia dell'informatica. Essi identificano la causa primaria dell'inefficienza dell'algoritmo di Robinson: considerare l'unificazione come una sequenza di sostituzioni sintattiche applicate a catena provoca la duplicazione esponenziale di sotto-termini condivisi. Martelli e Montanari riformulano il problema come la **risoluzione algebrica di un sistema di equazioni e multi-equazioni**, introducendo un algoritmo basato su grafi che riduce la complessità a quasi-lineare $O(n \cdot G(n))$, con una compattezza e semplicità implementativa straordinarie.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction
- **Il Paradosso di Robinson:** Perché l'unificazione ingenua esplode esponenzialmente? Gli autori mostrano l'esempio classico di termini come $f(x_1, x_2, \dots, x_n)$ e $f(g(x_0, x_0), g(x_1, x_1), \dots)$, in cui la stringa finale dell'unificatore ha dimensione $2^n$.
- **L'Alternativa Basata su Grafi:** Se i termini sono memorizzati come grafi orientati aciclici (DAG) con nodi condivisi, la dimensione fisica in memoria rimane strettamente lineare.

### Sezione 2: Unification as the Solution of a Set of Equations
Martelli e Montanari formalizzano l'unificazione non come una funzione procedurale su stringhe, ma come la trasformazione di un insieme di equazioni $E = \{s_1 = t_1, \dots, s_k = t_k\}$ in una forma risolta equivalente mediante l'applicazione non deterministica di 6 regole:
1. **Decomposizione (Term Reduction):**
   $$f(u_1, \dots, u_m) = f(v_1, \dots, v_m) \implies \{u_1 = v_1, \dots, u_m = v_m\}$$
2. **Clash Failure:**
   $$f(u_1, \dots, u_m) = g(v_1, \dots, v_p) \implies \text{Fallimento immediato se } f \neq g \text{ o } m \neq p$$
3. **Cancellazione Tautologie (Variable Deletion):**
   $$x = x \implies \emptyset$$
4. **Scambio (Variable Swap):**
   $$t = x \implies x = t \quad \text{se } t \text{ non è una variabile}$$
5. **Eliminazione Variabile (Variable Elimination):**
   Se $x = t$ e $x$ compare in altre equazioni di $E$, sostituisci tutte le occorrenze di $x$ con $t$ (richiede che $x \notin \text{vars}(t)$).
6. **Occur-Check Failure:**
   $$x = t \implies \text{Fallimento se } x \in \text{vars}(t) \text{ e } x \neq t$$

### Sezione 3: A New Unification Algorithm Based on Multiequations
- **Definizione di Multi-Equazione:** Per evitare di applicare sostituzioni fisiche ripetute, una multi-equazione raggruppa una classe di equivalenza di termini:
  $$V = M$$
  dove $V$ è un insieme non vuoto di variabili e $M$ è un multinsieme di termini non-variabile.
- **Sistemi di Multi-Equazioni:** Un sistema è un insieme di multi-equazioni in cui ogni variabile compare al più in un insieme $V$.
- **Operazioni Fondamentali:**
  - *Merge di Multi-Equazioni:* Fusione delle classi di equivalenza quando due variabili appartenenti a multi-equazioni distinte devono essere unificate;
  - *Compattezza dei Termini:* Verifica che per ogni multi-equazione $V = M$, tutti i termini in $M$ abbiano lo stesso funtore principale ed arità.

### Sezione 4: Efficient Multiequation Selection
- Martelli e Montanari dimostrano che l'efficienza dell'algoritmo dipende dall'ordine in cui le multi-equazioni vengono selezionate per la decomposizione.
- Utilizzando un grafo di dipendenza tra variabili e applicando l'algoritmo per la ricerca delle componenti fortemente connesse (o ordinamento topologico), è possibile decomporre le multi-equazioni garantendo che l'occur-check venga eseguito una sola volta alla fine della computazione anziché ad ogni passo intermedio.

### Sezione 5: Complexity Analysis
- Gli autori analizzano formalmente i limiti computazionali:
  - Lo spazio occupato è strettamente $O(n)$, dove $n$ è la dimensione iniziale delle espressioni;
  - Il tempo di esecuzione nel caso pessimo è limitato da $O(n \cdot G(n))$, dove $G(n)$ cresce più lentamente del logaritmo, rendendo l'algoritmo quasi-lineare e incredibilmente rapido nella pratica.

### Sezione 6: Implementation
- Descrizione delle strutture dati implementative basate su puntatori e array di record, fornendo lo pseudocodice dettagliato per la manipolazione efficiente dei puntatori nei DAG.

### Sezione 7: Comparisons with Other Algorithms
- Confronto critico con l'algoritmo lineare di Paterson e Wegman (1978): Martelli e Montanari evidenziano che l'algoritmo di Paterson e Wegman possiede costanti nascoste elevate dovute alla manutenzione complessa delle liste topologiche; il loro algoritmo multiequazionale risulta significativamente più rapido e semplice per le espressioni di taglia reale incontrate nella programmazione logica.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Struttura delle Regole di Unificazione in `Unify.hpp`:**
   Le regole di trasformazione di Martelli-Montanari (Decomposizione con *Early Exit* su mismatch di funtore, eliminazione tautologie, orientamento $x = t$) sono state tradotte direttamente nelle funzioni C++ del nostro motore inferenziale.
2. **Unificazione senza Copia Strutturale:**
   La genialità di Martelli e Montanari nel raggruppare variabili in classi di equivalenza è implementata nel nostro engine C++ associando le multi-equazioni alla struttura Disjoint-Set: unificare due termini non alloca memoria sull'heap, ma fonde le etichette delle variabili rappresentanti in tempo costante.
