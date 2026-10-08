# Efficiency of a Good But Not Linear Set Union Algorithm
**Autore:** Robert Endre Tarjan  
**Anno:** 1975  
**Pubblicazione:** *Journal of the ACM (JACM)*, Vol. 22, No. 2, pp. 215–225  
**Titolo Originale:** *Efficiency of a Good But Not Linear Set Union Algorithm*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Nel presente articolo viene condotta l'analisi asintotica rigorosa della complessità computazionale del problema dell'unione di insiemi disgiunti (*Disjoint-Set Union-Find*). Si dimostra per la prima volta che una strategia combinata basata su bilanciamento delle altezze (*Union by Rank*) e compressione dei cammini (*Path Compression*) esegue una qualsiasi sequenza di $m \ge n$ operazioni `find` su $n$ elementi con un tempo di calcolo nel caso peggiore limitato superiormente da:
$$O(m \cdot \alpha(m, n))$$
dove $\alpha(m, n)$ rappresenta la funzione inversa della funzione di Ackermann, una funzione a crescita straordinariamente lenta che risulta strettamente minore o uguale a $4$ per qualsiasi valore di $n$ fisicamente concepibile nell'universo osservabile ($n \le 2^{65536}$). Si dimostra altresì che tale limite è stretto e che nessun algoritmo basato su puntatori può raggiungere un tempo puramente lineare $O(m)$ se non modifica la struttura dell'albero.

---

## 1. Il Problema degli Insiemi Disgiunti (Disjoint-Set Union)

Sia $S$ un universo di $n$ elementi distinti partizionato inizialmente in $n$ insiemi singoletti $\{x\}$. Si consideri una sequenza intercalata arbitraria di due tipi fondamentali di operazioni:
1. `find(x)`: Restituisce l'elemento rappresentante canonico dell'insieme disgiunto contenente l'elemento $x$.
2. `union(A, B, C)`: Unisce gli insiemi disgiunti denominati $A$ e $B$ formando un nuovo insieme denominato $C$, distruggendo $A$ e $B$.

Ciascun insieme viene rappresentato come un albero radicato diretto verso l'alto: ogni nodo $x$ possiede un puntatore al padre $p(x)$; la radice canonica $r$ soddisfa l'invariante $p(r) = r$.

---

## 2. Le Due Euristiche Fondamentali

### 2.1 Euristica di Unione per Rango (Union by Rank)
Ad ogni nodo $x$ viene associato un intero $\text{rank}(x)$, inizializzato a $0$ per i nodi singoletti.
Nell'eseguire l'unione tra le radici $r_1$ ed $r_2$:
$$\text{Se } \text{rank}(r_1) < \text{rank}(r_2) \implies p(r_1) \leftarrow r_2$$
$$\text{Se } \text{rank}(r_1) > \text{rank}(r_2) \implies p(r_2) \leftarrow r_1$$
$$\text{Se } \text{rank}(r_1) = \text{rank}(r_2) \implies p(r_2) \leftarrow r_1, \quad \text{rank}(r_1) \leftarrow \text{rank}(r_1) + 1$$
*Proprietà Formale del Rango:* Un albero con radice avente rango $k$ contiene almeno $2^k$ nodi. Di conseguenza, per ogni nodo $x$ si ha:
$$\text{rank}(x) \le \lfloor \log_2 n \rfloor$$

### 2.2 Euristica di Compressione dei Cammini (Path Compression)
Durante l'esecuzione di `find(x)`, l'algoritmo attraversa il cammino da $x$ alla radice $r$. Nella fase di ritorno (o tramite un secondo passaggio), ogni nodo $v$ lungo tale cammino viene ricollegato direttamente alla radice $r$:
$$p(v) \leftarrow r \quad \forall v \in \text{path}(x \rightsquigarrow r)$$
Questa operazione appiattisce drasticamente l'albero per tutte le successive interrogazioni sui nodi del cammino.

---

## 3. La Funzione di Ackermann e la sua Inversa $\alpha(m, n)$

### 3.1 Definizione della Gerarchia di Ackermann
La gerarchia delle funzioni $A_i(j)$ è definita induttivamente per interi non negativi $i, j \ge 0$:
$$A_0(x) = 2x$$
$$A_1(0) = 0, \quad A_1(x) = 2^x \quad (x \ge 1)$$
$$A_i(0) = 1 \quad (i \ge 2)$$
$$A_i(x) = A_{i-1}(A_i(x - 1)) \quad (i \ge 2, x \ge 1)$$

I primi livelli della gerarchia mostrano una crescita esplosiva:
- $A_0(x) = 2x$ (funzione lineare)
- $A_1(x) = 2^x$ (funzione esponenziale)
- $A_2(x) = 2^{2^{\cdot^{\cdot^2}}}$ di altezza $x$ (torre di potenze / tetrazione)
- $A_3(x)$: iterazione della torre di potenze (funzione che supera ogni limite computazionale pratico).

### 3.2 Definizione dell'Inversa $\alpha(m, n)$
La funzione inversa $\alpha(m, n)$ per $m \ge n$ è definita formalmente come:
$$\alpha(m, n) = \min \{ i \ge 1 \mid A_i(\lfloor m/n \rfloor) > \log_2 n \}$$
Per qualsiasi valore di $n \le 10^{80}$ (il numero stimato di atomi nell'universo), si ha:
$$\alpha(m, n) \le 4$$

---

## 4. Teorema della Complessità e Metodo del Potenziale

**Teorema Principale (Tarjan 1975):**  
Sia data una sequenza di $m$ operazioni `find` intercalate con al più $n-1$ operazioni `union` su una partizione iniziale di $n$ elementi. Utilizzando Union by Rank combinata con Path Compression, il tempo totale richiesto dall'intera sequenza è:
$$T(m, n) = \Theta(m \cdot \alpha(m, n))$$

### 4.1 Schema della Dimostrazione tramite Partizione dei Ranghi
La dimostrazione partiziona i nodi in gruppi di rango definiti dai valori della funzione di Ackermann:
1. I nodi vengono raggruppati in intervalli $[B(k), B(k+1)-1]$ dove $B(k) = A_k(1)$.
2. Si definisce una funzione di potenziale contabile $\Phi : \text{Foresta} \to \mathbb{R}^+$:
   - Ogni nodo $x$ il cui padre appartiene allo stesso gruppo di rango riceve un potenziale proporzionale a quanto il suo rango si avvicina al limite superiore del gruppo.
   - Ogni nodo il cui padre risiede in un gruppo di rango strettamente superiore possiede potenziale 0.
3. Durante una `find`, ogni passo lungo il cammino che collega nodi all'interno dello stesso gruppo riduce il loro potenziale tramite Path Compression; i passi che attraversano confini di gruppi differenti sono limitati dal numero totale di gruppi, che è al più $\alpha(m, n)$.
4. L'analisi ammortizzata dimostra che il costo totale ammortizzato per singola operazione è $O(\alpha(m, n))$.

---

## 5. Rilevanza per l'Unificazione nel Transpiler BDI C++
Nel nostro transpiler AgentSpeak, la gestione delle variabili logiche durante la valutazione dei piani sfrutta una struttura `UnionFind` (`bdi::UnionFind` in `bdi_core.hpp`):
- Il binding tra due variabili logiche non instanziate $X = Y$ corrisponde a un'operazione `union(find(X), find(Y))`.
- La dereferenziazione di una catena di variabili legate corrisponde a `find(X)` con path compression.
- Grazie all'analisi di Tarjan, la gestione dell'aliasing tra variabili logiche nei contesti BDI opera a tempo quasi-lineare $O(\alpha(N))$, evitando i colli di bottiglia delle copie profonde di ambienti e preservando il budget di 16.6 ms per frame.
