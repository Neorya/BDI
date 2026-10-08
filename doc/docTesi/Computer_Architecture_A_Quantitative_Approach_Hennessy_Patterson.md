# Computer Architecture: A Quantitative Approach (Sixth Edition)

**Autori:** John L. Hennessy e David A. Patterson (Vincitori del Premio Turing ACM 2017)  
**Anno:** 2017 (Sesta Edizione)  
**Editore:** Morgan Kaufmann / Elsevier  
**ISBN:** 978-0-12-811905-1

---

## 1. Obiettivo e Tesi Principale
Considerato universalmente il testo definitivo e la bibbia assoluta dell'architettura dei calcolatori moderni, il capolavoro di John Hennessy (Stanford) e David Patterson (UC Berkeley) ha rivoluzionato l'ingegneria informatica introducendo l'approccio quantitativo basato su metriche empiriche rigorose: rapporto costo/prestazioni, consumo energetico, gerarchia di memoria e parallelismo hardware.

---

## 2. Architettura e Concetti Chiave

### 2.1 La Gerarchia di Memoria (Memory Hierarchy Design)
Il testo analizza nel dettaglio l'evoluzione delle cache nei processori moderni:
- **Latenze Tipiche di Accesso:**
  - Registri CPU: 1 ciclo di clock (0.5 ns);
  - Cache L1 (32–64 KB): 4–5 cicli (1–1.5 ns);
  - Cache L2 (256–512 KB): 10–14 cicli (3–4 ns);
  - Cache L3 (8–32 MB condivisa): 35–50 cicli (10–15 ns);
  - DRAM Principale: 150–300 cicli (50–100 ns).
- **Cache Lines (Blocchi da 64 Byte):** Il trasferimento tra memoria e cache non avviene mai per singoli byte o parole, ma in blocchi indivisibili da 64 byte.

### 2.2 Principio di Località (Locality of Reference)
1. **Località Temporale:** Se un dato viene referenziato, tenderà ad essere riutilizzato nel prossimo futuro immediato.
2. **Località Spaziale:** Se un dato viene referenziato, gli indirizzi di memoria contigui tenderanno ad essere referenziati a breve.
- Qualsiasi struttura dati a puntatori sparsi distrugge la località spaziale, riempiendo la cache line di dati inutilizzati e saturando la banda del bus di memoria.

### 2.3 Pipelining, Branch Prediction e Instruction-Level Parallelism (ILP)
Le CPU moderne sono macchine out-of-order e superscalari. I branch non predicibili (come le vtable del polimorfismo dinamico) causano lo svuotamento della pipeline (*pipeline flush*), con penalità da 15 a 20 cicli per ogni predizione errata.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Il Modello Hardware Sottostante a VESNAPRO C++:** Le tesi e le equazioni quantitative di Hennessy e Patterson costituiscono il cardine del Capitolo 2 e 4 della nostra tesi. La scelta di abbandonare le architetture ad agenti su JVM è motivata scientificamente dai numeri empirici presentati da Hennessy e Patterson sulla latenza della DRAM.
2. **Ingegneria C++ ad Alte Prestazioni:** In *VESNAPRO C++*, tutte le strutture dati sono state disegnate per allinearsi ai blocchi da 64 byte, massimizzando la località spaziale e temporale e riducendo a zero i cache miss nel ciclo di deliberazione dell'agente.
