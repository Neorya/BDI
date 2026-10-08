# Data-Oriented Design e C++: Capire la Realtà dell'Hardware
## Traduzione Accademica Integrale del Celebre Keynote CppCon 2014 in Lingua Italiana

**Titolo Originale:** *Data-Oriented Design and C++*  
**Autore:** Mike Acton  
**Affiliazione:** Engine Director presso Insomniac Games (*Ratchet & Clank*, *Marvel's Spider-Man*)  
**Evento:** *CppCon 2014: The C++ Conference*, Aurora, Colorado, USA, Settembre 2014.  

---

### Abstract dell'Intervento
La stragrande maggioranza dei corsi di informatica e dei testi di ingegneria del software addestra i programmatori a pensare in termini di classi, gerarchie ad oggetti, incapsulamento, interfacce e pattern astratti (i design pattern della Gang of Four). Tuttavia, sull'hardware fisico non girano le astrazioni né i diagrammi UML: sui moderni microprocessori girano esclusivamente bit, cicli di clock, cache line da 64 byte, registri e bus di memoria DRAM. In questo keynote, Mike Acton presenta il manifesto operativo del **Data-Oriented Design (DOD)** per il C++ ad altissime prestazioni. Vengono smascherate le tre menzogne tradizionali del software engineering, spiegato perché la latenza della memoria domini ogni considerazione algoritmica e dimostrato attraverso esempi concreti di codice come la riorganizzazione dei dati (da AoS a SoA) e l'adozione della simpatia meccanica permettano accelerazioni prestazionali dell'ordine di $20\times - 50\times$.

---

### 1. I Tre Fatti Fondamentali del Software (The Three Facts)
Mike Acton esordisce fissando tre assiomi ineludibili della realtà computazionale:

1. **Il primo fatto:** Lo scopo esclusivo di **TUTTO** il software è trasformare i dati da una forma di partenza a un'altra forma di arrivo.
2. **Il secondo fatto:** Quando scrivi software, la tua prima priorità NON è la presunta eleganza estetica del codice sorgente, ma far funzionare l'hardware specifico su cui gira al massimo delle sue potenzialità fisiche.
3. **Il terzo fatto:** L'hardware reale NON conosce né modella le tue classi, le gerarchie a oggetti o l'incapsulamento; l'hardware modella bit, cicli di clock della CPU, linee di cache e bus di memoria.

Se un programmatore progetta il software ignorando questi tre fatti basilari, non sta facendo ingegneria: sta componendo astrazioni vuote destinate a scontrarsi rovinosamente contro i limiti del silicio.

---

### 2. Le Tre Grandi Menzogne dell'Ingegneria del Software (The Three Big Lies)

#### Menzogna 1: "Il software riguarda il codice."
- *La Realtà:* Il software riguarda i **dati**.
- Se un programmatore non comprende approfonditamente la dimensione in byte, la distribuzione probabilistica dei valori, la correlazione temporale e l'allineamento in memoria dei dati del proprio dominio applicativo, è impossibile che scriva codice efficiente o manutenibile. Scrivere algoritmi astratti su dati che non si conoscono è la prima causa del disastro prestazionale moderno.

#### Menzogna 2: "Il codice è più importante dei dati su cui opera."
- *La Realtà:* Il codice è transitorio e mutevole; i dati sono stabili e permanenti.
- Progettare interfacce generiche che nascondono i dati dietro metodi setter e getter finisce per degradare la struttura del problema, impedendo al compilatore di ottimizzare.

#### Menzogna 3: "Le astrazioni del linguaggio sono a costo zero (Zero-Cost Abstractions)."
- *La Realtà:* Nessuna astrazione è a costo zero.
- Chiamate polimorfiche a funzioni virtuali (`vptr`), puntatori opachi (`std::unique_ptr` sparsi), delegati `std::function` e dereferenziazioni multiple distruggono la predizione dei salti della CPU (*branch prediction*) e causano continui stalli della cache L1/L2.

---

### 3. La Simpatia Meccanica (Mechanical Sympathy)
Ispirandosi al pilota automobilistico Jackie Stewart — il quale insegnava che per essere un grande pilota non è necessario essere ingegneri meccanici, ma bisogna sviluppare **simpatia meccanica** per capire cosa prova il motore ed evitare di fonderlo — Acton invita i programmatori a sviluppare simpatia meccanica per la CPU:
- **La RAM è una lumaca:** Accedere alla memoria centrale DRAM richiede 200–300 cicli di clock (decine di nanosecondi); accedere ai registri o alla cache L1 richiede 1–4 cicli (~1 nanosecondo). La CPU passa il 95% del proprio tempo ferma ad attendere la memoria se il codice salta da un puntatore all'altro.
- **La CPU adora la linearità contigua:** Se la CPU accede ai dati in una sequenza lineare continua in memoria ($D[0], D[1], D[2], \dots$), il circuito di prefetching hardware riconosce il pattern e carica in anticipo le cache line future. Latenza percepita: virtualmente zero.
- **Eliminare il puntatore nascosto `this`:** In C++, ogni invocazione di metodo membro `agent->update()` passa implicitamente il puntatore `this`. Il compilatore non può vettorializzare il ciclo (SIMD) perché deve assumere conservativamente che i membri di `this` possano sovrapporsi ad altri puntatori (*pointer aliasing*).

---

### 4. Caso di Studio Pratico: Riorganizzare il Layout di Memoria (AoS vs. SoA)

#### 4.1 L'Approccio Orientato agli Oggetti Tradizionale (Array of Structures - AoS)
Si consideri una collezione di personaggi o agenti in una simulazione:
```cpp
class Agent {
public:
    virtual void updatePhysics();
    virtual bool isAlive() const;
private:
    Vector3 position;      // 12 bytes
    Vector3 velocity;      // 12 bytes
    float health;          // 4 bytes
    MentalState bdi_state; // 128 bytes
    char name[64];         // 64 bytes
    // Dimensione: oltre 220 bytes per istanza
};
std::vector<Agent*> agents;
```
Quando il motore esegue il loop di fisica e collisioni:
```cpp
for (auto* ag : agents) {
    if (ag->isAlive()) {
        ag->updatePhysics();
    }
}
```
**Cosa accade sull'hardware della CPU:**
1. L'array `agents` contiene puntatori sparsi; per ogni agente, la CPU deve compiere una dereferenziazione saltando a un indirizzo casuale della RAM (cache miss a freddo);
2. Per leggere la sola `velocity` e `position` (24 byte), la CPU è costretta a caricare in cache line l'intero oggetto (oltre 220 byte). Il restante 89% dei byte trasferiti (lo stato mentale BDI e la stringa del nome) non serve a nulla per la fisica e intasa la preziosa cache L1;
3. La chiamata a `updatePhysics()` è virtuale: la CPU consulta la vtable, svuota la pipeline di istruzioni e non può vettorializzare.

#### 4.2 L'Approccio Data-Oriented (Structure of Arrays - SoA)
Separiamo i dati in array paralleli contigui allocati sequenzialmente:
```cpp
struct PhysicsData {
    std::vector<Vector3> positions;   // 100% compresso e contiguo
    std::vector<Vector3> velocities;  // 100% compresso e contiguo
    std::vector<uint8_t> alive_flags; // maschera di bit compatta
};

struct AgentMentalData {
    std::vector<MentalState> bdi_states; // consultato solo dal loop logico
};
```
Nel loop di fisica:
```cpp
for (size_t i = 0; i < count; ++i) {
    if (physics.alive_flags[i]) {
        physics.positions[i] += physics.velocities[i] * dt;
    }
}
```
**Risultato sull'hardware:**
- Nessun puntatore;
- Densità di cache al **100%**: ogni singolo byte caricato nella cache line da 64 byte viene immediatamente utilizzato;
- Il compilatore riconosce il loop piatto ed emette istruzioni SIMD (AVX/SSE) che aggiornano 4 o 8 posizioni contemporaneamente in un solo ciclo;
- **Guadagno prestazionale:** Il codice gira **da 20 a 50 volte più veloce** rispetto all'omologo orientato agli oggetti sullo stesso processore.

---

### 5. Conclusioni
Il manifesto di Mike Acton ha imposto una trasformazione radicale nell'ingegneria del software ad alte prestazioni. Nel contesto della presente tesi di laurea, questo keynote fornisce la giustificazione metodologica diretta per cui il runtime C++ di **VESNAPRO** rigetti l'orientamento agli oggetti classico per credenze e piani, adottando un layout piatto e contiguo orientato ai dati che rispetta la simpatia meccanica della CPU.
