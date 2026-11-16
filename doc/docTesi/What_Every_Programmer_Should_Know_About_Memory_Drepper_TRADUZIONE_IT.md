# What Every Programmer Should Know About Memory
**Autore:** Ulrich Drepper  
**Anno:** 2007  
**Pubblicazione:** *Red Hat, Inc.* (Technical Report, 114 pp.)  
**Titolo Originale:** *What Every Programmer Should Know About Memory*  
**Sintesi delle Parti Chiave ad Uso Tesi**

---

## Abstract / Obiettivo

Il documento descrive in profondità il funzionamento dell'hardware della memoria moderna (DRAM, SRAM, cache CPU L1/L2/L3, TLB, memoria virtuale, NUMA) e mostra come le scelte sulle strutture dati e sui pattern di accesso in C/C++ determinino ordini di grandezza di differenza nelle prestazioni reali.

---

## 1. Gerarchia della Memoria e Costo dei Cache Miss

- La CPU moderna non accede quasi mai direttamente alla DRAM per singole parole senza passare dalle cache.
- Un accesso in **L1d** costa ~3–4 cicli, in **L2** ~10–14 cicli, in **L3** ~40+ cicli, mentre un **cache miss fino alla DRAM** costa ~150–200+ cicli di stallo della pipeline.
- La memoria viene trasferita esclusivamente in **cache line** da **64 byte**: leggere anche un solo campo da 4 byte carica comunque tutti i 64 byte adiacenti.

---

## 2. Tipi di Cache Miss e Località

Drepper classifica i cache miss (modello delle 3C + Coherency):
1. **Compulsory (Cold) Miss:** primo accesso a un blocco mai caricato.
2. **Capacity Miss:** il working set supera la dimensione della cache.
3. **Conflict Miss:** più indirizzi mappano sugli stessi set associativi.
4. **Coherency Miss (False Sharing):** in contesti multi-thread, due core modificano variabili diverse che risiedono però nella **stessa cache line da 64 byte**, invalidandosi a vicenda la cache.

---

## 3. Impatto sul Codice C++ (Collegamento con *VESNAPRO C++*)

- **Strutture contigue (`std::vector`) vs Pointer-Chasing (`std::list`, `std::unordered_map`, oggetti su heap):**
  - Gli array contigui sfruttano la **spatial locality** e attivano l'**hardware prefetcher** della CPU (che anticipa le cache line successive negli accessi lineari).
  - Le strutture a puntatori (come `std::unordered_map` o oggetti Java sparsi sull'heap) causano *pointer-chasing*: ogni dereferenziazione dipende dalla precedente e impedisce il prefetching, generando stalli continui.
- **Dimensione ridotta del Working Set:** mantenere strutture compatte (es. `bdi::UnionFind` da 24 byte, che entra interamente in una singola cache line da 64 byte) massimizza la **temporal locality** in L1/L2.
