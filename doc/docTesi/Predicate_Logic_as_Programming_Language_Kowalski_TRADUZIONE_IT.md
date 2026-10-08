# Predicate Logic as Programming Language
**Autore:** Robert A. Kowalski  
**Anno:** 1974  
**Pubblicazione:** *Proceedings of the IFIP Congress 74*, Information Processing 74, North-Holland Publishing Company, pp. 569–574  
**Titolo Originale:** *Predicate Logic as Programming Language*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## 1. Introduzione: La Sintesi tra Logica e Controllo

L'uso tradizionale della logica del primo ordine nell'informatica teorica e nell'intelligenza artificiale era storicamente limitato alla specifica formale, all'espressione dichiarativa di assiomi e alla dimostrazione automatica di teoremi tramite il principio di risoluzione di Robinson (1965).

In questa memoria fondamentale, Kowalski propone un cambio di paradigma radicale: **la logica dei predicati del primo ordine può essere interpretata direttamente come un linguaggio di programmazione procedurale universale di altissimo livello**. Questa visione è sintetizzata nella celebre equazione fondamentale dell'informatica:
$$\mathbf{Algorithm = Logic + Control}$$
- **Logica**: Specifica *cosa* deve essere risolto, definendo la relazione formale tra input e output mediante fatti e regole declarative (il significato e la correttezza del programma).
- **Controllo**: Specifica *come* la ricerca della soluzione deve essere eseguita, determinando la strategia d'esplorazione dell'albero di ricerca, l'ordine di risoluzione dei goal e la selezione delle clausole.

---

## 2. L'Interpretazione Procedurale delle Clausole di Horn

Una clausola di Horn con testa e corpo:
$$A \leftarrow B_1, B_2, \dots, B_n$$
possiede una duplice lettura isomorfa:

### 2.1 Lettura Dichiarativa
"L'enunciato $A$ è vero se tutti gli enunciati $B_1, B_2, \dots, B_n$ sono contemporaneamente veri."

### 2.2 Lettura Procedurale
"Per eseguire la procedura con nome $A$, esegui sequenzialmente o parallelamente le chiamate di sotto-procedura $B_1$, poi $B_2$, ..., fino a $B_n$."

### Corrispondenza Sistematica tra Concetti:
| Concetto nella Logica dei Predicati | Concetto nella Programmazione Convenzionale |
| :--- | :--- |
| **Clausola definita** $A \leftarrow B_1, \dots, B_n$ | Dichiarazione di procedura con corpo |
| **Fatto unitario** $A \leftarrow \top$ | Istruzione primitiva o fatto assiomatico di base |
| **Goal / Query** $\leftarrow C_1, \dots, C_m$ | Programma principale o chiamata di funzione chiamante |
| **Atomo di testa** $A$ | Intestazione della procedura (nome e parametri formali) |
| **Atomo del corpo** $B_i$ | Chiamata di procedura (argomenti effettivi) |
| **Variabile logica** $X$ | Parametro passato simultaneamente per input e output |
| **Unificazione (MGU)** | Passaggio di parametri e pattern matching bidirezionale |
| **Derivazione / Risoluzione** | Esecuzione passo-passo dell'algoritmo |
| **Clausola vuota ($\square$)** | Terminazione con successo del programma |
| **Ramo senza unificatore** | Fallimento e richiesta di backtracking |

---

## 3. Strategia di Selezione e Risoluzione Lineare

Kowalski introduce la formalizzazione della risoluzione per clausole definite con funzione di selezione, che costituirà la base della risoluzione SLD (*Linear resolution with Selection function for Definite clauses*):
1. Dato un goal corrente $G = \leftarrow C_1, C_2, \dots, C_m$, una funzione di computazione $\mathcal{R}$ seleziona un letterale $C_k$.
2. Il sistema esamina il programma alla ricerca di una clausola $A \leftarrow B_1, \dots, B_n$ la cui testa sia unificabile con $C_k$, ovvero esiste un mgu $\theta = \text{mgu}(C_k, A)$.
3. Si deriva il nuovo goal resolvente:
$$G' = \leftarrow (C_1, \dots, C_{k-1}, B_1, \dots, B_n, C_{k+1}, \dots, C_m)\theta$$
4. Il processo termina con successo quando il goal si riduce alla clausola vuota $\square$, estraendo la risposta $\theta$ composta da tutte le sostituzioni accumulate sulle variabili della query iniziale.

---

## 4. Input/Output Bidirezionale e Non-Determinismo

A differenza dei linguaggi funzionali o imperativi convenzionali (in cui le funzioni hanno parametri di input rigidamente separati dal valore di ritorno), una procedura logica non impone una direzione fissa al flusso dei dati:
- Ad esempio, la relazione di concatenazione di liste `append(L1, L2, L3)` può essere eseguita:
  1. Per concatenare due liste: `append([a,b], [c,d], Res)` $\implies Res = [a,b,c,d]$;
  2. Per decomporre una lista in tutti i suoi prefissi e suffissi possibili: `append(X, Y, [a,b,c,d])` genera non-deterministicamente coppie multiple $(X, Y)$ mediante backtracking.

Questa versatilità computazionale deriva interamente dal potere algebrico dell'algoritmo di unificazione sintattica di Robinson.

---

## 5. Rilevanza Architetturale per la Transpilazione BDI
Il nostro transpiler AgentSpeak converte le intenzioni degli agenti in codice C++ ultra-efficiente applicando fedelmente l'interpretazione procedurale di Kowalski:
- Un piano AgentSpeak:
  ```asl
  +!goal(X) : context(X) <- action1(X); !subgoal(X).
  ```
  è esattamente una clausola di Kowalski con precondizione di guardia (`context(X)`) e corpo procedurale sequenziale.
- Nel C++ generato, ogni sotto-obiettivo `!subgoal(X)` viene espanso come continuazione esplicita all'interno della struttura dati `Intention`, preservando l'isolamento tra logica dichiarativa del piano e controllo deterministico del Game Loop.
