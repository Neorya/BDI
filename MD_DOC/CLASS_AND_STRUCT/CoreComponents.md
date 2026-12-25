# Componenti Core di `CPP_LIB` e Bridge Godot 4 (`VEsNA-ProC++`)

Guida sintetica di riferimento a tutte le strutture e classi principali della libreria C++17 **header-only** `TRANSPILER/CPP_LIB/` e del bridge **Godot 4 GDExtension** (`godot_bdi_plugin/`).

---

## 1. Layer Dati: `bdi::Term` e `bdi::Literal` (Data-Oriented, Zero-GC)
* **`bdi::Term` (`types/Term.hpp`):** usa `std::variant` per memorizzare **inline per valore** numeri (`double`), atomi/stringhe (con **Small String Optimization — SSO**) e variabili, eliminando puntatori virtuali (vtable) e allocazioni heap per i tipi primitivi.
* **`bdi::Literal` (`types/Literal.hpp`):** composto da `functor` (`std::string`), `arguments` (`std::vector<Term>`), `annotations` (`std::vector<Term>`, es. `[source(self)]`) e `is_negated` (`bool`). I letterali composti annidati usano `std::shared_ptr<const Literal>` immutabile con deallocazione deterministica via **RAII**.

---

## 2. Memoria Epistemica: `bdi::BeliefBase` (`agent/BeliefBase.hpp`)
* Memorizza i fatti in una `std::multimap<std::string, Literal>` indicizzata per nome del funtore.
* Riduce la ricerca dei candidati da scansione lineare $\mathcal{O}(B)$ a **$\mathcal{O}(\log K + M)$** ($B$ = belief totali, $K$ = predicati distinti, $M$ = candidati con quel funtore).
* Collegata a `bdi::ResolutionEngine` per valutare automaticamente anche regole di Horn e *Negation as Failure* (`not`).

---

## 3. Unificazione: `bdi::UnionFind` (`types/UnionFind.hpp`, `types/Unify.hpp`)
* Alias di `bdi::Substitution`.
* Memorizza le variabili in un `std::vector<Node>` contiguo da soli **24 byte** (entra interamente in una cache line L1 da 64 byte per piani tipici con 1–8 variabili), senza `std::unordered_map`.
* Implementa *two-pass iterative path compression* e *union-by-rank* in **$\mathcal{O}(n\alpha(n))$**.

---

## 4. Inferenza: `bdi::ResolutionEngine` (`resolution/Resolution.hpp`)
* Esegue risoluzione **SLD iterativa** tramite uno stack esplicito di `ChoicePoint` (`next_clause_idx`, `goals`, copia 24-byte di `UnionFind`), eliminando qualsiasi rischio di stack overflow C++ su regole ricorsive profonde.
* Supporta **Standardize Apart** e **NAF (`not`)** sotto Closed-World Assumption (CWA).

---

## 5. Esecuzione: `bdi::Plan` e `bdi::Intention` (`agent/Plan.hpp`, `agent/Intention.hpp`)
* **`bdi::Plan` (classe astratta + Prototype Pattern):** ogni piano `.asl` viene compilato dal transpiler in una sottoclasse C++17 con `match()`, `check_context()`, `execute_step()` (`switch(step)`) e `clone()`.
* **`bdi::Intention`:** incapsula un'istanza clonata di `Plan`, il suo `step` corrente, la sua `Substitution` (`UnionFind`) e i flag di sospensione (`action_started`, `action_completed`, `action_failed`).

---

## 6. Bridge Godot 4 (`godot_bdi_plugin/`) — Interfaccia Mind–Body

### Strutture Nativo C++ (`GDExtension`) e Wrapper Editor
* **`godot::BDIAgentNative`:** nodo C++17 esposto in Godot tramite GDExtension; esegue `bdi::Agent::reasoningCycle()` in modo sincrono dentro `_process(delta)` (zero IPC).
* **`godot::BDIActionHandle`:** oggetto `RefCounted` emesso insieme al segnale `environment_action(name, args, handle)` per sospendere e riprendere azioni fisiche multi-frame.
* **`BDIAgentNode` (`bdi_agent_node.gd`) & `bdi_plugin.gd`:** plugin editor *Zero-Terminal* che aggiunge il bottone **`Transpile ASL`** nella toolbar, registra il tipo custom `BDIAgentNode` in *Create New Node* ed espone nell'Inspector `agent_name`, `cycles_per_frame` e `active`.

### API GDScript che lo Sviluppatore Deve Usare
| Direzione | Metodo / Segnale | Scopo |
| :--- | :--- | :--- |
| **World $\to$ Brain** | `add_belief(functor, args)` | Inserisce percezioni sensoriali dinamiche nella `BeliefBase` |
| **World $\to$ Brain** | `remove_belief(functor, args)` | Rimuove fatti non più veri nel mondo di gioco |
| **World $\to$ Brain** | `check_belief(functor, args) -> bool` | Interroga lo stato epistemico dell'agente da GDScript |
| **World $\to$ Brain** | `post_event(trigger, functor, args)` | Invia eventi o goal esogeni alla coda dell'agente |
| **Brain $\to$ World** | Segnale `environment_action(name, args, handle)` | Notifica a GDScript che il cervello richiede un'azione fisica |
| **World $\to$ Brain** | `handle.call("complete")` / `handle.call("fail")` | Sblocca l'intenzione `SUSPENDED` al termine dell'azione fisica |
