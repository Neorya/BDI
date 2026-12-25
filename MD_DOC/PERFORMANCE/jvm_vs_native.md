# Validazione Prestazionale: VEsNA-ProC++ (C++17 Nativo) vs. Jason 3.3.0 (JVM)

Uno degli obiettivi centrali della tesi **VEsNA-ProC++** è dimostrare che la compilazione Ahead-Of-Time (AOT) di AgentSpeak(L) in C++17 con strutture dati *cache-conscious* supera i limiti prestazionali e di determinismo degli interpreti BDI su JVM (come Jason) nei videogiochi real-time.

---

## 1. Il Vincolo del Frame Budget nei Videogiochi
* **60 FPS:** intero frame = **$16.66\,\text{ms}$**
* **120 FPS:** intero frame = **$8.33\,\text{ms}$**
* Sottratti rendering ($\sim 8\text{--}10\,\text{ms}$), fisica ($\sim 2\text{--}4\,\text{ms}$) e audio, all'intero sottosistema AI restano solo **$1.0\text{--}2.5\,\text{ms}$ per frame**, senza tollerare pause impreviste.

---

## 2. I 4 Colli di Bottiglia di Jason (JVM + IPC)
1. **Pause GC *Stop-The-World*:** ogni unificatore, sostituzione, letterale e nodo AST viene allocato sull'heap Java, innescando cicli di Garbage Collection non deterministici.
2. **Contenzione dei thread OS:** il modello multi-thread di Jason (un thread o pool per agente) confligge con il main loop sincrono `_process(delta)` dei game engine (Godot, Unity, Unreal).
3. **Interpretazione AST a runtime:** visite polimorfiche ricorsive e lookup su hash-map Java ad ogni ciclo di ragionamento.
4. **Serializzazione IPC testuale (JSON/WebSocket):** i motori di gioco C++/C# non possono decodificare il binario proprietario JVM (`ObjectOutputStream`), richiedendo socket e serializzazione testuale per ogni percezione/azione.

### Perché C# funziona nei Game Engine pur avendo un Garbage Collector?
Una domanda classica in sede di discussione (sollevata anche dal correlatore prof. Lagorio):
1. **Core in C++ nativo:** in Unity e Godot, rendering, fisica, collisioni e scene graph sono comunque scritti in C++ nativo; C# è usato per lo scripting di gameplay ad alto livello.
2. **Value Types e idiomi zero-allocation:** a differenza di Java standard (dove ogni oggetto non primitivo finisce sull'heap), C# offre `struct`, parametri `ref`/`in`, `stackalloc` e `Span<T>` per tenere i dati caldi sullo stack o in array piatti senza allocare per frame.
3. **Bypass del GC nei loop caldi:** quando il GC di C# crea comunque picchi in simulazioni dense, Unity usa **Burst + HPC# + DOTS/ECS** (`NativeArray<T>`) che compilano AOT un sottoinsieme *unmanaged* di C# aggirando del tutto il GC.
4. **In-process vs. JVM separata:** C# gira dentro il processo del gioco, mentre Jason unisce un interprete simbolico ad alto churn di allocazioni a una JVM esterna con bridge IPC.

---

## 3. Setup Sperimentale & Protocollo Equo 1-a-1 (3.400 Run)
* **Hardware / OS:** Intel Core i7-12700H (14 core / 20 thread), x86\_64 Linux.
* **Motori confrontati:** **VEsNA-ProC++** (`GCC -O3 -DNDEBUG -std=c++17`) vs. **Jason 3.3.0** su **OpenJDK 25 LTS** (HotSpot C2 JIT, G1GC).
* **Scala:** $17$ sub-test (`WB1`–`WB5`) $\times$ $10$ taglie ($N \in \{1, 10, 25, 50, 100, 250, 500, 1000, 2500, 5000\}$) $\times$ $2$ motori $\times$ $10$ run indipendenti (+ 5 warm-up) = **$3.400$ misurazioni**.
* **Controlli di equivalenza (che favoriscono deliberatamente Jason):**
  * Loop single-thread diretto (`agent.step()` $\leftrightarrow$ `agent.getTS().reasoningCycle()`), eliminando i thread OS di Jason;
  * Pre-parsing una tantum (`initTemplates()`) e cloning in memoria degli AST prima dei timer;
  * Mock di ambiente in memoria (`FastEnvAgArch` $\leftrightarrow$ `GameEnvironmentMock`), senza socket né JSON;
  * Mind Inspector e logging disabilitati; warm-up JIT e `System.gc()` prima di ogni run.

---

## 4. Risultati Verificati (`WB1`–`WB5`)

| Workbench / Test | VEsNA-ProC++ | Jason 3.3.0 | Guadagno C++ |
| :--- | :---: | :---: | :---: |
| **`WB1.5` Mixed Frame ($N=1{,}000$)** | **$1.035\,\text{ms}$** | $1.748\,\text{ms}$ (`p95=3.443`) | Dentro AI slice $1.50\,\text{ms}$ |
| **`WB1.5` Mixed Frame ($N=5{,}000$)** | **$4.718\,\text{ms}$** (`p95=4.992`) | $8.055\,\text{ms}$ (`p95=12.555`) | **2.5× meglio su `p95`** ($\sigma=0.21$ vs $2.41$) |
| **`WB1.3` Plan Step ($N=1 / 5{,}000$)** | $0.0005$ / $1.019\,\text{ms}$ | $0.0321$ / $4.734\,\text{ms}$ | **4.7× – 67.1×** |
| **`WB2` Live Heap (Idle / Active)** | Layout contiguo RAII | Heap live post-GC | **3.6× / 3.1× meno RAM**, **15.5×** init |
| **`WB3.2` 6-Hop Deep SLD ($N=5{,}000$)** | $21.42\,\text{ms}$ | $138.59\,\text{ms}$ | **6.5×** |
| **`WB3.3` 50-Plan Scan ($N=5{,}000$)** | $13.11\,\text{ms}$ | $53.55\,\text{ms}$ | **4.1×** |
| **`WB5.1` Percept Churn ($N=5{,}000$)** | $48.35\,\text{ms}$ | $320.90\,\text{ms}$ | **6.6×** |
| **`WB5.2` Multi-Intention ($N=5{,}000$)** | $2.92\,\text{ms}$ | $39.80\,\text{ms}$ | **13.7×** (fino a **147.2×** a basso $N$) |

### Note Statistiche & Interpretazione Onesta
* **Parità (~1×) su `WB1.4` (SLD+NAF) e `WB3.4` (KQML Flooding) a $N=5{,}000$:** una volta scaldato sui loop ripetitivi, il JIT HotSpot C2 compila in codice nativo e le operazioni su `std::string`/`std::multimap` hanno costo paragonabile tra C++ e Java. C++ mantiene però un netto vantaggio su varianza, coda `p95`, memoria e assenza di pause GC.
* **Perché `p95` supera $\mu + \sigma$:** $\mu + 1\sigma$ corrisponde a circa l'84° percentile (in una distribuzione normale), mentre il 95° percentile cade intorno a $\mu + 1.645\sigma$; inoltre su $R=10$ run `np.percentile(..., 95)` interpola tra i due run più lenti (indicatore del peggior caso tipico).
