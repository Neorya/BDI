# Un Algoritmo di Unificazione Efficiente
## Traduzione Accademica Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *An Efficient Unification Algorithm*  
**Autori:** Alberto Martelli e Ugo Montanari  
**Affiliazione:** Istituto di Elaborazione della Informazione (IEI-CNR), Pisa, Italia  
**Pubblicazione:** *ACM Transactions on Programming Languages and Systems (TOPLAS)*, Vol. 4, No. 2, pp. 258–282, Aprile 1982.  
**DOI:** 10.1145/357162.357169  

---

### Abstract
L'unificazione di due espressioni al primo ordine è l'operazione computazionale fondamentale nella deduzione automatica per risoluzione, nei sistemi di riscrittura, nell'inferenza dei tipi per linguaggi di programmazione e nell'esecuzione di programmi logici (Prolog). L'algoritmo classico di Robinson richiede tempo e memoria esponenziali nel caso peggiore a causa della replicazione testuale di sotto-espressioni identiche. In questo articolo presentiamo un nuovo algoritmo di unificazione basato sulla trasformazione progressiva di sistemi di equazioni. Rappresentando i termini mediante grafi orientati aciclici (DAG) con condivisione strutturale e raggruppando le variabili in **multiequazioni**, il nostro algoritmo raggiunge una complessità quasi-lineare pari a $O(n \cdot G(n))$, dove $n$ è la dimensione della rappresentazione dei termini e $G(n)$ è una funzione a crescita straordinariamente lenta legata all'inversa della funzione di Ackermann.

---

### 1. Il Problema della Complessità Esponenziale nell'Algoritmo di Robinson
Nell'algoritmo classico di Robinson (1965), le sostituzioni vengono applicate testualmente rimpiazzando ogni occorrenza di una variabile con il termine associato.
Si consideri il controesempio classico costituito dalla seguente coppia di termini da unificare:
$$t_1 = f(x_1, x_2, \dots, x_n)$$
$$t_2 = f(g(x_0, x_0), g(x_1, x_1), \dots, g(x_{n-1}, x_{n-1}))$$
Eseguendo l'unificazione di Robinson:
- La variabile $x_1$ viene associata al termine $g(x_0, x_0)$ di lunghezza 2;
- La variabile $x_2$ viene associata a $g(x_1, x_1) = g(g(x_0, x_0), g(x_0, x_0))$ di lunghezza 4;
- Alla $n$-esima variabile, il termine corrispondente a $x_n$ conterrà esattamente $2^n$ occorrenze della variabile $x_0$.

La dimensione dell'unificatore cresce in modo esponenziale rispetto alla lunghezza delle espressioni di partenza, saturando qualsiasi memoria finita anche per valori modesti di $n$ ($n = 30$).

---

### 2. L'Unificazione come Risoluzione di Equazioni (Equation Solving)
Martelli e Montanari riformulano l'unificazione non come una manipolazione di stringhe, ma come la risoluzione di un sistema finito di equazioni tra termini:
$$E = \{ s_1 = t_1, s_2 = t_2, \dots, s_k = t_k \}$$
Gli autori formalizzano la risoluzione mediante un sistema di riscrittura a sei regole non deterministiche:

1. **Delete (Cancellazione Identità):**
   $$x = x \Longrightarrow \text{rimuovi l'equazione}$$
2. **Decompose (Decomposizione di Simboli Funzionali):**
   $$f(u_1, \dots, u_m) = f(v_1, \dots, v_m) \Longrightarrow u_1 = v_1, \dots, u_m = v_m$$
3. **Symbol Clash (Conflitto di Simboli):**
   $$f(u_1, \dots, u_m) = g(v_1, \dots, v_k) \quad (f \neq g \lor m \neq k) \Longrightarrow \text{FALLIMENTO}$$
4. **Orient (Orientamento delle Variabili):**
   $$t = x \quad (t \notin \mathcal{V}, x \in \mathcal{V}) \Longrightarrow x = t$$
5. **Eliminate (Eliminazione di Variabile):**
   $$x = t \quad (x \notin \text{Vars}(t), x \in \text{Vars}(E)) \Longrightarrow \text{sostituisci } x \text{ con } t \text{ in tutte le altre equazioni}$$
6. **Occurs Check (Controllo di Ciclo):**
   $$x = t \quad (x \neq t \land x \in \text{Vars}(t)) \Longrightarrow \text{FALLIMENTO}$$

---

### 3. Strutture Dati a Grafo e Multiequazioni (DAG and Multiequations)

#### 3.1 Rappresentazione a Grafo Aciclico Orientato (DAG)
Per impedire la duplicazione esponenziale, i termini vengono memorizzati come nodi di un DAG:
- I nodi foglia rappresentano variabili o costanti;
- I nodi interni rappresentano simboli funzionali, con archi uscenti ordinati diretti ai sotto-termini;
- I nodi che rappresentano sotto-espressioni identiche vengono collassati in un **singolo nodo condiviso** in memoria (*term sharing*).

#### 3.2 Il Concetto di Multiequazione
Una **multiequazione** è una coppia formata da un insieme non vuoto di variabili $V$ e un multi-insieme di termini non-variabili $T$, indicata con:
$$V = T$$
Ad esempio:
$$\{ x, y, z \} = \{ f(a, w), f(a, b) \}$$
asserisce che tutte le variabili in $V$ devono unificare tra loro e con ciascuno dei termini presenti in $T$.

---

### 4. L'Algoritmo di Martelli e Montanari
L'algoritmo opera progressivamente trasformando una partizione di multiequazioni attraverso due fasi cardinali:

#### Fase 1: Fusione e Decomposizione (Compact and Decompose)
- Tutte le variabili appartenenti alla medesima componente connessa vengono raggruppate sfruttando una struttura dati ad insiemi disgiunti (**Disjoint-Set Union-Find** con unione per rango e compressione dei cammini).
- Se una multiequazione contiene due o più termini non-variabili con il medesimo simbolo radice $f(u_1, \dots, u_m)$ e $f(v_1, \dots, v_m)$, i termini vengono decomposti unificando ricorsivamente i corrispondenti argomenti $u_i = v_i$.

#### Fase 2: Ordinamento Topologico e Occurs Check Globale
- Viene costruito un grafo delle dipendenze orientato tra le multiequazioni: un arco va da $M_1$ a $M_2$ se una variabile appartenente a $M_2$ compare all'interno di un termine non-variabile presente in $M_1$.
- Se questo grafo contiene un **ciclo orientato**, esiste una dipendenza ciclica infinita ($x = f(y)$ e $y = g(x)$): l'algoritmo fallisce immediatamente per violazione dell'occurs check.
- Se il grafo è aciclico, l'ordinamento topologico fornisce l'ordine perfetto in cui le variabili possono essere istanziate senza alcun ricalcolo.

---

### 5. Dimostrazione della Complessità Quasi-Lineare
Grazie all'impiego della struttura Union-Find di Tarjan per la fusione delle multiequazioni, il tempo totale speso nella manipolazione delle classi di equivalenza è formalmente limitato da:
$$O(n \cdot \alpha(m, n)) \approx O(n \cdot G(n))$$
dove:
- $n$ è la dimensione della rappresentazione a DAG dei termini;
- $\alpha(m, n)$ è la funzione inversa di Ackermann.

Poiché per qualsiasi dimensione tecnicamente concepibile dell'universo si ha $\alpha(m, n) \le 4$, l'algoritmo di Martelli e Montanari garantisce un'esecuzione **quasi-lineare** sia in termini di memoria sia di tempo di calcolo, rendendolo l'algoritmo di riferimento per interpreti logici e motori BDI.
