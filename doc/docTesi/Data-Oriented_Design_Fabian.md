# Data-Oriented Design: Being a Guide to Good Practice

**Autore:** Richard Fabian  
**Anno:** 2018  
**Editore:** Richard Fabian Publishing  
**ISBN:** 978-1-9164787-0-1  
**File Associato:** `Data-Oriented_Design_Fabian.pdf`

---

## 1. Obiettivo e Tesi Principale
L'opera completa di Richard Fabian è il trattato moderno di riferimento sul paradigma **Data-Oriented Design (DOD)** nell'ingegneria del software e nello sviluppo di videogiochi ad alte prestazioni. Il libro smonta la dogmatica della programmazione orientata agli oggetti classica (OOP), dimostrando che i modelli concettuali che privilegiano l'incapsulamento, il polimorfismo dinamico e le gerarchie di ereditarietà creano layout di memoria inefficienti, causando un continuo decadimento delle prestazioni hardware (*cache thrashing*). DOD propone di progettare il software partendo dal flusso e dalla trasformazione dei dati grezzi.

---

## 2. Architettura e Concetti Chiave

### 2.1 Hardware Reality e Memory Latency
- La computazione non è limitata dalla velocità di calcolo della CPU (ALU/FPU), ma dalla velocità con cui la memoria cache (L1, L2, L3) è rifornita di dati dalla RAM principale.
- Ogni volta che la CPU deve attendere un dato non presente in cache (*cache miss*), subisce uno stallo da 200 a 400 cicli di clock.

### 2.2 Array of Structures (AoS) vs. Structure of Arrays (SoA)
- **AoS (OOP Tipico):** Ogni oggetto incapsula tutti i suoi attributi in un'unica struct. Quando si itera su un solo attributo (es. posizione), l'intera struct viene caricata in cache lines da 64 byte, sprecando banda preziosa per attributi inutilizzati.
- **SoA (DOD):** Gli attributi sono memorizzati in vettori contigui paralleli (`positions[]`, `velocities[]`, `health[]`). Il caricamento in cache line è compatto al 100%, favorendo il prefetching hardware automatico e la vettorizzazione SIMD.

### 2.3 Eliminazione del Polimorfismo Dinamico
- I puntatori a vtable generano salti indiretti non predicibili dalla CPU (*branch misprediction*).
- DOD sostituisce le gerarchie polimorfiche con ID interi compatti, enumeration e tabelle lineari piatte.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Fondamento Architetturale del Capitolo 2 e 4:** Il capitolo teorico e la sezione di gestione della memoria della tesi adottano fedelmente i principi di Fabian.
2. **Progettazione delle Strutture Dati in C++:** Le strutture interne dell'interprete BDI (elenco delle credenze, buffer degli eventi, pool delle intenzioni) in *VESNAPRO C++* abbandonano alberi a puntatori sparsi in favore di vettori contigui (`std::vector`, buffer preallocati) e strutture termiche indicizzate numericamente, garantendo massima *cache locality* a 60 FPS.
