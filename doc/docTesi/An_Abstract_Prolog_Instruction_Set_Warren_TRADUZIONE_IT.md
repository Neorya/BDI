# An Abstract Prolog Instruction Set
**Autore:** David H. D. Warren  
**Anno:** 1983  
**Istituzione:** Artificial Intelligence Center, SRI International, Menlo Park, California  
**Technical Note:** 309  
**Titolo Originale:** *An Abstract Prolog Instruction Set*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## 1. Introduzione e Motivazioni Ingegneristiche

Il presente rapporto descrive una specifica formale per una macchina astratta a registri concepita espressamente per l'esecuzione efficiente del linguaggio di programmazione Prolog. La motivazione fondamentale di questa architettura risiede nella constatazione che gli interpreti classici di Prolog basati sulla manipolazione dinamica di alberi di sintassi e sullo structure sharing soffrono di overhead inaccettabili in termini di tempo di decodifica, gestione della memoria e traffico di bus.

L'architettura proposta, denominata in seguito **Warren's Abstract Machine (WAM)**, converte il problema dell'unificazione simbolica e della risoluzione logica in sequenze lineari di istruzioni macchina compilate, equiparabili per velocità di esecuzione al codice generato da compilatori per linguaggi procedurali convenzionali come Pascal, C o Lisp.

---

## 2. Aree di Dati e Strutture di Memoria

La memoria astratta della macchina si compone di cinque registri principali e quattro aree di memoria distinte:

### 2.1 Spazi di Memoria
1. **Code Area**: Contiene il codice istruzioni compilato per le procedure Prolog e le tabelle di salto di indicizzazione.
2. **Heap (Global Stack)**: Spazio a crescita ascendente in cui vengono allocate le strutture composite di lunga vita (termini strutturati, liste) e le variabili logiche globalizzate che sopravvivono all'attivazione della clausola.
3. **Local Stack**: Spazio a crescita ascendente contenente sia i *Frame di Ambiente* (per la memorizzazione di variabili permanenti e continuazioni) sia i *Choice Point Frame* (per il salvataggio dello stato in corrispondenza di biforcazioni non-deterministiche).
4. **Trail**: Vettore di indirizzi di celle di memoria che sono state legate durante l'esecuzione e che devono essere ripristinate allo stato unbound in caso di backtracking.
5. **Push-Down List (PDL)**: Stack ausiliario e compatto utilizzato esclusivamente dalla routine di unificazione generale per gestire la visita ricorsiva delle sottostrutture senza allocare memoria dinamica generale.

### 2.2 Registri Fondamentali della CPU Astratta
- `P`: Program Counter, punta all'istruzione successiva da decodificare ed eseguire.
- `CP`: Continuation Pointer, indirizzo di ritorno all'istruzione successiva al termine della chiamata corrente.
- `E`: Environment Pointer, punta al frame di ambiente attivo sul Local Stack.
- `B`: Backtrack Pointer, punta al choice point più recente sul Local Stack.
- `H`: Heap Pointer, punta alla prima locazione libera al top dello Heap.
- `TR`: Trail Pointer, punta alla prima locazione libera nel Trail Stack.
- `S`: Structure Pointer, registro interno che punta alla cella corrente durante il matching di strutture in Read Mode.
- `mode`: Registro a singolo bit che discrimina tra `READ` (ispezione e unificazione) e `WRITE` (costruzione di nuovi termini).
- `A1, A2, ..., An`: Registri di argomento e registri temporanei usati per il passaggio parametri tra predicati.

---

## 3. Classificazione e Sintassi delle Istruzioni

Il set di istruzioni WAM si articola formalmente in cinque classi funzionali:

### 3.1 Istruzioni di Argomento: `put_*`
Utilizzate dalla clausola chiamante per preparare i dati nei registri di argomento $A_i$ prima di invocare una procedura:
- `put_variable Xn, Ai`: Alloca una nuova variabile non instanziata sullo Heap, inserisce un riferimento circolare all'indirizzo corrispondente sia in `Xn` sia in `Ai`.
- `put_value Xn, Ai`: Copia il riferimento o valore contenuto nel registro temporaneo/permanente `Xn` nel registro di argomento `Ai`.
- `put_unsafe_value Yn, Ai`: Se la variabile permanente `Yn` punta a una cella sul Local Stack all'interno dell'ambiente corrente pronto per essere deallocato, globalizza la variabile spostandola sullo Heap prima di passarne il riferimento in `Ai`, prevenendo la comparsa di dangling pointers.
- `put_structure f/n, Ai`: Alloca una cella sullo Heap con funtore `f/n`, e carica in `Ai` un puntatore con tag `STR` a tale indirizzo.
- `put_list Ai`: Inizializza una cella di tipo `LIS` sullo Heap e ne memorizza il puntatore in `Ai`.

### 3.2 Istruzioni di Testa: `get_*`
Posizionate all'inizio di una clausola per confrontare gli argomenti formali della testa con gli argomenti effettivi passati nei registri $A_i$:
- `get_variable Xn, Ai`: Assegna direttamente il valore di `Ai` al registro `Xn`. Se `Xn` non era instanziata, acquisisce l'identità dell'argomento.
- `get_value Xn, Ai`: Invoca l'unificatore generale per unificare il contenuto già presente in `Xn` con quello presente in `Ai`.
- `get_structure f/n, Ai`: Dereferenzia `Ai`. Se è una variabile non legata, la lega a una nuova struttura `f/n` allocata sullo Heap e imposta `mode = WRITE`. Se è una struttura con funtore identico `f/n`, imposta il registro `S` all'indirizzo del suo primo argomento e setta `mode = READ`. Altrimenti, scatena un fallimento immediato.
- `get_list Ai`: Simile a `get_structure`, ma specializzata per liste `[H|T]` con arità 2.
- `get_constant c, Ai`: Verifica se il valore dereferenziato di `Ai` coincide con la costante `c`.

### 3.3 Istruzioni di Unificazione: `unify_*`
Seguono immediatamente una `get_structure`, `get_list`, `put_structure` o `put_list` per processare sequenzialmente ciascun elemento costituente la struttura:
- `unify_variable Xn`: In modalità `READ`, estrae la cella puntata da `S` e la salva in `Xn` (incrementando `S`). In modalità `WRITE`, alloca una variabile libera sullo Heap e la memorizza in `Xn` (incrementando `H`).
- `unify_value Xn`: In modalità `READ`, chiama l'unificazione completa tra `Xn` e `*S` (incrementando `S`). In modalità `WRITE`, scrive il valore di `Xn` sullo Heap (incrementando `H`).
- `unify_void n`: Salta $n$ posizioni senza effettuare binding (ottimizzazione per variabili anonime `_`).

### 3.4 Istruzioni di Flusso di Controllo
- `call P, N`: Salva `CP` puntante all'istruzione successiva, imposta il numero di variabili vive a $N$ per consentire l'eventuale garbage collection dello stack, e salta all'indirizzo del predicato `P`.
- `execute P`: Salto incondizionato (Tail Call). Invoca `P` riutilizzando il frame corrente senza aggiornare `CP`.
- `proceed`: Ritorno da procedura unitaria (senza corpo). Assegna `P = CP`.
- `allocate`: Riserva memoria sul Local Stack per un nuovo frame di ambiente, memorizzando il vecchio puntatore `E` e il registro `CP`.
- `deallocate`: Recupera il vecchio `E` e `CP` dal frame corrente, accorciando il Local Stack prima dell'esecuzione dell'ultimo goal della clausola.

### 3.5 Istruzioni di Scelta e Non-Determinismo
- `try_me_else Label`: Alloca un nuovo Choice Point salvando $A_1 \dots A_n$, `E`, `CP`, `B`, `TR`, `H`, e imposta `BP = Label`.
- `retry_me_else Label`: Ripristina i registri dallo snapshot del Choice Point attivo e aggiorna `BP = Label`.
- `trust_me`: Ripristina lo stato dal Choice Point corrente e rimuove il Choice Point dal Local Stack (`B = B->prev`).

---

## 4. Analisi di Correttezza e Ottimizzazioni di Efficienza

Warren dimostra che questa macchina garantisce:
1. **Assenza di Overhead di Interpretazione**: Le clausole Prolog deterministicamente risolvibili (ad es. funzioni aritmetiche o predicati funzionali) vengono eseguite con lo stesso numero di accessi alla memoria di codice procedurale C compilato.
2. **Conservazione della Memoria tramite Deallocazione Precoci**: Con l'accoppiamento di `deallocate` e `execute`, le chiamate ricorsive destre non consumano spazio sullo stack locale, mantenendo la complessità spaziale a $O(1)$.
3. **Linearizzazione dell'Unificazione**: La separazione tra modalità `READ` e `WRITE` evita la creazione preventiva di strutture temporanee sullo heap quando una clausola necessita unicamente di verificare la corrispondenza dei pattern.
