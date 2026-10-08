# Computer Architecture: A Quantitative Approach (Sixth Edition)

**Autori:** John L. Hennessy (Stanford University) e David A. Patterson (UC Berkeley)  
*(Vincitori del Premio Turing ACM 2017 per i contributi alle architetture RISC e quantitative)*  
**Anno:** 2017 (Sesta Edizione)  
**Editore:** Morgan Kaufmann / Elsevier, Cambridge, Massachusetts  
**ISBN:** 978-0-12-811905-1  
**File Associato:** `Computer_Architecture_A_Quantitative_Approach_Hennessy_Patterson.md`

---

## 1. Quadro Generale e Motivazione Scientifica
Definito all'unanimità la bibbia assoluta dell'architettura dei calcolatori moderni, il testo di Hennessy e Patterson ha rivoluzionato l'ingegneria informatica mondiale sostituendo l'approccio descrittivo qualitativo con l'**approccio quantitativo basato su misurazioni empiriche rigorose**. Gli autori insegnano a valutare qualsiasi scelta di design software e hardware attraverso metriche misurabili: CPI (Cycles Per Instruction), consumo energetico, gerarchia di memoria e sfruttamento del parallelismo a livello di istruzione, dati e thread.

---

## 2. Struttura e Analisi Dettagliata per Capitoli del Trattato

### Chapter 1: Fundamentals of Quantitative Design and Analysis
- Principi fondamentali di progettazione hardware: Legge di Amdahl, metriche di throughput vs. latenza, equazione delle prestazioni della CPU:
  $$\text{Execution Time} = \text{IC} \times \text{CPI} \times \text{Clock Cycle Time}$$
  dove $\text{IC}$ è l'Instruction Count e $\text{CPI}$ sono i cicli medi per istruzione.

### Chapter 2: Memory Hierarchy Design (Il Cuore delle Prestazioni)
Trattazione approfondita della gerarchia delle cache:
- **Latenze e Gerarchie Tipiche su Processori Moderni:**
  - Registri CPU: 1 ciclo (< 0.5 ns);
  - Cache L1 (32–64 KB per core): 4–5 cicli (~1.2 ns);
  - Cache L2 (256–512 KB per core): 12–14 cicli (~3.5 ns);
  - Cache L3 (8–32 MB condivisa): 40–50 cicli (~12 ns);
  - Memoria Principale DRAM: 200–300 cicli (60–100 ns).
- **Le 3C dei Cache Miss:**
  1. *Compulsory Misses (Cold start):* Il primo accesso assoluto al dato;
  2. *Capacity Misses:* La cache è troppo piccola per contenere tutti i dati del working set;
  3. *Conflict Misses:* Due dati collidono sulla medesima linea di cache per limiti di associatività.
- **I Principi di Località:**
  - *Località Temporale:* Un dato usato di recente tenderà ad essere riusato a breve;
  - *Località Spaziale:* Gli elementi contigui in memoria a un dato letto tenderanno ad essere letti subito dopo. L'intero sottosistema hardware è ottimizzato per trasferire blocchi continui da **64 byte** (*cache lines*).

### Chapter 3: Instruction-Level Parallelism and Pipelining
- Architetture superscalari out-of-order, esecuzione speculativa, branch prediction dinamica.
- **La Penalità dei Branch Misprediction:** Se la CPU predice erroneamente un salto condizionale (es. a causa di un dispatch dinamico su vtable non predicibile), l'intera pipeline di istruzioni speculative (15–20 stadi) deve essere svuotata con pesantissima perdita di cicli di clock.

### Chapter 4: Data-Level Parallelism (Vector Architectures & SIMD)
- Istruzioni vettoriali moderne (AVX-512, Neon) che elaborano array contigui di dati in parallelo.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Fondamento Quantitativo della Tesi:**
   Il Capitolo 2 e 4 della nostra tesi adotta i modelli matematici e le tabelle empiriche di latenza di Hennessy e Patterson per dimostrare che il design dell'interprete BDI deve essere guidato dalla **località spaziale dei dati**.
2. **Ottimizzazione del Codice C++17:**
   Applicando i principi di Hennessy e Patterson, in *VESNAPRO C++* abbiamo:
   - Allineato le strutture dei termini alle linee da 64 byte;
   - Evitato il polimorfismo dinamico con vtable per prevenire lo svuotamento delle pipeline superscalari;
   - Organizzato le credenze in blocchi contigui adatti al prefetching hardware della CPU.
