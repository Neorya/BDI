# Efficiency of a Good But Not Linear Set Union Algorithm

**Autore:** Robert Endre Tarjan  
**Anno:** 1975  
**Rivista:** *Journal of the ACM (JACM)*, Vol. 22, Fascicolo 2, pp. 215–225  
**DOI / Link:** [10.1145/321879.321884](https://doi.org/10.1145/321879.321884)  
**File Associato:** `Efficiency_of_a_Good_But_Not_Linear_Set_Union_Algorithm_Tarjan.pdf`

---

## 1. Obiettivo e Tesi Principale
In questa pietra miliare dell'informatica teorica, Robert Tarjan analizza la complessità computazionale asintotica del problema della gestione di insiemi disgiunti (*Disjoint-Set Union-Find*). Tarjan dimostra formalmente che combinando le euristiche di **Union-by-Rank** (o Union-by-Size) e **Path Compression**, la complessità temporale nel caso pessimo per eseguire una sequenza di $m$ operazioni su $n$ elementi è $O(m \\cdot \\alpha(m, n))$, dove $\\alpha$ è la funzione inversa di Ackermann, rendendo l'algoritmo praticamente lineare per qualsiasi dimensione ammissibile nell'universo fisico.

---

## 2. Architettura e Concetti Chiave

### 2.1 Struttura Dati Disjoint-Set
La struttura modella una partizione di un insieme di elementi in classi di equivalenza disgiunte:
- `MakeSet(x)`: Crea un nuovo insieme contenente solo $x$.
- `Find(x)`: Restituisce l'elemento rappresentante della classe di equivalenza contenente $x$.
- `Union(x, y)`: Unisce le classi di equivalenza contenenti $x$ e $y$.

### 2.2 Le Due Euristiche di Tarjan
1. **Union-by-Rank:** Quando due alberi vengono fusi, la radice dell'albero con rango inferiore viene collegata come figlia alla radice dell'albero con rango superiore. Il rango cresce solo quando si uniscono alberi di pari rango.
2. **Path Compression (Compressione di Cammino):** Durante ogni operazione di `Find(x)`, tutti i nodi incontrati lungo il cammino dalla foglia alla radice vengono ricollegati direttamente come figli della radice, appiattendo l'albero per tutte le chiamate future.

### 2.3 La Funzione Inversa di Ackermann ($\\alpha$)
Tarjan introduce per la prima volta l'inversa della funzione di Ackermann $A(i, j)$ nell'analisi algoritmica. Poiché la funzione di Ackermann cresce a ritmi iper-esponenziali, $\\alpha(n) \\le 4$ per qualsiasi valore di $n \\le 2^{2^{2^{65536}}}$. L'algoritmo è dunque indistinguibile dalla linearità pura nella pratica ingegneristica.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Algoritmo di Unificazione ad Alte Prestazioni:** In *VESNAPRO C++*, il motore di unificazione logica dei termini fa perno direttamente sulla struttura Disjoint-Set di Tarjan.
2. **Gestione del Binding di Variabili Senza Copie:** Quando una variabile $X$ viene unificata con un'altra variabile $Y$, non eseguiamo costose riscritture ad albero: effettuiamo semplicemente `Union(X, Y)`. Il `Find()` con path compression garantisce che il lookup del valore rappresentante avvenga in tempo praticamente costante, consentendo migliaia di controlli di pattern matching a ogni tick della simulazione 3D.
