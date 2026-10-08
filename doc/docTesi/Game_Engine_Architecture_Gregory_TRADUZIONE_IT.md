# Architettura dei Motori di Gioco
## Traduzione Accademica ed Estesa dei Capitoli Chiave in Lingua Italiana

**Titolo Originale:** *Game Engine Architecture* (Third Edition)  
**Autore:** Jason Gregory  
**Affiliazione:** Lead Programmer presso Naughty Dog (Sony Interactive Entertainment)  
**Pubblicazione:** *CRC Press*, Taylor & Francis Group, Boca Raton, FL, USA, 2018.  
**ISBN:** 978-1-138-03152-4  

---

### Abstract dell'Opera
Lo sviluppo di moderni motori per videogiochi tripla A (AAA) e simulazioni 3D interattive impone una rigorosa ingegneria dei sistemi software. Un motore di gioco deve orchestrare concorrenza, fisica, animazione, intelligenza artificiale e rendering sotto stringenti vincoli di memoria e di latenza temporale deterministica. Questa trattazione traduce ed espone approfonditamente i capitoli e le sezioni fondamentali dell'opera citati nella tesi di laurea: il sottosistema di gestione della memoria e il divieto categorico di allocazioni dinamiche nel ciclo di gioco (Capitolo 6), l'anatomia matematica e temporale del Game Loop (Capitolo 8), l'architettura dei sistemi a componenti (Entity-Component-System) e la località dei dati nella gerarchia di cache (Capitoli 15 e 16).

---

### Capitolo 6: Il Sottosistema di Gestione della Memoria (Memory Management)

#### 6.1 La Legge Fondamentale del Game Loop
Jason Gregory formula uno dei precetti più tassativi dell'ingegneria dei motori di gioco contemporanei:
> *"L'invocazione di `malloc()` o dell'operatore globale `new` di C++ all'interno del ciclo di gioco (Game Loop) ad ogni fotogramma è severamente proibita nei motori di produzione commerciali."*

#### 6.2 I Tre Difetti Strutturali dell'Allocazione Dinamica Tradizionale
1. **Latenza Imprevedibile e Costo di Chiamata:**
   - La funzione `malloc` del runtime standard è un allocatore ad uso generale progettato per un'ampia varietà di scenari di memoria. Per garantire la thread-safety, essa acquisisce tipicamente lock mutex globali ed esegue algoritmi di ricerca su liste libere (*best-fit* o *first-fit*).
   - In condizioni di contesa o espansione dello heap di sistema (`brk` o `mmap`), la latenza può schizzare da pochi nanosecondi a svariati millisecondi, causando istantanei cali di frame rate (*hiccups*).
2. **Frammentazione Estrema della Memoria (Memory Fragmentation):**
   - L'allocazione continua di oggetti eterogenei di piccole dimensioni (come nodi di credenze, eventi BDI effimeri o stringhe) e la loro deallocazione in ordine disordinato frantuma la memoria virtuale in una moltitudine di buchi isolati.
   - Dopo alcune ore di esecuzione continua della simulazione, una richiesta di allocare un blocco contiguo di modeste dimensioni (es. 64 KB per una texture o una tabella) fallirà restituendo `NULL` o sollevando `std::bad_alloc`, **anche se la quantità totale di memoria libera ammonterebbe a gigabyte**.
3. **Dispersione Spaziale e Inefficienza di Cache:**
   - L'heap standard alloca memoria ovunque vi sia spazio residuo. Questo distribuisce i puntatori a casaccio attraverso lo spazio di indirizzamento a 64 bit, distruggendo la località spaziale e costringendo la CPU a subire continue penalità di stallo per cache miss.

#### 6.3 Architettura degli Allocatori di Memoria Proprietari
I motori industriali bypassano completamente lo heap standard allocando grandi porzioni continue di memoria all'avvio del programma, suddividendole mediante **allocatori specializzati**:

##### 1. Allocatore Lineare a Stack (Stack Allocator)
- Gestisce un unico blocco contiguo di memoria pre-allocato di dimensione fissa $M$.
- Mantiene un puntatore di scorrimento (un marcatore intero `top_marker`).
- **Allocazione:** Sposta il marcatore in avanti di $S$ byte. Complessità temporale strettamente **$O(1)$** (un semplice incremento di puntatore).
- **Deallocazione:** I singoli blocchi non possono essere deallocati isolatamente; il marcatore viene riavvolto a ritroso a un punto precedentemente salvato.

##### 2. Allocatore a Frame a Doppio Buffer (Double-Buffered Frame Allocator)
- Utilizza due Stack Allocator indipendenti ($S_A$ e $S_B$).
- Durante il fotogramma corrente $N$, tutta la memoria temporanea effimera (eventi generati dagli agenti, messaggi FIPA-ACL istantanei, buffer grafici) viene allocata sequenzialmente su $S_A$.
- All'inizio del fotogramma successivo $N+1$, $S_A$ viene resettato a zero in un singolo ciclo azzerando il puntatore di testa, mentre le nuove allocazioni avvengono su $S_B$.
- **Costo di deallocazione:** Rigorosamente **zero**, con garanzia assoluta di assenza di frammentazione.

##### 3. Allocatore a Pool di Dimensione Fissa (Pool Allocator)
- Suddivide un blocco di memoria in un insieme di $K$ celle omogenee di dimensione identica prefissata (es. celle da 32 byte o 64 byte).
- Mantiene una lista concatenata interna delle celle libere (*free list*) implementata senza overhead sfruttando i byte delle celle inattive stesse.
- **Allocazione e Deallocazione:** Rimuovere o reinserire un blocco in testa alla free list richiede tempo strettamente **$O(1)$**.
- **Frammentazione:** Frammentazione esterna esattamente pari a **zero**, ideale per gestire collezioni di credenze logiche, istanze di piani BDI e descrittori di agenti.

---

### Capitolo 8: L'Anatomia Temporale del Game Loop (The Game Loop)

#### 8.1 Struttura Fondamentale del Loop
Il Game Loop è il ciclo iterativo infinito che avanza lo stato dell'universo virtuale:
```cpp
void run_game() {
    while (!quit_requested) {
        process_input();
        update_simulation();
        render_frame();
    }
}
```

#### 8.2 Modelli Temporali: Timestep Variabile vs. Timestep Fisso
1. **Timestep Variabile (`dt` variabile):**
   - Misura il tempo reale trascorso dall'ultimo frame $\Delta t = t_{\text{current}} - t_{\text{previous}}$ e aggiorna la fisica e l'IA proporzionalmente a tale valore:
     $$\vec{p}_{t+1} = \vec{p}_t + \vec{v} \cdot \Delta t$$
   - *Criticità:* Se si verifica un picco improvviso di carico di rendering, $\Delta t$ schizza da 16 ms a 100 ms. Questo porta all'instabilità numerica dei simulatori fisici (oggetti che attraversano i muri a causa del *tunneling*) e genera risposte non deterministiche nei moduli decisionali degli agenti.

2. **Semi-Fixed Accumulator Timestep (Standard Professionale):**
   - La fisica e la simulazione decisionale avanzano sempre con un intervallo discreto costante prefissato $\Delta t_{\text{fixed}}$ (ad esempio $1/60 \text{ s} \approx 16.66 \text{ ms}$).
   - Il loop accumula il tempo reale trascorso in una variabile `accumulator` ed esegue tanti sotto-passi discreti quanti necessari per smaltire l'accumulo:
```cpp
double current_time = get_real_time();
double frame_time = current_time - last_time;
last_time = current_time;

accumulator += frame_time;

while (accumulator >= dt_fixed) {
    physics_step(dt_fixed);
    ai_agent_reasoning_step(dt_fixed);
    accumulator -= dt_fixed;
}

double alpha = accumulator / dt_fixed;
render_interpolated(alpha);
```
Questo schema garantisce una simulazione **completamente deterministica e riproducibile**, fondamentale per la verifica formale del comportamento degli agenti intelligenti.

---

### Capitoli 15 e 16: Architettura a Componenti e Data Locality (ECS)

#### 1. Il Fallimento della Gerarchia ad Oggetti Classica
I primi motori di gioco modellavano i personaggi sfruttando l'ereditarietà profonda a oggetti (OOP):
$$\text{Object} \longrightarrow \text{Actor} \longrightarrow \text{Pawn} \longrightarrow \text{Character} \longrightarrow \text{NPCAgent}$$
Questo approccio conduceva a tre problemi insormontabili:
- **Rigidità Tassonomica:** Impossibile comporre comportamenti ortogonali senza incorrere nell'ereditarietà multipla a diamante;
- **Classi Monolitiche "Blob":** Le classi base accumulavano centinaia di campi dati e metodi virtuali irrilevanti per la maggioranza delle istanze;
- **Dispersione dei Dati:** Gli oggetti allocati sullo heap contenevano tabelle di funzioni virtuali (`vptr`) che impedivano l'inlining e polverizzavano le cache hardware.

#### 2. Il Paradigma Entity-Component-System (ECS)
I moderni motori adottano la scomposizione a componenti:
- **Entity:** Un semplice identificatore numerico intero a 32 o 64 bit (`EntityID`);
- **Component:** Una pura struttura dati POD (*Plain Old Data*) priva di metodi virtuali, memorizzata in array contigui paralleli;
- **System:** Una procedura puramente operativa che cicla linearmente sui vettori contigui di componenti omogenei.

Questa architettura massimizza la **località temporale e spaziale**, saturando le linee di cache della CPU e consentendo la parallelizzazione trasparente su architetture multi-core.

---

### Rilevanza Diretta per la Tesi e VESNAPRO C++
I principi ingegneristici di Jason Gregory giustificano le scelte architetturali di fondo del nostro progetto:
1. Il transpiler genera codice C++ nativo privo di garbage collector;
2. Gli agenti BDI non allocano memoria dinamica sul free-store durante il ciclo decisionale, operando su tabelle pre-allocate contigue;
3. L'integrazione con Godot Engine avviene mediante **GDExtension**, risiedendo nello stesso identico spazio di memoria del motore ed eseguendo il ciclo BDI sincronizzato con il fixed timestep a 60 Hz.
