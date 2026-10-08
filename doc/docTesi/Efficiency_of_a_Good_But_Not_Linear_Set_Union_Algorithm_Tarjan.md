# Efficiency of a Good But Not Linear Set Union Algorithm

**Autore:** Robert Endre Tarjan  
**Anno:** 1975  
**Rivista:** *Journal of the ACM (JACM)*, Vol. 22, Fascicolo 2, pp. 215–225  
**DOI / Link:** [10.1145/321879.321884](https://doi.org/10.1145/321879.321884)  
**File Associato:** `Efficiency_of_a_Good_But_Not_Linear_Set_Union_Algorithm_Tarjan.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Il problema della gestione di insiemi disgiunti (*Disjoint Set Union-Find*) è una delle strutture dati più fondamentali e pervasive dell'intera scienza dell'informazione, utilizzato in algoritmi su grafi (Kruskal per il Minimum Spanning Tree), analisi dei linguaggi formali, equivalenza di automi e unificazione logica. Nel 1975, Robert E. Tarjan pubblica questo capolavoro analitico in cui dimostra per la prima volta che, combinando due semplici euristiche locali (*Union-by-Rank* e *Path Compression*), la complessità temporale ammortizzata per operazione non è né lineare né logaritmica, ma è proporzionale a una funzione a crescita straordinariamente lenta: **l'inversa della funzione di Ackermann ($\alpha(m, n)$)**.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction and Problem Definition
- **Il Problema Set-Union:** Gestire una partizione di un insieme finito di $n$ elementi sotto una sequenza arbitraria di $m$ operazioni ($m \ge n$):
  - `Find(x)`: Identifica e restituisce l'elemento rappresentante della classe di equivalenza contenente $x$;
  - `Union(x, y)`: Fonde le classi di equivalenza rappresentate da $x$ e $y$ in un unico insieme disgiunto.
- **Rappresentazione ad Albero:** Ogni insieme disgiunto è rappresentato come un albero orientato verso l'alto; ogni nodo memorizza un puntatore al genitore (`parent[x]`), e la radice punta a se stessa agendo da rappresentante canonico dell'insieme.

### Sezione 2: The Two Fundamental Heuristics
Tarjan formalizza l'effetto congiunto delle due euristiche:
1. **Union-by-Rank (o Union-by-Size):**
   - Ogni radice memorizza un valore intero chiamato *rango* (*rank*), che rappresenta un limite superiore all'altezza dell'albero.
   - Quando si fondono due insiemi con radici $r_1$ e $r_2$: se $\text{rank}(r_1) < \text{rank}(r_2)$, $r_1$ diventa figlio di $r_2$; se i ranghi sono uguali, $r_1$ diventa figlio di $r_2$ e $\text{rank}(r_2)$ viene incrementato di 1.
   - Proprietà: L'altezza di qualsiasi albero di $k$ nodi è al più $\lfloor \log_2 k \rfloor$.
2. **Path Compression (Compressione di Cammino):**
   - Durante l'esecuzione di `Find(x)`, l'algoritmo risale l'albero per identificare la radice $r$.
   - Nel passo di ritorno, aggiorna i puntatori genitore di tutti i nodi visitati lungo il cammino impostandoli direttamente a $r$ (`parent[v] = r`).
   - Effetto: Appiattisce drasticamente la profondità dell'albero per tutte le successive operazioni di `Find`.

### Sezione 3: The Ackermann Function and its Inverse
Tarjan introduce formalmente la gerarchia di funzioni a crescita super-esponenziale $A(i, j)$:
- $A(0, x) = 2x$
- $A(i, 0) = 0$ per $i \ge 1$
- $A(i, 1) = 2$ per $i \ge 1$
- $A(i, x) = A(i-1, A(i, x-1))$ per $i \ge 1, x \ge 2$
- **La Funzione Inversa di Ackermann $\alpha(m, n)$:**
  Definita come:
  $$\alpha(m, n) = \min \{i \ge 1 \mid A(i, \lfloor m/n \rfloor) > \log_2 n\}$$
- Valori Pratici di $\alpha$: Poiché $A(4, 1) = 2^{65536}$ (un numero con circa 20.000 cifre decimali), per qualsiasi valore di $n$ immaginabile in ambito computazionale o astronomico, si ha categoricamente:
  $$\alpha(m, n) \le 4$$

### Sezione 4: The Time Complexity Analysis (Analisi di Ammortizzazione)
- Tarjan sviluppa un metodo innovativo di contabilità del potenziale (*potential method*):
  - Assegna un potenziale ai nodi in base al loro rango e al rango del loro genitore;
  - Dimostra che il costo totale di una sequenza di $m$ operazioni di `Find` e $n-1$ operazioni di `Union` su $n$ elementi è rigorosamente limitato da:
    $$T(m, n) = O(m \cdot \alpha(m, n))$$
  - Il costo medio ammortizzato per singola operazione è $O(\alpha(m, n))$, ovvero essenzialmente un tempo costante $O(1)$ nella pratica ingegneristica.

### Sezione 5: Lower Bounds and Optimality
- Tarjan dimostra inoltre che su modelli di calcolo basati su puntatori a puntatore (cell-probe / pointer machine), il limite $O(m \cdot \alpha(m, n))$ è asintoticamente stretto: non è possibile ottenere linearità pura perfetta su macchine a puntatori senza violare le proprietà di separazione degli insiemi.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **L'Infrastruttura di Binding Variabili in `UnionFind.hpp`:**
   Nel motore C++ di *VESNAPRO*, la gestione delle sostituzioni delle variabili logiche durante l'unificazione è basata esattamente sull'algoritmo di Tarjan:
   ```cpp
   uint32_t find(uint32_t x) {
       if (parent[x] != x) parent[x] = find(parent[x]); // Path Compression
       return parent[x];
   }
   void unite(uint32_t x, uint32_t y) {
       uint32_t rx = find(x), ry = find(y);
       if (rx != ry) {
           if (rank[rx] < rank[ry]) parent[rx] = ry;    // Union-by-Rank
           else if (rank[rx] > rank[ry]) parent[ry] = rx;
           else { parent[ry] = rx; rank[rx]++; }
       }
   }
   ```
2. **Determinismo Temporale a 60 FPS:**
   Grazie alla complessità $O(\alpha(N))$ garantita da Tarjan, il controllo di unificazione tra centinaia di credenze e piani non genera mai picchi di latenza (*frame spike*), operando a velocità di clock pura all'interno del ciclo di frame di Godot 4.
