# Game Engine Architecture (Third Edition)

**Autore:** Jason Gregory (Lead Programmer presso Naughty Dog)  
**Anno:** 2019 (Terza Edizione)  
**Editore:** CRC Press (Taylor & Francis Group), Boca Raton, Florida  
**ISBN:** 978-1-138-03545-4  
**File Associato:** `Game_Engine_Architecture_Gregory.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Scritto da Jason Gregory, storico Lead Programmer di Naughty Dog (lo studio autore di capolavori tecnici assoluti come *Uncharted 1-4* e *The Last of Us*), questo monumentale trattato di oltre 1200 pagine è l'autorità mondiale indiscussa sull'architettura ingegneristica interna dei motori di gioco commerciali di livello AAA. Gregory espone i principi architetturali a basso e alto livello necessari per far coesistere rendering fotorealistico, simulazione fisica deterministica, animazioni complesse e intelligenza artificiale su hardware console e PC con vincoli ferrei di memoria e tempo reale.

---

## 2. Struttura e Analisi Dettagliata per Parti del Libro

### Part I: Foundations & Software Engineering for Games
- **La Realtà Hardware e la Memory Locality:** Come le architetture hardware multi-core moderne (CPU x86-64, GPU) puniscono la programmazione orientata agli oggetti classica priva di località spaziale.
- **Strumenti e Pipeline degli Asset:** Compilazione offline dei dati, formati binari ottimizzati per il caricamento diretto in memoria senza deserializzazione a runtime (*in-place loading*).

### Part II: Low-Level Engine Systems (Gestione della Memoria)
Uno dei capitoli più cruciali dell'intera opera:
- **Il Divieto di `malloc` e `new`:** Nei motori commerciali AAA, l'allocatore generale di memoria del sistema operativo (`malloc`/`free` in C o `new`/`delete` in C++) è **categoricamente vietato all'interno del game loop principale**:
  - Provoca frammentazione incontrollabile dell'heap a lungo termine;
  - Introduce latenze imprevedibili a causa del lock globale sui thread;
  - Distrugge la cache locality.
- **Custom Memory Allocators (Allocatori Personalizzati):**
  1. *Stack / Linear Allocators:* Allocazione sequenziale rapidissima con azzeramento atomico del puntatore;
  2. *Frame Allocators (Double-Buffered):* Memoria dedicata al frame corrente, azzerata automaticamente all'inizio del frame successivo;
  3. *Pool Allocators:* Gestione di blocchi di dimensione fissa con lista libera (*free list*) interna per allocazione e deallocazione in tempo strettamente $O(1)$ senza frammentazione.

### Part III: Graphics, Motion, and Physics Systems
- Architettura del Scene Graph, visibilità spaziale mediante gerarchie di volumi delimitatori (BVH, Octree, KD-Tree).
- Integrazione tra il motore fisico (Havok, PhysX) e il loop di aggiornamento a frequenza fissa (*Fixed Timestep Update*).

### Part IV: Gameplay & AI Architecture
- **Entity-Component-System (ECS):** La transizione dalle gerarchie di ereditarietà a componenti orientati ai dati.
- **Integrazione di Runtime e Scripting:** Come estendere il motore C++ con linguaggi di alto livello garantendo che i binding nativi (come le moderne GDExtension) non introducano colli di bottiglia o copie ridondanti di memoria.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **I Principi di Allocazione Memoria Adottati in VESNAPRO C++:**
   La gestione della memoria in *VESNAPRO C++* rispetta fedelmente i divieti e le best practice esposte da Gregory:
   - Zero chiamate a `malloc`/`new` durante il ciclo di deliberazione dell'agente a 60 FPS;
   - Pre-allocazione statica della coda degli eventi (`CircularBuffer`) e dell'insieme delle credenze, prevenendo la frammentazione dell'heap di Godot 4.
2. **Architettura dell'Integrazione GDExtension:**
   Il plugin C++ di *VESNAPRO* si integra in Godot 4 rispettando lo schema di estensione nativa a zero-overhead spiegato da Gregory: l'agente BDI eredita da `godot::Node` e si registra nel motore tramite `register_types.cpp`, sincronizzandosi direttamente con il callback `_physics_process(delta)`.
