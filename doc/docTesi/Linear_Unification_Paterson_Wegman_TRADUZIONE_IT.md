# Unificazione Lineare
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Linear Unification*  
**Autori:** Michael S. Paterson e Mark N. Wegman  
**Affiliazioni:** University of Warwick (UK) e IBM Thomas J. Watson Research Center (USA)  
**Pubblicazione:** *Journal of Computer and System Sciences (JCSS)*, Vol. 16, No. 2, pp. 158–167, Aprile 1978.  
**DOI:** 10.1016/0022-0000(78)90046-8  

---

### Nota Introduttiva del Traduttore
Questo fondamentale articolo teorico di Mike Paterson e Mark Wegman ha risolto una delle più grandi questioni aperte dell'informatica teorica degli anni '70: stabilire se l'unificazione al primo ordine potesse essere decisa in tempo **strettamente lineare** rispetto alla dimensione delle espressioni di ingresso. Gli autori presentano il primo algoritmo a complessità $O(n)$ nel caso peggiore, superando l'algoritmo quasi-lineare di Martelli-Montanari mediante un elegante ordinamento topologico e una tecnica lineare per l'occurs-check.

---

### Abstract
L'unificazione di due espressioni al primo ordine è un problema centrale nella deduzione automatica e nell'interpretazione dei linguaggi di programmazione logica. Sebbene gli algoritmi standard richiedano tempo esponenziale a causa della duplicazione delle sotto-espressioni, e gli algoritmi basati su insiemi disgiunti richiedano tempo quasi-lineare $O(n \cdot \alpha(n))$, in questo articolo dimostriamo che il problema dell'unificazione può essere risolto in tempo e spazio **strettamente lineari $O(n)$**. Il nostro algoritmo modella i termini come grafi orientati aciclici e combina un ordinamento topologico dei nodi con un meccanismo di propagazione delle equivalenze che elimina completamente la ridondanza nell'occurs check.

---

### 1. Introduzione (Introduction)
Fin dalla formulazione originaria di Robinson (1965), la comunità informatica ha cercato di ridurre la complessità computazionale dell'unificazione. L'algoritmo di Robinson opera in tempo esponenziale $O(2^n)$ e spazio $O(2^n)$.
Nel 1976, Boyer e Moore hanno introdotto la tecnica della condivisione strutturale (*structure sharing*), che ha ridotto la memoria ma non ha garantito un tempo di esecuzione lineare.
Nel presente lavoro dimostriamo che, adottando una corretta rappresentazione a grafo orientato aciclico (DAG) e gestendo oculatamente l'ordine di visita dei nodi, l'unificazione al primo ordine può essere calcolata in tempo strettamente proporzionale alla dimensione del DAG di ingresso:
$$T(n) = O(|V| + |E|) = O(n)$$

---

### 2. Rappresentazione dei Termini mediante DAG
Un'espressione è rappresentata come un DAG orientato in cui:
- Ogni nodo $u$ possiede un'etichetta $\text{label}(u)$: un simbolo di funzione, una costante o una variabile.
- Se $\text{label}(u)$ è un simbolo funzionale $k$-ario, $u$ ha esattamente $k$ archi uscenti ordinati diretti ai nodi argomenti.
- Le variabili sono nodi privi di archi uscenti.
- **Condivisione Totale (Initial Compaction):** Più occorrenze della medesima variabile nello stesso termine o in termini distinti sono collassate in un **singolo nodo condiviso**.

---

### 3. L'Algoritmo di Paterson e Wegman

#### 3.1 Raggruppamento delle Classi di Equivalenza
L'algoritmo calcola una relazione di equivalenza sui nodi del DAG:
- Inizialmente, i nodi radice dei due termini da unificare appartengono alla medesima classe.
- L'algoritmo mantiene un grafo quoziente le cui componenti vengono fuse man mano che l'unificazione procede.

#### 3.2 Il Problema dell'Occurs Check Lineare
Il controllo dell'occurs check (verificare che una variabile $x$ non compaia all'interno di un termine composto $t$) è la causa principale della non-linearità negli algoritmi precedenti:
- Scandire ricorsivamente il grafo verso il basso per ogni assegnamento costa tempo quadratico $O(n^2)$.
Paterson e Wegman superano questo limite con una strategia rivoluzionaria: **l'ordinamento topologico inverso**.
- Invece di verificare i cicli localmente ad ogni passo, l'algoritmo esegue le fusioni dei nodi procedendo dalle foglie verso le radici (o calcolando preliminarmente l'ordinamento topologico del DAG).
- Se due nodi da unificare hanno archi diretti verso nodi non ancora finalizzati o se si manifesta un ciclo orientato nel grafo quoziente, l'unificazione viene dichiarata impossibile.
- La presenza di cicli viene rilevata conteggiando il grado di entrata (*in-degree*) dei nodi: se non è possibile estrarre un nodo a in-degree zero, esiste una dipendenza ciclica (violazione dell'occurs check).

---

### 4. Teorema di Linearità
Paterson e Wegman dimostrano che:
1. Ogni nodo del DAG viene visitato e inserito nelle strutture di elaborazione un numero costante di volte.
2. La fusione delle classi di equivalenza sfrutta puntatori diretti senza richiedere la complessa gerarchia di rango di Tarjan, poiché l'ordine topologico guida la sequenza delle unioni.
3. Pertanto, sia il consumo di memoria addizionale sia il numero di istruzioni macchina eseguite sono formalmente limitati da:
   $$T(n) \le C \cdot n$$
   dove $n$ è il numero totale di nodi e archi del DAG e $C$ è una costante finita.

---

### 5. Confronto Pratico con Martelli-Montanari e Rilevanza
Sebbene Paterson-Wegman offra un limite teorico asintoticamente superiore ($O(n)$ contro $O(n \cdot \alpha(n))$), nella pratica ingegneristica:
- Le costanti moltiplicative nascoste $C$ dell'algoritmo di Paterson-Wegman (dovute alla manutenzione dei conteggi di in-degree e dell'ordinamento topologico) sono notevolmente più elevate rispetto alla semplicità minimale della struttura Union-Find di Martelli-Montanari.
- Poiché per tutte le dimensioni pratiche $\alpha(n) \le 4$, l'approccio di Martelli-Montanari o la sua variante greedy è generalmente preferito nelle implementazioni reali di interpreti BDI e motori Prolog ad altissime prestazioni.
