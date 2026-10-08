# Linear Unification
**Autori:** M. S. Paterson, M. N. Wegman  
**Anno:** 1978  
**Pubblicazione:** *Journal of Computer and System Sciences (JCSS)*, Vol. 16, No. 2, pp. 158–167  
**Titolo Originale:** *Linear Unification*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

L'algoritmo di unificazione originale formulato da J. A. Robinson (1965) presenta una complessità temporale e spaziale nel caso peggiore esponenziale rispetto alla dimensione dei termini di input, a causa della duplicazione incontrollata di sottotermini condivisi durante l'applicazione delle sostituzioni. Nel presente articolo viene descritto il primo algoritmo deterministico di unificazione che risolve il problema in **tempo e spazio rigorosamente lineari** $O(n)$, dove $n$ rappresenta la dimensione totale della rappresentazione a grafo orientato aciclico (DAG) dei termini.

---

## 1. La Causa dell'Esplosione Esponenziale nell'Algoritmo di Robinson

Si consideri la classica sequenza di termini patologici formulata da Robinson:
$$s = f(x_1, x_2, \dots, x_n)$$
$$t = f(g(x_0, x_0), g(x_1, x_1), \dots, g(x_{n-1}, x_{n-1}))$$
La stringa testuale o l'albero di sintassi di questi termini ha dimensione proporzionale a $n$.
Tuttavia, l'unificazione standard calcola:
$$x_1 = g(x_0, x_0)$$
$$x_2 = g(g(x_0, x_0), g(x_0, x_0))$$
$$\dots$$
$$x_n = \text{albero binario completo di profondità } n \text{ contenente } 2^n \text{ nodi } x_0.$$
Se i termini vengono rappresentati come stringhe o alberi ad espansione esplicita, il numero di nodi generati cresce come $\Theta(2^n)$, rendendo impossibile l'unificazione per $n \ge 30$.

---

## 2. Rappresentazione a Grafo Orientato Aciclico (DAG)

Per conseguire la linearità, i termini $s$ e $t$ devono essere rappresentati come un **Grafo Orientato Aciclico (DAG)** condiviso:
- Ogni nodo $u$ corrisponde a un sottotermine.
- Se $u$ è una variabile logica, è privo di archi uscenti (nodo foglia).
- Se $u$ è una costante, è un nodo foglia etichettato con la costante.
- Se $u$ rappresenta un termine composto $f(t_1, \dots, t_k)$, possiede un'etichetta di funtore $f$, un grado uscente $k$ e archi ordinati $(u, 1) \to v_1, \dots, (u, k) \to v_k$ puntanti ai DAG dei rispettivi argomenti.

La dimensione dell'input $n$ è definita come il numero totale di nodi e archi del DAG condiviso:
$$n = |V| + |E|$$

---

## 3. L'Algoritmo di Paterson e Wegman

L'algoritmo opera attraverso due fasi concettuali distinte: la partizione in classi di equivalenza e l'ordinamento topologico per il controllo dei cicli (*Occur Check*).

### 3.1 Classi di Equivalenza di Nodi
L'unificazione calcola la minima relazione di equivalenza $\sim$ sui nodi del DAG tale che:
1. I nodi radice dei termini $s$ e $t$ appartengono alla stessa classe ($s \sim t$).
2. Se due nodi composti appartengono alla stessa classe ($u \sim v$ con etichette $f$ e $g$), allora:
   - I funtori e le arità devono coincidere: $f = g$ e $\text{arity}(f) = \text{arity}(g) = k$.
   - I rispettivi figli corrispondenti devono appartenere alla stessa classe: $v_i \sim w_i$ per ogni $i \in \{1, \dots, k\}$.

### 3.2 Strutture Dati Lineari
L'algoritmo mantiene:
- Un vettore di puntatori `parent` per le classi di equivalenza dei nodi;
- Per ciascuna classe, un'etichetta di funtore (se la classe contiene almeno un termine non-variabile);
- Un grafo quoziente $G /_\sim$ in cui i nodi sono le classi di equivalenza e gli archi rappresentano le dipendenze sub-termine.

### 3.3 Regole di Fusione e Propagazione
1. Si inizializza la partizione con le classi singoletto per ogni nodo del DAG.
2. Si inserisce la coppia $(s, t)$ in una coda di coppie da unificare.
3. Finché la coda non è vuota, si estrae una coppia $(u, v)$:
   - Se $u$ e $v$ appartengono già alla stessa classe, si prosegue.
   - Si fondono le due classi. Se entrambe contengono termini funzionali con funtori differenti $f \ne g$, l'algoritmo termina immediatamente segnalando **FALLIMENTO (Clash Fail)**.
   - Se entrambe contengono lo stesso funtore $f/k$, si accodano le coppie di figli $(u_1, v_1), \dots, (u_k, v_k)$.

### 3.4 Rilevamento dei Cicli (Occur Check Lineare)
Il DAG quoziente risultante $G /_\sim$ deve essere aciclico. L'eventuale presenza di un ciclo indica un'equazione della forma $x = f(x)$, priva di soluzioni nel dominio dei termini finiti del primo ordine.
Paterson e Wegman calcolano i gradi di ingresso (*in-degree*) di ciascuna classe nel grafo quoziente ed eseguono un **ordinamento topologico di Kahn**:
- Si inseriscono in una lista tutte le classi aventi in-degree pari a 0.
- Si rimuovono iterativamente i nodi a in-degree 0 decrementando i gradi dei loro vicini.
- Se al termine del processo il numero di classi estratte è strettamente inferiore al numero totale di classi, il grafo contiene un ciclo orientato e l'algoritmo segnala **FALLIMENTO (Occur-Check Fail)**.

---

## 4. Teorema di Complessità

**Teorema (Linearità di Paterson-Wegman):**  
L'algoritmo di unificazione lineare determina se due termini espressi come DAG sono unificabili, e in caso affermativo calcola il loro MGU condiviso, in tempo $O(n)$ e memoria $O(n)$, dove $n$ è la dimensione del DAG di input.

*Schema della Dimostrazione:*  
- La fusione delle classi viene guidata dalla struttura aciclica iniziale, limitando il numero di coppie esaminate al numero totale di archi $|E|$.
- Il controllo aciclico tramite ordinamento topologico visita ogni classe ed ogni arco del grafo quoziente esattamente una volta, richiedendo tempo $O(|V| + |E|) = O(n)$.
- Lo spazio aggiuntivo è dominato dai vettori di puntatori e contatori di grado, anch'essi proporzionali a $O(n)$. $\blacksquare$

---

## 5. Rilevanza Architetturale per il Transpiler BDI C++
Nel nostro framework BDI in C++:
1. **Condivisione Immutabile dei Sottotermini**: I termini complessi sono allocati con contatore di riferimenti o string intern pool (`std::string_view` / hashed identifiers), garantendo la semantica a DAG e prevenendo la duplicazione a memoria profonda.
2. **Prevenzione di Esplosioni nei Trigger**: Quando eventi con parametri identici vengono propagati a centinaia di piani candidati, il matching dei termini avviene confrontando nodi di DAG senza mai copiare strutture ad albero espanse.
