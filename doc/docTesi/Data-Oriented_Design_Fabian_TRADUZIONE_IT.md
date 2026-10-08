# Data-Oriented Design
**Autore:** Richard Fabian  
**Anno:** 2018  
**Titolo Originale:** *Data-Oriented Design: Being a pragmatic guide to software design for games and other real-time systems*  
**Traduzione Integrale e Fedele dei Capitoli Cardine ad Uso Accademico**

---

## 1. Il Fallimento della Programmazione a Oggetti Classica (OOP)

La programmazione orientata agli oggetti convenzionale (OOP), fondata sull'incapsulamento rigido dei dati, sull'ereditarietà polimorfa e sull'astrazione ontologica del "mondo reale", è stata concepita in un'epoca in cui il tempo di accesso alla memoria era equiparabile alla velocità dell'unità di calcolo.

Sui moderni microprocessori, l'OOP classica produce codice sistematicamente inefficiente per quattro ragioni fondamentali:
1. **Pointer Chasing (Inseguimento dei Puntatori)**: Gli oggetti risiedono sparsi nella memoria dinamica (heap); ogni accesso a un membro comporta una dereferenziazione di puntatore, scatenando cache miss a catena.
2. **Polimorfismo Dinamico (Vtable Overhead)**: Le funzioni virtuali richiedono due accessi indiretti in memoria per risolvere la tabella dei metodi virtuali (vptr $\to$ vtable $\to$ codice), inibendo l'inlining del compilatore e mandando in stallo la predizione dei salti della CPU (*Branch Predictor*).
3. **Frammentazione della Memoria e Strutture Gonfie**: Gli oggetti combinano dati ad alta frequenza di accesso con campi raramente utilizzati. Quando la linea di cache da 64 byte viene caricata, il 90% dei byte trasferiti dal bus non viene utilizzato.
4. **Resistenza al Parallelismo Multi-Core**: Strutture monolitiche ad oggetti con stato mutabile incapsulato generano complessità insormontabili di sincronizzazione, lock contention e false sharing.

---

## 2. I Principi Fondamentali del Data-Oriented Design (DOD)

Il *Data-Oriented Design* ribalta la prospettiva architetturale:
> "Il software esiste per trasformare dati da un formato a un altro. Non esistono oggetti; esistono solo dati e trasformazioni di dati."

### 2.1 I Tre Assiomi del DOD
1. **I Dati non sono il Codice**: Separare nettamente la rappresentazione dei dati grezzi dalle funzioni pure che operano su di essi.
2. **Il Flusso di Trasformazione**: Modellare l'applicazione come una pipeline di elaborazione su insiemi omogenei (Stream Processing / Batching):
   $$\text{Dati Input } \xrightarrow{\text{Funzione Trasformatrice}} \text{ Dati Output}$$
3. **Conoscenza dell'Hardware (Mechanical Sympathy)**: Comprendere le caratteristiche fisiche della cache L1/L2, delle linee da 64 byte e dei registri SIMD, strutturando i dati affinché la macchina operi alla massima banda passante teorica.

---

## 3. Riorganizzazione della Memoria: Da AoS a SoA

### 3.1 Array of Structures (AoS) - Lo Standard OOP
In un'architettura classica ad oggetti, un array di $N$ agenti memorizza ciascun record completo in modo sequenziale:
```cpp
struct Agent_AoS {
    uint32_t id;          // 4 byte
    Vector3 position;     // 12 byte
    Vector3 velocity;     // 12 byte
    State current_state;  // 4 byte
    BeliefBase beliefs;   // 64 byte
    IntentionStack ints;  // 128 byte
}; // Totale: ~224 byte per agente
```
Se il motore deve aggiornare la posizione di tutti i 10.000 agenti in base alla velocità ($pos \mathrel{+}= vel \cdot dt$), carica 224 byte per ogni agente pur utilizzandone solo 24. Il bus di memoria viene saturato all'89% da dati inutilizzati!

### 3.2 Structure of Arrays (SoA) - Lo Standard DOD
Nel paradigma Data-Oriented, i dati vengono scomposti in vettori paralleli omogenei:
```cpp
struct Agent_SoA {
    std::vector<uint32_t> ids;
    std::vector<Vector3> positions;
    std::vector<Vector3> velocities;
    std::vector<State> current_states;
    // Componenti logiche pesanti allocate separatamente
    std::vector<BeliefBase> beliefs;
    std::vector<IntentionStack> intentions;
};
```
Nel ciclo di integrazione cinematica:
- Il loop itera contiguamente su `positions` e `velocities`.
- Ogni linea di cache da 64 byte contiene esattamente 5 vettori `Vector3` consecutivi, con **efficienza della banda pari al 100%**.
- Il compilatore vettorizza automaticamente le operazioni tramite istruzioni SIMD (AVX2/AVX-512).

---

## 4. Entity-Component-System (ECS) come Modello Relazionale

Fabian formalizza l'architettura ECS non come un pattern di design gerarchico, ma come una **base di dati relazionale in-memory normalizzata**:
- **Entity**: Un mero identificatore intero (`uint32_t id`). Non possiede dati né metodi.
- **Component**: Una struct C++ di soli dati puri (Plain Old Data - POD), corrispondente a una colonna di tabella relazionale.
- **System**: Una funzione iterativa priva di stato che opera su tutte le entità che possiedono una specifica tupla di componenti.

---

## 5. Rilevanza per l'Implementazione del Transpiler BDI C++
Nel nostro framework transpiler:
1. **Ciclo di Ragionamento a Flusso di Dati**: Gli agenti BDI transpilati non sono oggetti monolitici che bloccano l'esecuzione. L'esecuzione di 100 agenti non avviene chiamando 100 volte un metodo virtuale `agent.step()`, ma elaborando vettorialmente gli stadi del ciclo:
   - Aggiornamento della percezione in blocco;
   - Matching dei trigger in sequenza contigua di memoria;
   - Esecuzione delle azioni in un batch unificato.
2. **Struttura dei Piani Data-Oriented**: Le tabelle di piani precompilate risiedono in matrici contigue in sola lettura (ROM/Flash friendly), eliminando le allocazioni dinamiche a runtime durante la fase di matching.
