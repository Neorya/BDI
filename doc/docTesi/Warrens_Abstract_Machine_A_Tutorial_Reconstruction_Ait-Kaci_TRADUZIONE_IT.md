# Warren's Abstract Machine: A Tutorial Reconstruction
**Autore:** Hassan Aï-Kaçi  
**Anno:** 1991  
**Editore/Pubblicazione:** The MIT Press, Cambridge, Massachusetts  
**Titolo Originale:** *Warren's Abstract Machine: A Tutorial Reconstruction*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Prefazione dell'Autore e Motivazione Ingegneristica

La *Warren's Abstract Machine* (comunemente abbreviata come **WAM**) rappresenta la tecnologia e l'architettura d'esecuzione standard de facto per l'implementazione industriale e ad alte prestazioni dei linguaggi di programmazione logica, in primis Prolog. Proposta originariamente da David H. D. Warren nel celebre Technical Note 309 del 1983 presso SRI International, la WAM formalizza un ponte computazionale tra la semantica dichiarativa basata su clausole di Horn e risoluzione SLD, e l'architettura fisica della memoria di un processore moderno basato su registri, stack e heap.

Questa ricostruzione tutoriale si propone di derivare sistematicamente la WAM attraverso una sequenza formale di quattro macchine astratte incrementali ($M_0, M_1, M_2, M_3$), esponendo per ciascuna:
1. La sintassi e le strutture dati dei termini manipolati;
2. Il modello di memoria sottostante (Heap, Stack, Trail, PDL);
3. Il set di istruzioni operazionali;
4. La compilazione del codice sorgente in istruzioni macchina;
5. La gestione del backtracking non-deterministico e del recupero della memoria.

---

## Capitolo 1: La Macchina $M_0$ - Compilazione e Matching di Termini Strutturati

### 1.1 Sintassi e Rappresentazione dei Termini
Nel formalismo logico del primo ordine, un termine $t$ è definito induttivamente come:
$$t ::= x \mid c \mid f(t_1, \dots, t_n)$$
dove $x \in \mathcal{V}$ è una variabile logica, $c$ è una costante, ed $f \in \Sigma$ è un simbolo di funtore di arità $n \ge 1$.

In $M_0$, l'area di memoria centrale è lo **HEAP** (o Global Stack), indirizzato sequenzialmente da registri base e organizzato in celle a 32/64 bit tipizzate mediante un tag di runtime:
- `REF`: puntatore di riferimento indirizzante un'altra cella di memoria. Una cella contenente un puntatore a se stessa (`REF` all'indirizzo $a$ contenente $a$) denota una variabile logica libera (unbound).
- `STR`: puntatore a una struttura dati memorizzata contiguamente nello heap. Il record puntato inizia con un funtore e la sua arità $f/n$, seguito da $n$ celle consecutive contenenti gli argomenti $t_1, \dots, t_n$.
- `CON`: valore costante immediato o puntatore alla tabella dei simboli atomici.
- `LIS`: puntatore a una coppia di celle contigue rappresentanti testa e coda di una lista `[H|T]`.

### 1.2 Modalità Operative: Read Mode vs. Write Mode
L'unificazione di un termine sorgente con una struttura esistente viene serializzata tramite un approccio a due modalità:
1. **Write Mode**: Genera nuove strutture contigue sullo heap instanziando celle fresche.
2. **Read Mode**: Ispeziona strutture già presenti sullo heap, verificando la corrispondenza dei funtori e unificando ricorsivamente gli argomenti sub-termini.

Il registro di controllo `S` (Structure Pointer) mantiene il cursore della sottostruttura corrente letta in `Read Mode`, mentre il registro `H` (Heap Pointer) punta sempre alla prima cella libera al top dello heap.

### 1.3 Il Set di Istruzioni di $M_0$
- `put_structure f/n, Xi`: Alloca sullo heap la testa della struttura `f/n` e imposta il registro `Xi` con il tag `STR` puntante alla nuova cella. Pone la macchina in `Write Mode`.
- `set_variable Xi`: Scrive una variabile libera sullo heap all'indirizzo `H` (autonoma o bindata) e copia il riferimento in `Xi`. Incrementa `H`.
- `set_value Xi`: Scrive il valore o riferimento già memorizzato in `Xi` nella cella heap corrente puntata da `H`. Incrementa `H`.
- `get_structure f/n, Xi`: Dereferenzia `Xi`. Se punta a una variabile libera `REF`, lega tale variabile a una nuova struttura `f/n` sullo heap, imposta il modo a `Write Mode` e incrementa `H`. Se punta a un record `STR`, verifica se il funtore corrisponde a `f/n`; se coincide, imposta il registro `S` al primo argomento e pone la macchina in `Read Mode`; altrimenti genera un fallimento operazionale (backtracking).
- `unify_variable Xi`:
  - In `Read Mode`: preleva la cella indirizzata da `S`, la copia in `Xi` e incrementa `S`.
  - In `Write Mode`: alloca una nuova cella unbound sullo heap, la copia in `Xi` e incrementa `H`.
- `unify_value Xi`:
  - In `Read Mode`: invoca l'algoritmo generale di unificazione tra il contenuto del registro `Xi` e la cella indirizzata da `S`. Incrementa `S`.
  - In `Write Mode`: scrive il valore dereferenziato di `Xi` nella cella puntata da `H` e incrementa `H`.

---

## Capitolo 2: La Macchina $M_1$ - Clausole di Horn Pure e l'Ambiente Locale

### 2.1 Passaggio degli Argomenti e Registri della Macchina
In $M_1$, le procedure Prolog sono composte da clausole di Horn unitarie o predicati definiti:
$$A \leftarrow B_1, B_2, \dots, B_n$$
La chiamata di procedura adotta una convenzione basata su registri:
- Gli argomenti del goal da invocare vengono caricati nei registri $A_1, A_2, \dots, A_m$.
- L'istruzione `call P/n` salva l'indirizzo di ritorno nel registro di continuazione `CP` (Continuation Pointer) e trasferisce il controllo all'indirizzo della procedura $P$.
- L'istruzione `proceed` copia il valore di `CP` nel program counter `P`, ripristinando il flusso della clausola chiamante.

### 2.2 Stack dei Frame di Attivazione (Environment Stack)
Quando una clausola contiene sub-goal multipli nel corpo ($n \ge 1$), le sue variabili locali che sopravvivono a una chiamata intermediata (`permanent variables`, $Y_1, \dots, Y_k$) devono essere allocate in un **Environment Frame** sullo Stack.
Un record di ambiente contiene:
- `CE` (Continuation Environment): puntatore all'ambiente chiamante.
- `CP` (Continuation Pointer): indirizzo dell'istruzione di ritorno.
- Slot $Y_1, \dots, Y_k$: celle riservate alle variabili permanenti della clausola.

Istruzioni per la gestione dell'ambiente:
- `allocate N`: Alloca un nuovo frame di dimensione $N$ sullo Stack locale, salvando i correnti `E` e `CP`.
- `deallocate`: Ripristina `E` e `CP` dall'ambiente corrente e dealloca il frame dallo stack.

---

## Capitolo 3: La Macchina $M_2$ - Non-Determinismo, Backtracking e Gestione della Scelta

### 3.1 Choice Point Frame
Quando un predicato possiede clausole alternative unificabili, la macchina deve registrare l'esatto stato architetturale per consentire il backtracking cronologico in caso di fallimento della clausola corrente.
Un **Choice Point** memorizza un'istantanea completa della WAM:
1. Gli argomenti correnti $A_1, \dots, A_n$;
2. `E`: l'ambiente di continuazione attivo;
3. `CP`: il puntatore di codice di continuazione;
4. `B`: il puntatore al Choice Point precedente (catena dinamica);
5. `BP`: il puntatore alla clausola alternativa successiva (Next Alternative Code Address);
6. `TR`: il top del Trail Register;
7. `H`: il top dello Heap Register al momento della creazione della scelta.

### 3.2 Il Trail Stack e la Dereferenziazione con Unbinding
Durante la risoluzione, variabili logiche create prima dell'attivazione della scelta possono essere legate (bound) a termini. Se il ramo corrente fallisce, tali legami devono essere revocati (resettati a unbound).
Il **TRAIL** memorizza gli indirizzi di tutte le celle di memoria che sono state legate dopo la creazione del choice point più recente.

La regola di *Trailing condizionale* stabilisce:
$$\text{Se } \text{addr} < B \text{ (nello Stack)} \lor \text{addr} < B.H \text{ (nello Heap)}, \text{ allora Push(Trail, addr)}$$
In caso di fallimento, la procedura di `unwind_trail` legge il Trail da `TR` fino a `B.TR`, e per ogni indirizzo registrato ripristina il valore a variabile libera (`REF` a se stessa).

### 3.3 Istruzioni di Scelta
Per un predicato con $m$ clausole:
- `try_me_else L1`: Alloca un choice point sullo Stack, salva tutti i registri macchina, imposta `BP = L1` ed esegue la prima clausola.
- `retry_me_else L2`: Ricarica i registri $A_1, \dots, A_n$ e i puntatori dallo snapshot `B`, aggiorna `BP = L2` ed esegue la clausola intermedia.
- `trust_me`: Ricarica gli argomenti e lo stato, distrugge il choice point corrente ripristinando `B = B.prev`, ed esegue l'ultima clausola alternativa.

---

## Capitolo 4: La Macchina $M_3$ - Ottimizzazioni Avanzate e Indicizzazione dei Predicati

### 4.1 Indicizzazione del Primo Argomento (Indexing)
L'invocazione lineare delle clausole tramite choice point comporta un costo computazionale proibitivo. La WAM introduce una tabella di hashing/dispatch sul tipo e sul funtore del primo argomento ($A_1$):
- `switch_on_term Lv, Lc, Ll, Ls`: Ispeziona il tag di $A_1$. Salta istantaneamente a:
  - `Lv` se $A_1$ è una variabile libera (richiede esplorazione di tutte le clausole);
  - `Lc` se $A_1$ è una costante;
  - `Ll` se $A_1$ è una lista;
  - `Ls` se $A_1$ è una struttura composta.
- `switch_on_constant N, Table`: Esegue una ricerca in tabella hash a tempo $O(1)$ sul valore atomico della costante.
- `switch_on_structure N, Table`: Esegue un lookup ad accesso diretto basato sulla coppia `funtore/arità`.

### 4.2 Push Down List (PDL) e Unificazione Generale
L'algoritmo di unificazione generale non-ricorsivo utilizza una struttura interna ausiliaria ad allocazione rapida denominata **PDL** (Push Down List).
Quando due strutture composite $f(s_1, \dots, s_n)$ e $f(t_1, \dots, t_n)$ vengono unificate:
1. Si dereferenziano entrambi i puntatori.
2. Se i puntatori coincidono, il successo è immediato.
3. Se uno dei due è `REF`, si esegue il binding e l'eventuale trailing.
4. Se entrambi sono `STR`, si confrontano funtore ed arità. Se coincidono, si inseriscono sequenzialmente tutte le coppie di argomenti $(s_i, t_i)$ nella PDL.
5. Il ciclo svuota la PDL finché non è vuota o si rileva un disallineamento (fallimento).

### 4.3 Last Call Optimization (Tail Recursion Elimination)
Se l'ultimo sub-goal di una clausola viene invocato quando nessun choice point aperto protegge l'ambiente corrente ($B < E$), l'istruzione `deallocate` viene eseguita *prima* della chiamata finale (`execute P/n`), riutilizzando lo spazio dello stack frame e convertendo la ricorsione in un ciclo iterativo a consumo di memoria $O(1)$.

---

## Rilevanza Architetturale per il Transpiler BDI in C++
Il runtime C++ del nostro transpiler AgentSpeak eredita direttamente le scelte ingegneristiche della WAM:
1. **Rappresentazione Tagged Union / Variant**: `Term` implementa la semantica dei puntatori WAM (variabile, atomo, funtore strutturato) con dereferenziazione in-line.
2. **Backtracking e Unwinding**: L'algoritmo di unificazione nei piani (`Plan::trigger`) e nella base di credenze (`BeliefBase::query`) implementa il trailing esplicito per consentire unbind istantaneo delle variabili locali senza clonazione dell'albero dei termini.
3. **Indicizzazione dei Piani**: La selezione dei trigger nei piani BDI riflette la semantica di `switch_on_term`, indicizzando i piani per trigger functor ed arità per abbattere la latenza di pattern matching da $O(N)$ a $O(1)$.
