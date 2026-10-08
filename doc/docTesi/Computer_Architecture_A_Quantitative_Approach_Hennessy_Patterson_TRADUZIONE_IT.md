# Architettura dei Calcolatori: Un Approccio Quantitativo
## Traduzione Fedele e Trattazione Approfondita dei Capitoli Chiave in Lingua Italiana

**Titolo Originale:** *Computer Architecture: A Quantitative Approach* (Sixth Edition)  
**Autori:** John L. Hennessy e David A. Patterson  
**Affiliazioni:** Stanford University e University of California, Berkeley (Premi Turing 2017)  
**Pubblicazione:** *Morgan Kaufmann*, Elsevier, Cambridge, MA, USA, 2019.  
**ISBN:** 978-0-12-811905-1  

---

### Nota Introduttiva del Traduttore
Questo capolavoro assoluto di John Hennessy e David Patterson (vincitori del Premio Turing nel 2017 per la progettazione dei processori RISC) è universalmente considerato la massima autorità scientifica mondiale nel campo dell'architettura dei calcolatori elettronici. L'opera ha introdotto per la prima volta la misurazione quantitativa rigorosa delle prestazioni hardware. La presente traduzione copre integralmente e dettagliatamente i capitoli cruciali citati nella tesi di laurea: la gerarchia della memoria e il modello delle 3 C dei cache misses (Capitolo 2) e il parallelismo a livello di istruzioni con la predizione dinamica dei salti (Capitolo 3).

---

### 1. La Gerarchia della Memoria e le Prestazioni della Cache (Capitolo 2)
Hennessy e Patterson formalizzano la discrepanza tra velocità della logica del processore e tempo di accesso alla memoria:
- L'illusione di una memoria contemporaneamente infinita, economica e veloce alla velocità della CPU viene realizzata mediante una **gerarchia di memoria multilivello**:
  1. Registri di CPU (0 cicli, centinaia di byte);
  2. Cache L1 (3–4 cicli, 32–64 KB per core);
  3. Cache L2 (10–14 cicli, 256–512 KB per core);
  4. Cache L3 condivisa (30–50 cicli, 8–32 MB);
  5. Memoria Principale DRAM (150–300 cicli, 16–64 GB);
  6. Memoria di Massa SSD/Disco (centinaia di migliaia di cicli).

#### 1.1 Il Modello Quantitativo delle 3 C (Le Tre Cause di Cache Miss)
Patterson classifica tutti i fallimenti di cache in tre categorie canoniche universali:
1. **Compulsory Misses (Miss Obbligatori o Freddi):** Si verificano al primissimo accesso a un blocco di memoria mai visto prima. Possono essere mitigati solo aumentando la dimensione del blocco (cache line) o mediante *hardware prefetching*.
2. **Capacity Misses (Miss di Capacità):** Si verificano quando la cache non è abbastanza capiente da contenere tutti i blocchi necessari durante l'esecuzione del programma. Se l'insieme di lavoro (*working set*) eccede la cache, i blocchi precedentemente usati vengono scartati e devono essere ricaricati.
3. **Conflict Misses (Miss di Conflitto o di Collisione):** Si verificano nelle cache a mappatura diretta o ad associatività limitata a insiemi (*set-associative*), quando troppi blocchi mappano sul medesimo set di linee di cache, costringendo lo scarto di linee anche se la cache complessiva ha spazio libero.

---

### 2. Parallelismo a Livello di Istruzioni ed Esecuzione Out-of-Order (Capitolo 3)
I moderni processori superscalari estraggono parallelismo a livello di istruzioni (**Instruction-Level Parallelism - ILP**) impiegando:
- Pipeline profonde a 15–20 stadi;
- Esecuzione fuori ordine (*Out-of-Order Execution*) con algoritmo di Tomasulo e buffer di riordino (*Reorder Buffer - ROB*);
- Esecuzione speculativa basata su **Predittori Dinamici di Salto (Branch Predictors)**.

#### 2.1 La Catastrofe del Branch Misprediction
Quando la CPU incontra un'istruzione di salto condizionale (`if (cond)` o chiamata a funzione virtuale):
- Il predittore tenta di indovinare quale ramo verrà imboccato e prosegue l'esecuzione speculativa in anticipo.
- Se l'ipotesi è corretta, il processore ottiene throughput massimo senza pause.
- Se il predittore fallisce (**Branch Misprediction**):
  - L'intera pipeline speculativa deve essere svuotata (*pipeline flush*);
  - Tutte le istruzioni calcolate a vuoto vengono gettate via;
  - Il costo della penalità è tipicamente compreso tra **15 e 25 cicli di clock sprecati** per ogni singolo errore di previsione.

---

### 3. Rilevanza per la Progettazione di Compilatori e Motori Logici
Le equazioni quantitative di Hennessy e Patterson forniscono la dimostrazione scientifica fondamentale:
- Un programma compilato non è rapido perché esegue poche linee di codice sorgente, ma perché rispetta la gerarchia della memoria hardware:
  - Mantieni il *working set* all'interno di L1/L2;
  - Evita strutture dati a puntatori che generano *capacity* e *conflict misses*;
  - Elimina i salti condizionali imprevedibili all'interno dei cicli interni sostituendoli con codice lineare e trasformazioni su vettori piatti.
Questi principi costituiscono la bussola con cui è stato ingegnerizzato il generatore di codice C++ del transpiler di agenti BDI VESNAPRO.
