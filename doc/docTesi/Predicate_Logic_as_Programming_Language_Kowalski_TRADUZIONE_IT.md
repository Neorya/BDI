# La Logica dei Predicati come Linguaggio di Programmazione
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Predicate Logic as Programming Language*  
**Autore:** Robert A. Kowalski  
**Affiliazione:** Department of Computational Logic, University of Edinburgh, Scozia  
**Pubblicazione:** *Proceedings of the IFIP Congress 1974*, Information Processing 74, pp. 569–574, North-Holland Publishing Company, 1974.  

---

### Nota Introduttiva del Traduttore
Questo storico articolo di Robert Kowalski segna la nascita concettuale della **Programmazione Logica** (*Logic Programming*). Prima di questo lavoro, la logica formale era considerata esclusivamente un formalismo descrittivo dichiarativo privo di dinamica procedurale. Kowalski dimostra che le **clausole di Horn** ammettono una rigorosa interpretazione procedurale: le clausole possono essere lette ed eseguite direttamente come procedure di un programma, gli atomi nel corpo come chiamate a procedura e l'unificazione come passaggio bidirezionale dei parametri con pattern matching unificato.

---

### Abstract
La logica dei predicati del primo ordine è tradizionalmente impiegata in informatica e intelligenza artificiale come linguaggio formale per la specificazione di programmi e la rappresentazione della conoscenza. In questo articolo dimostriamo che la logica dei predicati — e in particolare il sottoinsieme delle **clausole di Horn** — può essere utilizzata direttamente essa stessa come un potente linguaggio di programmazione di uso generale. Dimostriamo che la deduzione automatica per risoluzione lineare (risoluzione SLD) corrisponde esattamente all'esecuzione sequenziale di istruzioni e chiamate di procedura. Un programma logico unisce la chiarezza semantica dichiarativa con l'efficienza esecutiva procedurale, secondo l'equazione concettuale: $\text{Algoritmo} = \text{Logica} + \text{Controllo}$.

---

### 1. Introduzione (Introduction)
Nei linguaggi di programmazione tradizionali (come Fortran, Algol o Lisp), il programmatore deve specificare dettagliatamente *come* il computer deve compiere ogni singolo passo della computazione (allocazione di memoria, manipolazione di registri, salti condizionali e iterazioni).
Al contrario, nella logica matematica classica ci si limita a descrivere *cosa* è vero riguardo a un certo dominio del discorso.

Kowalski propone di unire questi due mondi. Le clausole del calcolo dei predicati possono essere interpretate in modo duale:
- **Interpretazione Dichiarativa:** Ciascuna clausola asserisce una verità universale o una relazione logica.
- **Interpretazione Procedurale:** Ciascuna clausola agisce come la definizione di una procedura eseguibile.

---

### 2. Le Clausole di Horn e la loro Interpretazione Procedurale (Horn Clauses)
Una **clausola di Horn** è una clausola contenente al massimo un letterale positivo. Kowalski classifica le clausole di Horn in tre categorie fondamentali:

#### 2.1 Regole o Clausole di Procedura (Procedure Clauses)
Una clausola con un letterale positivo e uno o più letterali negativi:
$$A \lor \neg B_1 \lor \neg B_2 \lor \dots \lor \neg B_n$$
scritta nella notazione di implicazione procedurale come:
$$A \leftarrow B_1, B_2, \dots, B_n$$
- **Lettura Dichiarativa:** "$A$ è vero se $B_1$ e $B_2$ e $\dots$ e $B_n$ sono tutti veri".
- **Lettura Procedurale:** "Per eseguire la procedura $A$, esegui sequenzialmente le sotto-procedure $B_1, B_2, \dots, B_n$".
  - $A$ funge da **testa della procedura** (*procedure heading*);
  - $B_1, \dots, B_n$ costituiscono il **corpo della procedura** (*procedure body*).

#### 2.2 Fatti o Asserzioni (Unit Clauses / Facts)
Una clausola con un unico letterale positivo priva di precondizioni negative:
$$A \leftarrow \epsilon \quad (\text{ovvero } A)$$
- **Lettura Dichiarativa:** "$A$ è incondizionatamente vero".
- **Lettura Procedurale:** "La procedura $A$ termina immediatamente con successo (è un'istruzione primitiva priva di ulteriori chiamate)".

#### 2.3 Query o Obiettivi (Goal Clauses)
Una clausola priva di letterali positivi, composta da soli letterali negativi:
$$\neg G_1 \lor \dots \lor \neg G_k \quad (\text{scritta come } \leftarrow G_1, \dots, G_k)$$
- **Lettura Dichiarativa:** "Dimostra che la negazione di $G_1 \land \dots \land G_k$ porta a contraddizione".
- **Lettura Procedurale:** "Esegui il programma principale chiamando i sotto-obiettivi $G_1, \dots, G_k$".

---

### 3. Esecuzione Procedurale mediante Risoluzione Lineare
Kowalski formalizza l'esecuzione di un programma logico attraverso la derivazione di risoluzione con selezione:
1. Dato un goal corrente $\leftarrow G_1, G_2, \dots, G_k$, l'interprete seleziona il primo sotto-obiettivo $G_1$.
2. L'interprete cerca nel programma una clausola di procedura la cui testa $A$ sia unificabile con $G_1$ mediante unificatore più generale $\theta$:
   $$A\theta = G_1\theta$$
3. Il nuovo stato del programma (la nuova sequenza di chiamate) è generato sostituendo $G_1$ con il corpo della procedura istanziata:
   $$\leftarrow (B_1, \dots, B_n, G_2, \dots, G_k)\theta$$
4. Il passaggio dei parametri tra chiamante e procedura avviene in modo **bidirezionale** tramite l'unificazione: le variabili possono passare valori in ingresso (*input*), restituire risultati in uscita (*output*), oppure rimanere parzialmente legate.
5. Se tutte le chiamate terminano con successo esaurendo i goal (si raggiunge la clausola vuota $\Box$), il programma termina restituendo l'unificazione composta delle variabili del goal iniziale come **risultato della computazione**.

---

### 4. Non-Determinismo e Controllo (Non-Determinism and Search)
A differenza dei linguaggi imperativi dove il flusso di controllo è strettamente deterministico, la logica dei predicati introduce due forme di non-determinismo:
1. **Non-determinismo Don't-Care (Selezione del Goal):** Qualsiasi letterale nel goal può essere selezionato per primo; la completezza logica garantisce che l'ordine non pregiudica l'esistenza della soluzione (sebbene influisca sull'albero di ricerca).
2. **Non-determinismo Don't-Know (Scelta della Clausola):** Se più clausole del programma unificano con il goal selezionato, l'interprete deve esplorare le alternative. Nel modello reale (Prolog), ciò si traduce nell'esplorazione in profondità (*depth-first search*) con **backtracking cronologico**.

---

### 5. L'Equazione: Algoritmo = Logica + Controllo
Kowalski sintetizza la propria filosofia nella celebre formula:
$$\text{Algorithm} = \text{Logic} + \text{Control}$$
- La componente **Logica** specifica la correttezza del problema (il significato dei predicati, la teoria descrittiva).
- La componente **Controllo** specifica la strategia di valutazione (l'ordine di risoluzione dei goal e la politica di backtracking).
Separando la logica dal controllo, il programmatore può concentrarsi sulla correttezza dichiarativa, lasciando al runtime del compilatore l'ottimizzazione dell'efficienza. Questa visione ispira direttamente sia l'architettura dei linguaggi Prolog sia l'infrastruttura deliberativa dei linguaggi BDI come AgentSpeak(L).
