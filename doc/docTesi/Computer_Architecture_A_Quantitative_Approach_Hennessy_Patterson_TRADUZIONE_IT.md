# Computer Architecture: A Quantitative Approach
**Autori:** John L. Hennessy, David A. Patterson  
**Anno:** 2017 (6ª Edizione) / 2011 (5ª Edizione)  
**Editore:** Morgan Kaufmann / Elsevier  
**Titolo Originale:** *Computer Architecture: A Quantitative Approach*  
**Traduzione Integrale e Fedele delle Sezioni Cardine ad Uso Accademico**

---

## 1. Principi Quantitativi della Progettazione Architetturale

La moderna progettazione dell'hardware e del software ad alte prestazioni non si basa su regole empiriche astratte, ma su metriche quantitative rigorose: latenza, throughput, efficienza energetica e consumo di banda di memoria.

### 1.1 La Legge di Amdahl
La Legge di Amdahl quantifica il guadagno velocistico massimo (*Speedup*) ottenibile migliorando una frazione specifica $F_{\text{enh}}$ di un sistema con un fattore di accelerazione $S_{\text{enh}}$:
$$\text{Speedup}_{\text{overall}} = \frac{1}{(1 - F_{\text{enh}}) + \frac{F_{\text{enh}}}{S_{\text{enh}}}}$$
*Implicazione Ingegneristica:* Ottimizzare una routine che occupa solo il 5% del tempo di ciclo di un agente BDI produce un impatto complessivo trascurabile. L'ottimizzazione deve concentrarsi sistematicamente sulla frazione dominante del tempo di clock: il ciclo di scansione della memoria, il pattern matching delle credenze e l'aggiornamento delle intenzioni.

### 1.2 La Legge di Moore e la Fine del Denard Scaling
Mentre il numero di transistor per chip è cresciuto esponenzialmente per decenni (Legge di Moore), la fine della scalatura di Dennard attorno al 2005 ha congelato la frequenza di clock massima delle CPU nell'intervallo tra 3 e 5 GHz a causa dei limiti di dissipazione termica (*Power Wall*). Da quel momento, le prestazioni non aumentano aumentando la frequenza grezza, ma sfruttando il parallelismo a livello di istruzione (ILP), i vettori SIMD/AVX e soprattutto la corretta gestione della gerarchia di memoria.

---

## 2. La Gerarchia di Memoria e il Modello delle 3 C

La disparità crescente tra la velocità di calcolo della CPU e la latenza della DRAM (il fenomeno del *Memory Wall*) rende la gerarchia di memoria il fattore più critico per le prestazioni software.

### 2.1 I Livelli della Gerarchia
- **Registri della CPU**: ~1 ciclo di clock (0.3 - 0.5 ns), capacità ~1 KB.
- **Cache L1 (I-Cache e D-Cache)**: 3–5 cicli (~1–1.5 ns), capacità 32–64 KB per core.
- **Cache L2**: 10–14 cicli (~3–4 ns), capacità 256–512 KB per core.
- **Cache L3 (Condivisa)**: 35–50 cicli (~10–15 ns), capacità 8–32 MB.
- **Memoria Principale (DRAM)**: 150–250 cicli (~50–80 ns), capacità 16–64 GB.

Quando una CPU subisce un fallimento di cache (*cache miss*) che richiede l'accesso alla DRAM, il processore rimane in stallo per centinaia di cicli di clock.

### 2.2 Il Modello delle 3 C per i Cache Miss
Hennessy e Patterson introducono la classica tassonomia delle tre cause fondamentali dei miss di cache:
1. **Compulsory Miss (Cold Miss)**: Si verifica al primo accesso assoluto a un blocco di memoria mai caricato in precedenza. Inevitabile a meno di prefetching predittivo hardware o software.
2. **Capacity Miss**: Si verifica quando la dimensione dell'insieme di lavoro attivo (*Working Set*) del programma supera la capacità fisica totale della cache, costringendo il controllore ad espellere linee riutilizzabili.
3. **Conflict Miss (Collision Miss)**: Si verifica nelle cache con associatività limitata (ad es. set-associative a 8 vie o direct-mapped) quando molteplici blocchi di memoria collidono nello stesso set di linee, sebbene la cache non sia completamente satura.

### 2.3 Principi di Località
- **Località Temporale**: Se un dato viene referenziato, tenderà ad essere riutilizzato a breve.
- **Località Spaziale**: Se un dato viene referenziato, gli indirizzi contigui adiacenti tenderanno ad essere referenziati a breve. I controllori di memoria caricano i dati a blocchi indivisibili denominati **Cache Lines**, tipicamente di **64 byte**.

---

## 3. Modello Roofline: Compute-Bound vs. Memory-Bound

Il Modello Roofline modella le prestazioni massime teoriche (in GFLOP/s o Giga-Operazioni/s) in funzione dell'*Intensità Operativa* $I$ (operazioni per byte trasferito dalla DRAM):
$$\text{Prestazione Massima} = \min(\text{Picco Operazioni CPU}, I \times \text{Banda di Memoria DRAM})$$
- Se un algoritmo presenta una bassa intensità operativa (tanti salti tramite puntatori, pochi calcoli per byte letto), risiede nella regione **Memory-Bound**: la CPU trascorre la quasi totalità del tempo in attesa della RAM, rendendo inutili le ottimizzazioni di calcolo vettoriale.
- L'approccio Data-Oriented Design trasforma gli algoritmi BDI da Memory-Bound a Compute-Bound, impaccando i dati contiguamente per sfruttare l'intera linea di cache a 64 byte.

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
Nel nostro motore BDI in C++:
1. **Allineamento a 64 Byte e Cache Lines**: Le strutture cardine `Agent`, `Event` e `Belief` sono progettate per eliminare i Capacity e Conflict Miss, mantenendo le proprietà calcolate raggruppate in vettori sequenziali (`std::vector<Belief>`).
2. **Eliminazione degli Indirizzamenti Sparsi**: I linguaggi BDI basati su JVM (Jason) soffrono drammaticamente di cache miss continui poiché ogni oggetto Java richiede un puntatore a 64 bit sparso sullo heap. La transpilazione in C++ elimina i puntatori sparsi, garantendo accesso sequenziale ad altissima località spaziale.
