# Linear Unification

**Autori:** Michael S. Paterson e Mark N. Wegman  
**Anno:** 1978  
**Rivista:** *Journal of Computer and System Sciences (JCSS)*, Vol. 16, Fascicolo 2, pp. 158–167  
**DOI / Link:** [10.1016/0022-0000(78)90046-8](https://doi.org/10.1016/0022-0000(78)90046-8)

---

## 1. Obiettivo e Tesi Principale
In questo celeberrimo capolavoro teorico, Paterson e Wegman risolvono una delle questioni aperte più importanti dell'informatica teorica degli anni '70: **l'unificazione di due espressioni logiche può essere calcolata in tempo lineare?** Gli autori presentano il primo algoritmo di unificazione nel primo ordine con complessità temporale rigorosamente proporzionale alla dimensione delle espressioni di input: **$O(n)$ in tempo e in spazio**.

---

## 2. Architettura e Concetti Chiave

### 2.1 Rappresentazione a Grafo Orientato Aciclico (DAG)
Per evitare che la lunghezza delle espressioni esploda durante le sostituzioni (come avveniva nell'algoritmo di Robinson), i termini sono memorizzati come DAG:
- I nodi rappresentano costruttori di funzione o variabili;
- I sotto-termini identici sono unificati in un unico nodo condiviso (*structural sharing*);
- La dimensione del DAG è lineare rispetto alla lunghezza della stringa originale.

### 2.2 Ordinamento Topologico e Partizionamento Sistematico
L'algoritmo di Paterson e Wegman opera in tre fasi fondamentali:
1. **Costruzione del Grafo e Ordinamento Topologico:** Calcolo dell'ordinamento topologico delle classi di nodi per identificare le dipendenze;
2. **Decomposizione e Propagazione:** Elaborazione dei nodi procedendo dalle radici verso le foglie, fondendo le classi di equivalenza dei nodi che devono coincidere;
3. **Occur-Check Lineare:** L'assenza di cicli viene verificata simultaneamente all'ordinamento topologico, garantendo che non vi siano dipendenze circolari in tempo strettamente lineare $O(n)$.

### 2.3 Valutazione Pratica vs. Teorica
Sebbene asintoticamente ottimale, l'algoritmo di Paterson e Wegman introduce strutture dati ausiliarie complesse (liste di adiacenza, puntatori doppi, gestione dei grafi) con costanti nascoste elevate. Per termini di piccole dimensioni tipici dei linguaggi di programmazione logica, gli algoritmi basati su Union-Find (Martelli-Montanari / Tarjan) risultano spesso empiricamente più veloci.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Confini di Complessità della Tesi:** Il lavoro di Paterson e Wegman è citato nel Capitolo 2 della tesi (`TEXsi/background.tex:204`) per stabilire il limite asintotico inferiore teorico dell'unificazione nel primo ordine ($O(n)$).
2. **Scelta di Design in VESNAPRO C++:** L'analisi del paper giustifica la nostra decisione ingegneristica: per il pattern matching di formule logiche in *VESNAPRO C++*, l'uso di Disjoint-Set Union-Find garantisce una costante computazionale trascurabile e assenza di allocazioni dinamiche, superando in velocità pratica gli algoritmi lineari complessi.
