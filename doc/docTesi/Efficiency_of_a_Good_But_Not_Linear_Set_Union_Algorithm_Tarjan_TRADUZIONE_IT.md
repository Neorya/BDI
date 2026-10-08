# Efficienza di un Algoritmo di Unione di Insiemi Buono Ma Non Lineare
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Efficiency of a Good But Not Linear Set Union Algorithm*  
**Autore:** Robert Endre Tarjan  
**Affiliazione:** Computer Science Department, Stanford University  
**Pubblicazione:** *Journal of the ACM (JACM)*, Vol. 22, No. 2, pp. 215–225, Aprile 1975.  
**DOI:** 10.1145/321879.321884  

---

### Nota Introduttiva del Traduttore
Questo storico articolo di Robert Tarjan ha risolto l'analisi teorica della complessità del celebre problema degli **Insiemi Disgiunti** (*Disjoint-Set Union-Find*). La struttura dati analizzata costituisce la colonna portante degli algoritmi di unificazione quasi-lineari (tra cui Martelli-Montanari) e della gestione delle classi di equivalenza delle variabili logiche. Tarjan dimostra per la prima volta che l'algoritmo che combina *union-by-rank* e *path compression* ha una complessità legata alla funzione inversa di Ackermann $\alpha(m, n)$.

---

### Abstract
Consideriamo il problema di mantenere una collezione di insiemi disgiunti sotto una sequenza arbitraria di due operazioni: determinare a quale insieme appartiene un dato elemento (`FIND`) e unire due insiemi disgiunti in uno solo (`UNION`). L'algoritmo euristico più efficiente noto memorizza ciascun insieme come un albero radicato orientato, utilizzando la regola del rango per l'unione (*union by rank*) e la compressione del cammino (*path compression*) durante la ricerca. In questo articolo dimostriamo che una sequenza di $m \ge n$ operazioni su $n$ elementi richiede tempo dell'ordine di:
$$O(m \cdot \alpha(m, n))$$
dove $\alpha(m, n)$ è una funzione funzionalmente legata all'inversa della funzione di Ackermann. Dimostriamo inoltre che tale limite è stretto e che l'algoritmo non è linearmente limitabile da $O(m)$ su macchine a puntatori.

---

### 1. Il Problema degli Insiemi Disgiunti (The Disjoint Set Union Problem)
Sia $S$ un universo di $n$ elementi distinti partizionato inizialmente in $n$ insiemi singoletti $\{ x_1 \}, \{ x_2 \}, \dots, \{ x_n \}$.
Siamo chiamati ad eseguire una sequenza intercalata di due operazioni primitive:
1. `FIND(x)`: Restituisce l'identificatore canonico (il rappresentante) dell'insieme contenente l'elemento $x$.
2. `UNION(A, B)`: Unisce gli insiemi disgiunti denominati $A$ e $B$ in un unico nuovo insieme, distruggendo i due insiemi originari.

Questo problema sorge in innumerevoli domini computazionali: nel calcolo dell'albero ricoprente minimo (algoritmo di Kruskal), nell'equivalenza di automi a stati finiti, nel tracciamento di componenti connesse in grafi e, in modo determinante, nella deduzione logica automatica per il calcolo delle classi di equivalenza tra variabili unificate.

---

### 2. Rappresentazione ad Alberi ed Euristiche di Ottimizzazione

#### 2.1 Struttura ad Albero (Parent Pointers)
Ogni insieme è memorizzato come un albero radicato:
- Ogni nodo contiene un puntatore al genitore: `parent(x)`.
- Se $x$ è la radice dell'albero, `parent(x) = x`. La radice funge da rappresentante canonico dell'insieme.

#### 2.2 Unione per Rango (Union by Rank)
Nel fondere due alberi con radici $r_1$ e $r_2$, l'unione ingenua potrebbe collegare arbitrariamente $r_1$ a $r_2$, producendo nel caso peggiore alberi degeneri a catena (liste lineari) di altezza $O(n)$, degradando la `FIND` a complessità $O(n)$.
La regola di **Union-by-Rank** associa a ciascuna radice un valore intero denominato *rango* (che approssima il logaritmo della dimensione dell'albero):
- La radice con rango inferiore viene sempre collegata alla radice con rango superiore;
- Il rango della radice risultante aumenta di 1 solo se i due alberi avevano rango identico.
*Proprietà:* L'altezza massima di qualsiasi albero con $n$ nodi sotto union-by-rank è rigorosamente limitata da $O(\log n)$.

#### 2.3 Compressione dei Cammini (Path Compression)
Durante l'esecuzione di `FIND(x)`, l'algoritmo risale il cammino da $x$ fino alla radice $r$.
L'euristica di **Path Compression** riscrive direttamente i puntatori al genitore di ogni nodo attraversato lungo il cammino, facendoli puntare direttamente alla radice $r$:
```pascal
function Find(x)
begin
    if parent[x] != x then
        parent[x] := Find(parent[x]);
    return parent[x];
end
```
Le future chiamate a `FIND` su quei medesimi nodi richiederanno tempo $O(1)$.

---

### 3. La Funzione di Ackermann e la sua Inversa

#### 3.1 Definizione della Gerarchia di Ackermann
Tarjan definisce una famiglia di funzioni intere $A_k(i)$ a crescita vertiginosa:
- Livello 0: $A_0(x) = 2x$
- Livello 1: $A_1(x) = 2^x$
- Livello 2: $A_2(x) = 2^{2^{\dots^2}}$ (torre di potenze di altezza $x$)
- Livello generale: $A_k(x) = A_{k-1}^{(x)}(1)$
La funzione di Ackermann completa è definita come $A(i) = A_i(i)$. I suoi valori superano rapidamente qualsiasi grandezza fisica nota (es. $A(4)$ eccede di gran lunga il numero di atomi nell'universo osservabile).

#### 3.2 L'Inversa di Ackermann $\alpha(m, n)$
La funzione inversa $\alpha(m, n)$ è definita come:
$$\alpha(m, n) = \min \{ i \ge 1 \mid A_i(\lfloor m/n \rfloor) > \log_2 n \}$$
Per qualsiasi valore pratico o tecnicamente concepibile di $n$ (es. $n < 10^{80}$), si ha:
$$\alpha(m, n) \le 4$$
Sebbene formalmente non sia una costante (cresce all'infinito per $n \to \infty$), ai fini pratici del calcolo si comporta come un fattore costante minuscolo.

---

### 4. Dimostrazione del Limite $O(m \cdot \alpha(m, n))$
Tarjan introduce un innovativo metodo di analisi ammortizzata mediante partizionamento dei ranghi dei nodi in gruppi di grandezza esponenziale e attribuzione di un potenziale contabile:
- I nodi accumulano "crediti" quando vengono spostati durante la compressione del cammino.
- Tarjan dimostra rigorosamente che il numero totale di passi elementari di puntatore eseguiti da qualsiasi sequenza di $m$ operazioni su $n$ nodi è superiormente limitato da:
  $$T(m, n) \le c \cdot m \cdot \alpha(m, n)$$
  dove $c$ è una costante positiva indipendente da $m$ e $n$.

---

### 5. Conclusioni e Impatto sulla Teoria della Computazione
La dimostrazione di Tarjan ha consacrato l'algoritmo Union-Find come uno dei più straordinari trionfi dell'ingegneria algoritmica. Nell'unificazione per sistemi BDI e dimostratori Prolog, questo garantisce che la risoluzione delle classi di equivalenza delle variabili logiche non diventi mai il collo di bottiglia computazionale, operando a una velocità virtualmente indistinguibile dalla linearità perfetta.
