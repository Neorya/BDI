# Linear Unification

**Autori:** Michael S. Paterson e Mark N. Wegman  
**Anno:** 1978  
**Rivista:** *Journal of Computer and System Sciences (JCSS)*, Vol. 16, Fascicolo 2, pp. 158–167  
**DOI / Link:** [10.1016/0022-0000(78)90046-8](https://doi.org/10.1016/0022-0000(78)90046-8)

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 1978, Michael S. Paterson (University of Warwick) e Mark N. Wegman (IBM Watson Research Center) risolvono una delle questioni aperte più celebri dell'informatica teorica: è possibile calcolare l'unificatore più generale di due espressioni logiche in tempo rigorosamente lineare rispetto alla loro dimensione? Gli autori dimostrano di sì, presentando il primo algoritmo di unificazione al mondo con **complessità temporale e spaziale strettamente $O(n)$ nel caso pessimo**.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction and Term Representation
- **Il Limite di Robinson:** La rappresentazione dei termini come sequenze lineari di caratteri genera riscritture la cui dimensione cresce esponenzialmente ($O(2^n)$).
- **Rappresentazione a Grafo Orientato Aciclico (DAG):** I termini sono formalizzati come grafi diretti aciclici in cui:
  - Ogni nodo corrisponde a un simbolo di funzione o a una variabile;
  - Gli archi orientati collegano il nodo funzione ai nodi dei suoi sotto-argomenti;
  - Se un sotto-termine compare molteplici volte, il nodo è condiviso (*dag sharing*), garantendo che la dimensione del grafo $|V| + |E|$ sia proporzionale alla lunghezza $n$ della stringa di input.

### Sezione 2: Equivalence Relations on Terms
- Un problema di unificazione equivale a trovare la più fine relazione di equivalenza sui nodi del grafo che sia compatibile con la struttura funzionale: se due nodi con lo stesso funtore sono equivalenti, anche i loro rispettivi figli $i$-esimi devono essere equivalenti.
- Se due nodi con simboli di funzione differenti cadono nella stessa classe di equivalenza, si verifica un fallimento (*Clash*).

### Sezione 3: The Linear Algorithm
L'algoritmo di Paterson e Wegman opera in tre fasi coordinate:
1. **Costruzione e Ordinamento Topologico dei Nodi:**
   - Si costruisce il grafo e si calcola un ordinamento topologico inverso (dalle radici verso le foglie).
2. **Propagazione delle Classi di Equivalenza:**
   - I nodi vengono visitati nell'ordine topologico;
   - Quando due nodi sono dichiarati equivalenti, le loro classi vengono fuse e i loro sotto-nodi corrispondenti vengono aggiunti a una lista di attesa di unificazione.
3. **Occur-Check Lineare Simultaneo:**
   - L'algoritmo rileva eventuali cicli (es. $x = f(x)$) integrando il controllo di ciclicità direttamente all'interno dell'ordinamento topologico delle classi di equivalenza fuse. Se durante la fusione si genera un cammino ciclico tra un nodo e un suo discendente, l'algoritmo abortisce istantaneamente dichiarando fallimento.

### Sezione 4: Complexity Analysis
- Paterson e Wegman dimostrano matematicamente che:
  - Ogni nodo e ogni arco del grafo vengono visitati un numero costante di volte;
  - Le strutture dati ausiliarie (puntatori, liste di adiacenza e code di propagazione) mantengono dimensione strettamente bounded da $O(n)$;
  - **Teorema Principale:** Il tempo totale di esecuzione nel caso pessimo è $O(n)$, e lo spazio di memoria ausiliario è $O(n)$.

### Sezione 5: Discussion and Comparison
- Gli autori confrontano l'algoritmo con l'approccio di Robinson: il passaggio da $O(2^n)$ a $O(n)$ è un trionfo teorico.
- Tuttavia, Paterson e Wegman evidenziano con grande onestà intellettuale che l'algoritmo lineare richiede un apparato di strutture dati complesse (ordinamenti topologici, liste doppie, gestione dinamica del grafo), le cui costanti nascoste sono elevate: per espressioni brevi, algoritmi con overhead costante inferiore possono risultare empiricamente più veloci.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Confini Teorici della Complessità nella Tesi:**
   Il lavoro di Paterson e Wegman è citato nel Capitolo 2 della tesi (`TEXsi/background.tex:204`) per stabilire il limite asintotico inferiore dell'unificazione nel primo ordine.
2. **Trade-Off Ingegneristico: Teoria vs. Pratica:**
   L'analisi critica di Paterson e Wegman sulle costanti nascoste giustifica la decisione architetturale presa in *VESNAPRO C++*: invece di implementare l'algoritmo lineare con complessi ordinamenti topologici di grafi (oneroso per termini semplici a 60 FPS), il nostro motore adotta l'approccio quasi-lineare basato su Union-Find (Tarjan), che offre overhead di inizializzazione pari a zero e accesso cache contiguo.
