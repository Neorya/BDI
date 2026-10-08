# Game Engine Architecture (Third Edition)

**Autore:** Jason Gregory (Lead Programmer presso Naughty Dog)  
**Anno:** 2019 (Terza Edizione)  
**Editore:** CRC Press (Taylor & Francis Group)  
**ISBN:** 978-1-138-03545-4  
**File Associato:** `Game_Engine_Architecture_Gregory.pdf`

---

## 1. Obiettivo e Tesi Principale
Scritto da uno dei più stimati programmatori lead dell'industria dei videogiochi (Naughty Dog, serie *Uncharted* e *The Last of Us*), questo monumentale trattato analizza l'architettura ingegneristica completa dei motori di gioco moderni. Il libro copre l'intera gerarchia di sistemi: dalla gestione della memoria e programmazione multi-core a basso livello, al rendering pipeline, alla simulazione fisica, fino all'integrazione del gameplay e dei sottosistemi di intelligenza artificiale.

---

## 2. Architettura e Concetti Chiave

### 2.1 Architettura a Livelli del Game Engine
Gregory organizza il motore in livelli rigorosamente stratificati:
1. **Target Hardware & Platform Abstraction:** Gestione dei thread, memoria virtuale, instruction sets SIMD.
2. **Core Systems:** Allocatori di memoria personalizzati (Stack allocators, Pool allocators, Arena allocators), matematica vettoriale, string hashing e assert system.
3. **Resource & Asset Management:** Caricamento asincrono, streaming e deserializzazione in-place.
4. **Rendering & Physics Engine:** Scena a grafi (Scene Graph), partizionamento spaziale (BVH, Octree), rilevamento delle collisioni.
5. **Gameplay Foundation & AI Subsystem:** Entity-Component-System (ECS), scripting environments, aggiornamenti a frequenza fissa (*Fixed Update Tick*).

### 2.2 Gestione della Memoria e Allocatori Personalizzati
- L'allocatore di sistema (`malloc` / `free` o `new` / `delete`) è categoricamente bandito dal render loop principale a causa della frammentazione dell'heap e dell'imprevedibilità temporale.
- Utilizzo obbligatorio di **Frame Allocator** (che azzerano il puntatore all'inizio di ogni frame) e **Pool Allocator** (per oggetti a dimensione costante con riuso immediato).

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Allineamento ai Pattern Industriali di Naughty Dog:** Le scelte ingegneristiche di *VESNAPRO C++* ricalcano direttamente i principi esposti da Gregory: eliminazione delle chiamate all'allocatore globale durante il tick, pre-allocazione dei buffer delle intenzioni e delle code di eventi.
2. **Integrazione con il Tick Loop di Godot 4:** L'integrazione dell'agente nel motore di gioco avviene agganciando il metodo `_physics_process(delta)` del nodo Godot, rispettando la suddivisione tra simulazione fisica e rendering descritta da Gregory.
