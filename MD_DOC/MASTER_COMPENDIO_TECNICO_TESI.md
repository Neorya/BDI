# VESNAPRO C++: Master Compendio Tecnico della Tesi
## Guida Completa, Pratica e Concettuale a Tutti gli Algoritmi, Scelte Architetturali e Risultati

> **Scopo di questo documento:** Questo compendio è la tua "Bibbia tecnica" del lavoro di tesi. Raccoglie in modo chiaro, sequenziale e pratico tutti i concetti, i problemi affrontati, le soluzioni ingegneristiche ideate, gli algoritmi implementati e i numeri sperimentali ottenuti. È pensato per darti la totale padronanza mentale di ogni singolo aspetto del progetto, evitando la sensazione di "perdere concetti".

---

## Indice dei Contenuti
1. [La Visione d'Insieme (The Big Picture)](#1-la-visione-dinsieme-the-big-picture)
2. [Il Problema Scientifico: BDI vs Game Engines](#2-il-problema-scientifico-bdi-vs-game-engines)
3. [L'Evoluzione del Progetto: Il Prototipo SWI-Prolog e i 4 Colli di Bottiglia](#3-levoluzione-del-progetto-il-prototipo-swi-prolog-e-i-4-colli-di-bottiglia)
4. [La Svolta Ingegneristica: Il Transpiler AOT (Python & Jinja2)](#4-la-svolta-ingegneristica-il-transpiler-aot-python--jinja2)
5. [Algoritmo 1: Unificazione del Primo Ordine con Tarjan's Union-Find](#5-algoritmo-1-unificazione-del-primo-ordine-con-tarjans-union-find)
6. [Algoritmo 2: Risoluzione SLD Iterativa con ChoicePoint Stack e NAF](#6-algoritmo-2-risoluzione-sld-iterativa-con-choicepoint-stack-e-naf)
7. [Memoria e Prestazioni: Data-Oriented Design (DOD) in C++17](#7-memoria-e-prestazioni-data-oriented-design-dod-in-c17)
8. [Il Ciclo di Ragionamento Cooperativo (Game Loop Slicing)](#8-il-ciclo-di-ragionamento-cooperativo-game-loop-slicing)
9. [Integrazione nei Giochi: L'Action Handle Pattern per Azioni Durative](#9-integrazione-nei-giochi-laction-handle-pattern-per-azioni-durative)
10. [Guida Pratica: Comunicazione Godot <-> Plugin C++ (GDExtension, Segnali e Primitive)](#10-guida-pratica-comunicazione-godot---plugin-c-gdextension-segnali-e-primitive)
11. [Il Caso di Studio in Godot 4: Multi-Agent Cleaning Robots](#11-il-caso-di-studio-in-godot-4-multi-agent-cleaning-robots)
12. [I 4 Workbench di Benchmark e Confronto Diretto con Jason 3.3.0](#12-i-4-workbench-di-benchmark-e-confronto-diretto-con-jason-330)
13. [Risposte alle 3 Research Questions (Sintesi per l'Esame)](#13-risposte-alle-3-research-questions-sintesi-per-lesame)
14. [Limiti Attuali e Sviluppi Futuri](#14-limiti-attuali-e-sviluppi-futuri)
15. [Cheat Sheet delle Domande Trabocchetto della Commissione](#15-cheat-sheet-delle-domande-trabocchetto-della-commissione)

---

## 1. La Visione d'Insieme (The Big Picture)

### Cos'è VESNAPRO C++?
**VESNAPRO C++** è il primo framework al mondo che unisce due mondi storicamente incompatibili:
1. **L'espressività dichiarativa dei sistemi cognitivi BDI (Belief-Desire-Intention):** la possibilità di programmare Non-Player Characters (NPC) in linguaggio logico **AgentSpeak(L)** con credenze, annotazioni epistemiche (`[source(percept)]`), unificazione del primo ordine e piani reattivi/proattivi.
2. **Le prestazioni ultra-veloci e deterministiche dei motori di gioco moderni (Godot 4, C++17, 60/120 FPS):** garanzia di tempi di esecuzione in microsecondi ($\approx 1\,\mu\text{s}$), zero pause di Garbage Collection, impronta di memoria minima ($3.45\,\text{KB}$ per agente) e totale compatibilità con i budget di rendering real-time ($16.66\,\text{ms}$ a frame).

```
                      +----------------------------------+
                      |   Linguaggio Declarativo .asl    |
                      | (AgentSpeak con Regole ed Eventi)|
                      +----------------------------------+
                                       |
                                       v [COMPILAZIONE OFFLINE]
                      +----------------------------------+
                      |   AOT Transpiler (Python Lark)   |
                      |  Parser LALR(1) + Jinja2 Codegen |
                      +----------------------------------+
                                       |
                                       v [EMISSIONE CODICE C++17]
                      +----------------------------------+
                      | Classi C++ Plan Tipizzate (FSM)  |
                      |   bdi_core (Runtime Nativo C++)  |
                      +----------------------------------+
                                       |
                                       v [GDExtension ABI]
                      +----------------------------------+
                      |    Game Engine (Godot 4.x)       |
                      |  Loop a 60 FPS (Slicing 1.5 ms)  |
                      +----------------------------------+
```

---

## 2. Il Problema Scientifico: BDI vs Game Engines

### Perché l'industria dei videogiochi usa solo FSM e Behavior Trees?
Nei videogiochi commerciali (da *Halo* a *Unreal Tournament*, da *Assassin's Creed* a *Cyberpunk 2077*), i decisori per NPC sono quasi sempre:
* **Finite State Machines (FSM):** velocissime $\mathcal{O}(1)$, ma soffrono dell'esplosione combinatoria degli stati e non hanno memoria semantica.
* **Behavior Trees (BT):** modulari ed esecuzione $\mathcal{O}(\text{depth})$, ma manipolano solo chiavi booleane su una blackboard condivisa. Non fanno inferenza, non deducono conoscenza tramite regole e non sanno recuperare autonomamente dai fallimenti dei piani se non tramite backtracking rigido ad albero.
* **GOAP (Goal-Oriented Action Planning) / HTN:** usano pianificazione euristica $A^*$ o decomposizione di task, ma lavorano su stati proposizionali senza unificazione simbolica di variabili né ragionamento epistemico (chi ha detto cosa).

### Perché i sistemi BDI tradizionali (es. Jason) sono impraticabili nei giochi?
La piattaforma di riferimento accademica per AgentSpeak è **Jason** (sviluppata in Java). Portare Jason dentro un motore di gioco fallisce per tre motivi strutturali:

```
[ GIOCO (60 FPS: 16.6 ms per frame) ]
      |
      |--- Socket TCP / WebSocket / JNI Bridge (Marshaling stringhe: >5-10 ms!)
      v
[ JVM (Jason su Java) ]
      |--- Milioni di oggetti Term allocati sulla Heap (Cache Miss continui)
      |--- Stop-The-World Garbage Collector (Pause imprevedibili da 10 a 50 ms!)
      x---> Frame Drop inevitabile: il gioco stuttera e lagga visibilmente.
```

1. **Garbage Collection Jitter:** La JVM alloca ogni termine, predicato e sostituzione sulla heap. Il Garbage Collector esegue cicli "Stop-the-World" che bloccano l'esecuzione per decine di millisecondi. Se un frame deve completarsi in $16.66\,\text{ms}$, una pausa di $30\,\text{ms}$ provoca un calo vistoso di frame rate.
2. **Overhead di Marshaling e IPC:** Per comunicare con un motore C++ (Unreal o Godot), Jason usa bridge TCP o JNI, costringendo a serializzare fatti e credenze in stringhe di testo a ogni frame.
3. **Mancanza di Allineamento Hardware (Cache Thrashing):** I grafi di puntatori di Java distruggono la località spaziale dei dati, impedendo al processore di sfruttare la cache L1/L2.

---

## 3. L'Evoluzione del Progetto: Il Prototipo SWI-Prolog e i 4 Colli di Bottiglia

Prima di creare l'AOT Transpiler, è stato sviluppato e testato un **prototipo preliminare** con l'obiettivo di riutilizzare un interprete logico affermato: **SWI-Prolog** incapsulato via C++ (`SWI-cpp2`).

### Come funzionava il prototipo:
1. Si usava un parser ANTLR4 (`AslGrammar.g4`) per leggere il file `.asl`.
2. I fatti dell'agente venivano serializzati in clausole Prolog globali:
   $$\text{fact}(\text{Type}, \text{ID}, \text{AgentName}, \text{Functor}, \text{Args}, \text{Annots}, \text{Rules})$$
3. A runtime, le aggiunte o cancellazioni chiamavano `PlCall("assertz(...)")` o `PlCall("retract(...)")`.
4. Per verificare i piani applicabili, il C++ eseguiva query Prolog con `PlQuery("call", ...)` invocando predicati come `match_fact/7`.

### Perché è fallito? I 4 Colli di Bottiglia Sperimentali:
1. **Serializzazione Continua delle Stringhe:** Per passare parametri tra C++ e Prolog occorreva invocare `term_to_atom`, parsare la stringa, valutare la query e ri-convertire i risultati in vettori C++. Questo produceva picchi di latenza di **$5\text{--}10\,\text{ms}$ per singolo agente**.
2. **Lock Contention Multi-Agente:** SWI-Prolog ha un database di clausole condiviso a livello di processo. Modificare o interrogare predicati richiede lock interni. All'aumentare degli agenti concorrenti sui thread worker, il sistema si bloccava per contesa sui mutex interni del runtime Prolog.
3. **Complicazioni di Deployment (GDExtension):** Integrare le librerie dinamiche `libswipl.so` / `swipl.dll` dentro l'estensione di Godot introduceva conflitti di allocatori di memoria, signal handler e dipendenze esterne pesanti.
4. **Cache Thrashing della WAM:** La Warren Abstract Machine alloca stack locali e heap disgiunti che impediscono la memorizzazione contigua in memoria cache.

> **La Svolta Concettuale:** Questa bocciatura sperimentale ha dimostrato che **incorporare un interprete logico generico a runtime è concettualemente sbagliato per i videogiochi**. La soluzione vincente non è interpretare, ma **COMPILARE AOT (Ahead-Of-Time)**.

---

## 4. La Svolta Ingegneristica: Il Transpiler AOT (Python & Jinja2)

La soluzione adottata in VESNAPRO C++ è un **compilatore sorgente-a-sorgente** (Transpiler) scritto in Python che opera offline durante la fase di build degli asset di gioco.

```
+------------------+      +-------------------+      +--------------------+      +--------------------+
| File .asl        | ---> | Parser LALR(1)    | ---> | Normalizzazione    | ---> | Jinja2 Templates   | ---> Classi C++17
| (Piani, Regole,  |      | Grammatica EBNF   |      | AST & Horn Linear. |      | Plan_template.j2   |      (FSM Switch)
| Credenze iniz.)  |      | (Lark, O(n) tempo)|      | (ensure_source)    |      | Cpp_template.py    |
+------------------+      +-------------------+      +--------------------+      +--------------------+
```

### Le Fasi del Compilatore:
1. **Grammatica EBNF e Parsing LALR(1) (`Grammar.lark`):**
   * Usa la libreria Python **Lark** configurata in modalità `LALR(1)`.
   * **Perché LALR(1)?** Perché garantisce tempo di analisi rigorosamente **lineare $\mathcal{O}(n)$** rispetto al numero di token, evitando il rischio di degradazione cubica $\mathcal{O}(n^3)$ dei parser Earley o GLR in caso di ambiguità sintattiche.
   * Riconosce annotazioni epistemiche (`+belief[source(percept)]`), trigger dinamici (`+!goal`, `-!goal`, `+belief`, `-belief`), operatori logici (`&`, `|`, `not`) e operazioni aritmetiche inline.
2. **Normalizzazione dell'AST (`AgentSpeakToData.py` e `Transpiler.py`):**
   * *Disgiunzioni (OR):* La funzione `normalize_logic_expr` scompone le formule in Forma Normale Disgiuntiva (DNF). Se un contesto ha $A \lor B$, crea due percorsi di backtracking con sostituzione di baseline isolata.
   * *Iniezione delle Annotazioni:* Se una credenza non specifica la fonte, `ensure_source_annotation` inietta automaticamente `[source(self)]`.
   * *Linearizzazione delle Regole di Horn:* `flatten_rule_body` trasforma i corpi delle regole in sequenze lineari compatibili con l'engine di risoluzione iterativo.
3. **Sintesi C++ Template-Driven (`Plan_template.j2`):**
   * Il template Jinja2 sintetizza per ogni piano una classe derivata da `bdi::Plan`.
   * I passi operativi del corpo del piano vengono trasformati in un'**automa a stati finiti (FSM)** basato su uno `switch(step_index)` in C++17.

### Esempio Pratico: Da Declarativo a FSM Compilata

**Sorgente AgentSpeak (.asl):**
```prolog
+!clean_room(R) : battery(B) & B > 20 & dirty(R) <-
    move_to(R);
    clean_surface;
    -dirty(R);
    !inspect_next.
```

**Codice C++17 generato automaticamente:**
```cpp
class Plan_clean_room : public bdi::Plan {
public:
    int step_index = 0;

    bool match(const bdi::Event& ev, bdi::AgentContext& ctx) override {
        // Trigger matching: evento = +!clean_room(R)
        return ev.trigger_type == "+!" && ev.literal.functor == "clean_room" &&
               ctx.unify_arg(0, ev.literal.args[0]);
    }

    bool check_context(bdi::AgentContext& ctx) override {
        // Valutazione della guardia logica con operatore > e credenza dirty(R)
        return ctx.eval_greater("battery", 20) && ctx.belief_exists("dirty", { ctx.get_var("R") });
    }

    bdi::ExecutionStatus execute_step(bdi::AgentContext& ctx) override {
        switch (step_index) {
            case 0: // Azione durativa asincrona
                ctx.execute_action("move_to", { ctx.get_var("R") });
                step_index = 1;
                return bdi::ExecutionStatus::SUSPENDED; // Cede il controllo alla grafica!

            case 1:
                ctx.execute_action("clean_surface", {});
                step_index = 2;
                return bdi::ExecutionStatus::RUNNING;

            case 2: // Rimozione credenza atomica
                ctx.belief_base().del_belief(bdi::Literal("dirty", { ctx.get_var("R") }));
                step_index = 3;
                return bdi::ExecutionStatus::RUNNING;

            case 3: // Adozione di un sotto-obiettivo ricorsivo
                ctx.agent().add_subgoal("inspect_next", {});
                return bdi::ExecutionStatus::SUCCESS; // Piano terminato!
        }
        return bdi::ExecutionStatus::FAILED;
    }
};
```

---

## 5. Algoritmo 1: Unificazione del Primo Ordine con Tarjan's Union-Find

L'unificazione è l'operazione che trova una sostituzione di variabili $\theta$ tale che due espressioni diventino identiche ($t_1\theta = t_2\theta$).

### Perché gli algoritmi classici falliscono nei giochi?
* **Algoritmo di Robinson (1965):** Esplora i termini ricorsivamente. Nel caso peggiore, a causa della duplicazione delle sotto-espressioni durante l'Occur Check, ha complessità **esponenziale $\mathcal{O}(2^n)$**.
* **Algoritmo di Martelli-Montanari (1982):** Riduce il problema a sistemi di equazioni con 4 regole (*Delete, Decompose, Swap, Eliminate*). È polinomiale $\mathcal{O}(n^2)$, ma richiede la manipolazione continua di grafi di equazioni su heap.
* **Jason in Java:** Istanzia centinaia di oggetti `Map<VarTerm, Term>` temporanei ad ogni tick. In un gioco a 60 FPS, questo massacra la memoria con frammentazione continua.

### La Soluzione VESNAPRO: Disjoint-Set Union-Find (Tarjan 1975)
In `bdi::UnionFind`, le variabili logiche non sono oggetti su heap, ma **indici interi in un vettore contiguo** `std::vector<Node>`.

```
Nodo Variabile:
+------------------------------------------+
| parent_index : int                       |
| bound_value  : std::optional<bdi::Term>  |
+------------------------------------------+
```

### Le 3 Operazioni Fondamentali:
1. `unite(i, j)`: Unisce le classi di equivalenza delle variabili $i$ e $j$. Se uno dei due insiemi ha già un valore concreto associato (es. `"chargestation"`), la radice con il valore concreto diventa il genitore canonico dell'altro.
2. `bind(root, term)`: Assegna un valore concreto direttamente alla radice del set.
3. `find_set(i)` con **Two-Pass Path Compression**:

```
PRIMA della Path Compression:              DOPO find_set(X) (Compressione a 2 passate):
       (Z = "dock")                                    (Z = "dock")
          ^                                           ^     ^     ^
          |                                          /      |      \
         (Y)                                       (X)     (Y)     (W)
          ^                                          [Tutti puntano alla radice!]
          |                                          [Altezza albero = 1]
         (X)
```

Durante la risalita dal nodo $X$ alla radice $Z$, tutti i puntatori dei nodi attraversati vengono aggiornati per puntare **direttamente alla radice $Z$**. 
* **Complessità Asintotica:** Grazie alla path compression combinata con l'unione controllata, il costo ammortizzato per operazione è:
  $$\mathcal{O}(\alpha(n)) \approx \mathcal{O}(1)$$
  dove $\alpha$ è l'inversa della funzione di Ackermann (per qualsiasi $n \le 10^{80}$, $\alpha(n) \le 4$, quindi tempo costante pratico!).
* **Zero Allocazioni Heap:** Il vettore dei nodi viene riutilizzato e pulito con `clear()` senza richiamare `malloc` o `new`.

---

## 6. Algoritmo 2: Risoluzione SLD Iterativa con ChoicePoint Stack e NAF

La risoluzione **SLD** (*Selective Linear Definite clause resolution*) è il motore inferenziale che valuta le regole di Horn per rispondere ai goal logici (es. `?can_patrol(X)`).

### Perché la ricorsione normale è fatale in un Game Engine?
Un interprete Prolog standard esegue la risoluzione SLD tramite chiamate di funzione ricorsive nel linguaggio ospite:
$$\text{solve}(G) \longrightarrow \text{solve}(B_1) \longrightarrow \text{solve}(B_2) \dots$$
Nei motori di gioco grafici, il thread principale possiede uno stack di sistema operativo limitato (spesso 1–2 MB). Se un agente valuta regole transitive ricorsive (es. grafi di raggiungibilità o pathfinding logico su 50 nodi), la ricorsione C++ satura lo stack, generando un **Segmentation Fault non recuperabile che chiude l'intero videogioco**.

### La Soluzione VESNAPRO: Iterative Resolution Engine
In `bdi::ResolutionEngine`, la ricorsione viene completamente eliminata e sostituita da una macchina a stati esplicita gestita su un vettore contiguo di record:
```cpp
struct ChoicePoint {
    std::vector<bdi::Literal> remaining_goals; // Goal ancora da dimostrare
    size_t clause_index;                       // Prossima regola di Horn da testare
    size_t unif_checkpoint;                    // Snapshot dello stato Union-Find
};
```

```
+--------------------------------------------------------------------------+
|                        SLD RESOLUTION STATE MACHINE                      |
+--------------------------------------------------------------------------+
|                                                                          |
|  [Goal Queue]                                                            |
|  +-------------------------------+                                       |
|  | ?danger(Z)                    |                                       |
|  +-------------------------------+                                       |
|                  |                                                       |
|                  v                                                       |
|  [Test Regola 1: danger(X) :- enemy(X), close(X)]                       |
|                  |                                                       |
|                  +---> PUSH ChoicePoint su stack contiguo                |
|                  |     (Salva: remaining=[close(Z)], clause_idx=0)       |
|                  |                                                       |
|                  v                                                       |
|  [Sottogoal 'enemy(Z)': Trovato 'enemy(goblin_1)', Z = goblin_1]        |
|                  |                                                       |
|                  v                                                       |
|  [Sottogoal 'close(goblin_1)': NON presente nella BeliefBase!]           |
|                  |                                                       |
|                  v [FALLIMENTO RAMO LOGICO]                              |
|  [BACKTRACK ITERATIVO]:                                                  |
|  Esegue stack.pop_back(), ripristina Union-Find checkpoint,              |
|  e passa alla regola successiva clause_index + 1.                        |
|  ZERO chiamate ricorsive C++, ZERO rischi di stack overflow!             |
+--------------------------------------------------------------------------+
```

### Negation as Failure (NAF):
AgentSpeak fa largo uso della negazione forte per fallimento (es. `not danger(Z)`).
L'algoritmo implementa la NAF formale:
1. Viene invocato l'engine di risoluzione sul predicato positivo `danger(Z)`.
2. Se la risoluzione dimostra la verità di `danger(Z)`, allora `not danger(Z)` **FALLISCE**.
3. Se l'albero di ricerca esaustivo fallisce e lo stack dei ChoicePoint si svuota senza soluzioni, allora per l'Ipotesi del Mondo Chiuso (CWA) `not danger(Z)` ha **SUCCESSO**.

---

## 7. Memoria e Prestazioni: Data-Oriented Design (DOD) in C++17

La differenza più profonda tra VESNAPRO C++ e piattaforme come Jason risiede nella disposizione fisica dei dati nella memoria RAM.

```
MODELLO OOP TRADIZIONALE (Jason / JVM)        MODELLO DATA-ORIENTED (VESNAPRO C++)
[Heap Frammentata - Pointer Chasing]          [Buffer Contiguo in Cache L1/L2]
     0x104A: [Term "battery"]                       0x1000: [Term "battery" (100)]
        |                                           0x1020: [Term "dirty" ("kitchen")]
        v (Cache Miss!)                             0x1040: [Term "position" ("dock")]
     0x89BC: [Integer 100]                          0x1060: [Term "robot" (id_1)]
        |                                           
        v (Cache Miss!)                             --> L1 Hardware Prefetching:
     0x33A0: [Annot "source"]                           La CPU carica 64 byte alla volta!
                                                        Hit Rate Cache L1 > 98%!
```

### I 4 Pilastri Data-Oriented del Runtime C++:
1. **Linearizzazione su Vettori Contigui:** Fatti (`bdi::BeliefBase`), variabili logiche (`bdi::UnionFind`) e piani attivi (`intentions`) sono conservati in sequenze contigue di memoria (`std::vector`). La CPU prevede l'accesso sequenziale e pre-carica i dati nelle linee di cache L1 prima ancora che l'algoritmo li richieda.
2. **In-Place Tagged Unions (`std::variant`):**
   Invece di avere una gerarchia di puntatori polimorfici virtuali (`Term* -> IntegerTerm`, `StringTerm`, `CompoundTerm`) che costringono a chiamate indirette via *vtable*, `bdi::Term` è un'unione etichettata `std::variant<int64_t, double, bool, std::string, std::vector<Term>>`. I dati primitivi risiedono direttamente in-place senza toccare la heap.
3. **Small String Optimization (SSO):**
   Le implementazioni moderne di `std::string` riservano un buffer inline di 15-22 byte direttamente nella struttura dell'oggetto. Poiché i funtori e gli atomi di AgentSpeak sono stringhe corte (`"patrol"`, `"dirty"`, `"dock"`, `"battery"`), **non viene effettuata alcuna allocazione dinamica sulla heap durante la manipolazione dei termini**.
4. **Deallocazione Deterministica RAII (Zero Garbage Collection):**
   I piani e le intenzioni sono gestiti tramite puntatori a possesso esclusivo `std::unique_ptr`. Nel momento esatto in cui un'intenzione completa il suo ultimo passo (stato `SUCCESS` o `FAILED`), essa viene rimossa dal vettore delle intenzioni: il distruttore C++ viene invocato **in modo sincrono nello stesso frame**, liberando immediatamente la memoria e azzerando le pause di Garbage Collection.

---

## 8. Il Ciclo di Ragionamento Cooperativo (Game Loop Slicing)

Un agente cognitivo dentro un gioco non può girare in un loop infinito `while(true)` autonomo, altrimenti monopolizzerebbe la CPU impedendo al gioco di renderizzare il frame.

### Come si aggancia VESNAPRO al Game Loop di Godot:
Il nodo nativo C++ `BDIAgentNative` registra il metodo `_process(double delta)` all'interno del loop principale dell'engine. Ad ogni frame di gioco (ogni $16.66\,\text{ms}$ a 60 FPS):

```
INIZIO FRAME TICK (Godot Engine)
       |
       v
[ 1. Percezione Push ]  ---> Svuota la coda thread-safe degli eventi inviati dai sensori fisici.
       |
       v
[ 2. Trigger Match ]    ---> Confronta gli eventi con i trigger dei piani compilati (+!, -!, +b).
       |
       v
[ 3. Context Check ]    ---> Valuta le guardie logiche tramite Union-Find e Risoluzione SLD.
       |
       v
[ 4. Intention Step ]   ---> Scheduling Round-Robin cooperativo:
                             Prende le intenzioni attive e fa avanzare CIASCUNA intenzione
                             di ESATTAMENTE 1 PASSO ATOMICO (richiede solo nanosecondi!).
       |
       v
[ 5. Action Dispatch ]  ---> Se il passo è un'azione durativa, emette segnale e SOSPENDE l'intenzione.
       |
       v
FINE TICK AI (Tempo totale impiegato: ~0.35 ms per 1.000 agenti!)
       |
       v
[ Continua il Game Engine: Fisica, Animazioni 3D, Rendering Grafico ]
```

---

## 9. Integrazione nei Giochi: L'Action Handle Pattern per Azioni Durative

Questo pattern è una delle innovazioni più importanti della tesi per risolvere la differenza di scala temporale tra logica simbolica e simulazione fisica.

### La Sfida:
* **Logica BDI:** L'agente decide istantaneamente: *"Vado alla stazione di ricarica"*.
* **Mondo di Gioco:** Il robot deve camminare fisicamente attraverso la mappa 3D, girare l'angolo, evitare ostacoli, con un'animazione che dura ad esempio **3 secondi (180 frame)**.

### La Soluzione: BDIActionHandle

```
FRAME 1 (Avvio Azione):
Intenzione esegue: move_to(dock)
  |
  +---> Crea istanza 'BDIActionHandle' (stato: PENDING)
  +---> Stato intenzione = SUSPENDED
  +---> Emette segnale Godot: action_requested("move_to", ["dock"], handle)
  +---> Restituisce SUBITO il controllo al motore! Nessun freeze grafico!

FRAME 2 .. FRAME 179 (Azione in Corso):
Il motore di gioco muove il robot tramite fisica / NavMesh.
Nel frattempo, ad ogni frame tick:
  |
  +---> L'intenzione SUSPENDED viene saltata in nanosecondi dallo scheduler.
  +---> Gli ALTRI piani e le percezioni reattive (es. allarmi nemici) continuano a girare!

FRAME 180 (Completamento Azione):
Il robot tocca fisicamente il dock.
GDScript invoca: handle.call("complete")
  |
  +---> Stato intenzione torna automaticamente RUNNING!
  +---> Al frame successivo (FRAME 181), il piano riprende dal passo successivo (step 1)!
```

---

## 10. Guida Pratica: Comunicazione Godot <-> Plugin C++ (GDExtension, Segnali e Primitive)

Questa sezione descrive nel dettaglio tecnico, architetturale e operativo **come comunicare bidirezionalmente tra l'engine Godot 4 (GDScript / SceneTree / Fisica) e il plugin nativo C++ (`BDIAgentNative`)**.

---

### 10.1 Architettura GDExtension e Configurazione del Plugin

Il framework è integrato in Godot 4 sfruttando le nuove API **GDExtension** (che rimpiazzano il vecchio GDNative di Godot 3). GDExtension offre accesso diretto all'ABI C++ di Godot senza overhead di marshaling IPC, senza JVM intermedie e consentendo al codice C++ di ereditare direttamente dalle classi core del motore (`godot::Node` e `godot::RefCounted`).

#### Il File di Configurazione (`bdi_agent.gdextension`)
All'interno del progetto Godot (tipicamente in `res://addons/bdi_agent/`), il file manifest indica all'engine dove trovare le librerie condivise compilate:

```ini
[configuration]
entry_symbol = "bdi_library_init"
compatibility_minimum = "4.1"

[libraries]
linux.x86_64 = "res://addons/bdi_agent/bin/libbdi_agent.linux.x86_64.so"
windows.x86_64 = "res://addons/bdi_agent/bin/libbdi_agent.windows.x86_64.dll"
macos.x86_64 = "res://addons/bdi_agent/bin/libbdi_agent.macos.x86_64.dylib"
macos.arm64 = "res://addons/bdi_agent/bin/libbdi_agent.macos.arm64.dylib"
```

All'avvio, l'editor o l'eseguibile di Godot carica la libreria ed esegue la funzione di bootstrap `bdi_library_init`, registrando in `ClassDB` le due classi principali del plugin:
1. **`BDIAgentNative`** (eredita da `godot::Node`): il componente cognitivo integrabile nel grafo di scena.
2. **`BDIActionHandle`** (eredita da `godot::RefCounted`): l'oggetto maniglia per la sincronizzazione asincrona.

---

### 10.2 Il Nodo `BDIAgentNative` e l'Inspector di Godot

Nel SceneTree di Godot, puoi aggiungere un nodo `BDIAgentNative` come figlio di qualsiasi entità di gioco (un `CharacterBody2D`, un `RigidBody3D` o un controller generico), oppure istanziarlo dinamicamente a runtime via GDScript (`var agent = BDIAgentNative.new()`).

#### Proprietà esportate nell'Inspector:
* **`agent_name` (`String`):** l'identificativo testuale dell'agente (es. `"cleaner_robot"`, `"smart_robot"`). Determina quale routine C++ generata dal traspilatore (`setup_agent_by_name`) verrà invocata per popolare il BeliefBase iniziale, le Horn Rules e i Piani compilati.
* **`cycles_per_frame` (`int`, default: `1`):** quanti cicli di deliberazione BDI atomici eseguire a ogni chiamata del metodo nativo `_process(delta)`. Impostato a `1`, garantisce che l'agente non sottragga mai più di pochi microsecondi al budget del frame ($16.6\,\text{ms}$ a 60 FPS).
* **`active` (`bool`, default: `true`):** flag booleano per abilitare o congelare l'agente a runtime (utile per test, pause di gioco o cutscene).

---

### 10.3 Flusso Bidirezionale di Comunicazione (Handshake Asincrono)

La comunicazione tra il motore cognitivo e Godot si basa su una chiara separazione dei compiti:
* **C++ $\to$ Godot:** Il C++ decide *cosa* fare e quando farlo; quando un piano richiede un'azione fisica, emette il segnale `environment_action` passando un `BDIActionHandle` e **sospende** l'intenzione.
* **Godot $\to$ C++:** GDScript riceve il segnale, esegue l'azione nel mondo virtuale (movimento con `Tween`, animazione, pathfinding con `NavigationAgent2D`), e al termine richiama `action_handle.complete()` o `action_handle.fail()`. Inoltre, i sensori Godot (es. `Area2D`) iniettano percezioni nel C++ usando `add_belief()`, `remove_belief()` o `post_event()`.

```mermaid
sequenceDiagram
    autonumber
    participant GD as GDScript (SceneTree / Fisica)
    participant BDI as BDIAgentNative (C++ GDExtension)
    participant CORE as bdi::Agent (Deliberative Cycle)

    Note over GD,CORE: Tick del Frame (Godot _process)
    GD->>BDI: _process(delta)
    BDI->>CORE: reasoningCycle()
    Note over CORE: Esegue piano ASL: move_to(kitchen)
    CORE->>BDI: handle_env_action("move_to", ["kitchen"], intention)
    Note over CORE: Intenzione marcata SUSPENDED
    BDI-->>GD: emit_signal("environment_action", "move_to", ["kitchen"], handle)

    Note over GD: Esecuzione Fisica / Tween / NavMesh (es. 1.5 secondi)
    GD->>GD: tween_property(robot, "position", pos, 1.5)
    
    Note over GD,CORE: Nei frame intermedi l'agente continua a deliberare<br/>su altre intenzioni, quella corrente è in pausa

    GD->>BDI: handle.call("complete")
    Note over BDI: intention->set_action_completed(true)
    
    Note over GD,CORE: Frame successivo
    GD->>BDI: _process(delta)
    BDI->>CORE: reasoningCycle()
    Note over CORE: Intenzione torna RUNNING e avanza al passo successivo!
```

---

### 10.4 Direzione C++ -> Godot: Il Segnale `environment_action`

Quando l'interprete C++ incontra un'azione esterna all'interno del corpo di un piano attivo (ad esempio `#move_to(kitchen)` o `clean_room(living_room)`), la funzione interna `handle_env_action` confeziona gli argomenti ed emette il segnale registrato in `ClassDB`:

#### Firma del Segnale:
```gdscript
signal environment_action(action_name: String, args: Array, action_handle: RefCounted)
```

* **`action_name` (`String`):** il nome del funtore dell'azione richiesta (es. `"move_to"`, `"clean"`, `"play_sound"`).
* **`args` (`Array`):** array di argomenti passati dall'azione (es. `["kitchen"]`, `["living_room", 100]`).
* **`action_handle` (`RefCounted` / `BDIActionHandle`):** l'istanza C++ che mantiene il riferimento all'intenzione sospesa.

#### Collegamento del Segnale in GDScript:
È possibile collegare il segnale sia tramite l'editor visivo di Godot (pannello *Node -> Signals*), sia direttamente da codice nel metodo `_ready()`:

```gdscript
func _ready():
    # Connessione sicura via codice
    $BDIAgentNative.environment_action.connect(_on_agent_action)
```

---

### 10.5 Le Primitive dell'Oggetto `BDIActionHandle`

L'oggetto `action_handle` passato nel segnale espone tre metodi registrati in `ClassDB`:

1. **`action_handle.call("complete")`** (o direttamente `action_handle.complete()`):
   * Notifica al C++ che l'azione fisica è terminata con successo.
   * L'intenzione associata passa da `ExecutionStatus::SUSPENDED` a `ExecutionStatus::RUNNING`.
   * Al frame tick successivo, l'agente prosegue con il passo seguente del piano.
2. **`action_handle.call("fail")`** (o `action_handle.fail()`):
   * Segnala che l'azione fisica non è andata a buon fine (es. percorso bloccato da un ostacolo imprevisto, bersaglio distrutto, collisione).
   * L'intenzione passa allo stato `ExecutionStatus::FAILED`.
   * Questo innesca automaticamente il meccanismo di **ripianificazione dichiarativa** in AgentSpeak: il motore cerca un piano di recupero del tipo `-!goal(Args)` per gestire il fallimento in modo pulito!
3. **`action_handle.is_resolved()` (`bool`):**
   * Ritorna `true` se l'handle è già stato completato o fallito, evitando doppie invocazioni accidentali.

---

### 10.6 Direzione Godot -> C++: Le 4 Primitive GDScript Fondamentali

Dal codice GDScript di qualsiasi componente (un controller, un sensore, la UI o la fisica), è possibile interagire direttamente con la memoria dell'agente invocando le 4 primitive native esposte da `BDIAgentNative`:

#### 1. Aggiungere una Credenza (Percezione Sensoriale Positiva)
```gdscript
agent_node.add_belief(functor: String, args: Array)
```
* **Funzionamento:** Inserisce il predicato direttamente nella `bdi::BeliefBase` indicizzata in memoria contigua ed emette l'evento interno di aggiornamento percettivo `+functor(args)[source(percept)]`.
* **Esempi pratici:**
  ```gdscript
  # Fatto atomico senza argomenti: dock_available.
  agent_node.add_belief("dock_available", [])

  # Fatto con costante: dirty(kitchen).
  agent_node.add_belief("dirty", ["kitchen"])

  # Fatto numerico: battery(85.5).
  agent_node.add_belief("battery", [85.5])
  ```

#### 2. Rimuovere una Credenza (Percezione Sensoriale Negativa)
```gdscript
agent_node.remove_belief(functor: String, args: Array)
```
* **Funzionamento:** Rimuove il fatto corrispondente dalla `BeliefBase` ed emette l'evento interno di rimozione `-functor(args)[source(percept)]`.
* **Esempi pratici:**
  ```gdscript
  # Rimuove il fatto quando la stanza è pulita
  agent_node.remove_belief("dirty", ["kitchen"])

  # Rimuove la vecchia posizione prima di asserire la nuova
  agent_node.remove_belief("position", ["kitchen"])
  ```

#### 3. Verificare una Credenza (Query Sincrona a Bassissima Latenza)
```gdscript
agent_node.check_belief(functor: String, args: Array) -> bool
```
* **Funzionamento:** Esegue una ricerca immediata nella tabella hash / multimap del C++ ($\approx 0.1\,\mu\text{s}$). Non alloca memoria ed è ideale per essere usata nei controlli condizionali di GDScript.
* **Esempio pratico:**
  ```gdscript
  if agent_node.check_belief("dirty", ["kitchen"]):
      print("La cucina risulta ancora sporca nella memoria dell'agente!")
  ```

#### 4. Inviare Eventi e Goal Esterni (Dynamic Trigger Injection)
```gdscript
agent_node.post_event(trigger_type: String, functor: String, args: Array)
```
* **Funzionamento:** Inserisce un evento nella coda thread-safe `Event Queue` dell'agente, che verrà processato nel ciclo di deliberazione al frame successivo.
* **Valori ammessi per `trigger_type`:**
  * `"+!"`: **Adozione di un nuovo Achievement Goal** (es. ordine del giocatore o evento di missione).
  * `"-!"`: **Segnalazione di fallimento esplicito di un goal**.
  * `"+"`: **Evento reattivo di credenza** (attiva piani con trigger `+evento(...)`).
  * `"-"`: **Evento di rimozione credenza**.
* **Esempi pratici:**
  ```gdscript
  # Il giocatore clicca sulla mappa: ordina l'obiettivo !clean_room("living_room")
  agent_node.post_event("+!", "clean_room", ["living_room"])

  # Un allarme di prossimità invia un evento reattivo: +intruder_alert("zone_b")
  agent_node.post_event("+", "intruder_alert", ["zone_b"])
  ```

---

### 10.7 Regole di Conversione dei Tipi (Type Marshalling: Variant <-> bdi::Term)

La funzione `variant_to_bdi_term` converte trasparentemente i tipi dinamici di Godot (`Variant`) nelle strutture contigue C++ (`bdi::Term` con `std::variant`). 

> [!WARNING]
> **Convenzione Fondamentale sulle Stringhe:** In AgentSpeak, le parole che iniziano con una **lettera MAIUSCOLA** sono considerate **variabili logiche libere (unbound variables)**, mentre quelle con la **lettera minuscola** sono considerate **costanti atomiche (atomi)**.  
> Se passi `["Kitchen"]` con la K maiuscola, il C++ cercherà di unificare una variabile libera `Kitchen` anziché la stringa costante `"kitchen"`!

| Tipo Godot (`Variant`) | Esempio GDScript | Tipo C++ (`bdi::Term`) | Comportamento Semantico |
| :--- | :--- | :--- | :--- |
| **`String` (iniziale minuscola)** | `"kitchen"`, `"idle"` | `bdi::Type::STRING` | Atomo / Costante testuale |
| **`String` (iniziale MAIUSCOLA)** | `"Target"`, `"X"`, `"Room"` | `bdi::Type::VARIABLE` | **Variabile logica unbound** |
| **`int` / `float`** | `42`, `100.0`, `0.5` | `bdi::Type::NUMBER` | Mappato su `double` C++ IEEE 754 |
| **`Array`** | `["kitchen", 42]` | `bdi::Type::LIST` | Vettore contiguo `std::vector<bdi::Term>` |
| **`Dictionary`** | `{"functor": "pos", "args": [10, 20]}` | `bdi::Type::COMPOUND` | Predicato composto / Letterale |

---

### 10.8 I 3 Pattern Canonici di Gestione dell'Azione in GDScript

#### Pattern 1: Azione Durativa Asincrona con Tween (Movimento Fluido)
```gdscript
func _execute_move(destination: String, handle: RefCounted):
    var target_pos = room_coordinates.get(destination, Vector2.ZERO)
    var tween = create_tween().set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_IN_OUT)
    
    # Anima la posizione del robot per 1.5 secondi
    tween.tween_property(self, "global_position", target_pos, 1.5)
    
    # Callback al termine del tween: risveglia l'agente C++!
    tween.tween_callback(func():
        handle.call("complete")
    )
```

#### Pattern 2: Azione con Possibile Fallimento (Pathfinding / Ostacolo)
```gdscript
func _execute_patrol(target_zone: String, handle: RefCounted):
    var path_found = navigation_agent.set_target_position(get_zone_pos(target_zone))
    
    if not path_found:
        print("[ERRORE] Percorso bloccato verso ", target_zone, "! Notifico il fallimento al C++.")
        # fail() scatenerà il piano di recovery -!patrol(Target) in AgentSpeak
        handle.call("fail")
        return
        
    navigation_agent.navigation_finished.connect(func():
        handle.call("complete")
    , CONNECT_ONE_SHOT)
```

#### Pattern 3: Azione Istantanea / Senza Latenza (Suoni, Particelle, Effetti)
```gdscript
func _execute_sound(sound_name: String, handle: RefCounted):
    audio_player.play_sound(sound_name)
    # Completamento immediato: non blocca alcun frame
    handle.call("complete")
```

---

### 10.9 Integrazione Sensoriale Continua con `Area2D`

Per aggiornare le credenze dell'agente in modo puramente reattivo (Push Perceptions), la prassi ideale in Godot è collegare i segnali di collisione dei sensori fisici (`Area2D`):

```gdscript
extends CharacterBody2D

@onready var bdi_agent = $BDIAgentNative
@onready var vision_area = $VisionArea2D

func _ready():
    vision_area.body_entered.connect(_on_vision_body_entered)
    vision_area.body_exited.connect(_on_vision_body_exited)

func _on_vision_body_entered(body: Node2D):
    if body.is_in_group("enemies"):
        # L'agente percepisce il nemico: aggiunge la credenza enemy_detected(nome)
        bdi_agent.add_belief("enemy_detected", [body.name])

func _on_vision_body_exited(body: Node2D):
    if body.is_in_group("enemies"):
        # Il nemico esce dal campo visivo: rimuove la credenza
        bdi_agent.remove_belief("enemy_detected", [body.name])
```

---

### 10.10 Esempio Completo di Controller GDScript Funzionante

Ecco lo script completo (`RobotController.gd`) utilizzato nella simulazione multi-agente della tesi per orchestrare visuali, movimento, animazioni e deliberazione BDI:

```gdscript
extends CharacterBody2D

# Nodi collegati
@onready var bdi_agent: Node = $BDIAgentNative
@onready var animated_sprite: AnimatedSprite2D = $AnimatedSprite2D

# Mappa coordinate delle stanze virtuali
const ROOM_COORDINATES = {
    "chargestation": Vector2(150, 300),
    "kitchen":       Vector2(500, 300),
    "living_room":   Vector2(850, 300)
}

func _ready():
    # 1. Connessione al segnale di azione emesso dal C++
    bdi_agent.environment_action.connect(_on_bdi_environment_action)
    print("[CONTROLLER] Agente BDI '", bdi_agent.get("agent_name"), "' inizializzato con successo.")

func _on_bdi_environment_action(action_name: String, args: Array, action_handle: RefCounted):
    print("[BDI ACTION] Esecuzione richiesta: ", action_name, " con argomenti: ", args)
    
    match action_name:
        "move_to":
            var room_name = str(args[0]) if args.size() > 0 else "chargestation"
            if not ROOM_COORDINATES.has(room_name):
                print("[ERRORE] Stanza sconosciuta: ", room_name)
                action_handle.call("fail")
                return
                
            var target_pos = ROOM_COORDINATES[room_name]
            animated_sprite.play("walk")
            
            # Movimento fluido via Tween a 60 FPS
            var tween = create_tween().set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_IN_OUT)
            tween.tween_property(self, "global_position", target_pos, 1.2)
            tween.tween_callback(func():
                animated_sprite.play("idle")
                # Aggiorna la percezione di posizione nella memoria C++
                bdi_agent.remove_belief("position", ["chargestation"])
                bdi_agent.remove_belief("position", ["kitchen"])
                bdi_agent.remove_belief("position", ["living_room"])
                bdi_agent.add_belief("position", [room_name])
                
                # Risveglia l'intenzione BDI nel C++
                action_handle.call("complete")
            )

        "clean_room":
            var room_name = str(args[0]) if args.size() > 0 else ""
            animated_sprite.play("clean")
            
            # Simula tempo di lavoro di pulizia (0.8 secondi)
            var timer = get_tree().create_timer(0.8)
            timer.timeout.connect(func():
                animated_sprite.play("idle")
                # Rimuove la credenza che la stanza sia sporca
                bdi_agent.remove_belief("dirty", [room_name])
                action_handle.call("complete")
            )

        "recharge":
            animated_sprite.play("recharge")
            var timer = get_tree().create_timer(1.0)
            timer.timeout.connect(func():
                animated_sprite.play("idle")
                # Ripristina credenza batteria a 100
                bdi_agent.add_belief("battery", [100.0])
                action_handle.call("complete")
            )

        _:
            # Azione non riconosciuta o istantanea
            print("[ATTENZIONE] Azione non gestita: ", action_name, ", completo immediatamente.")
            action_handle.call("complete")

# Metodo per iniettare comandi dall'interfaccia utente (UI) o dal Player
func order_clean_room(room_name: String):
    # Inietta l'obiettivo dichiarativo: !clean_room(room_name)
    bdi_agent.post_event("+!", "clean_room", [room_name])
```

---

### 10.11 Checklist di Debug e Errori Comuni

1. **Intenzione Bloccata o Congelata:**  
   * *Causa:* Nel dispatcher di `environment_action`, uno dei rami non ha chiamato né `action_handle.call("complete")` né `action_handle.call("fail")`.  
   * *Soluzione:* Assicurarsi che qualsiasi percorso (inclusi timeout di fallimento o rami di fallback `_`) risolva sempre l'handle.
2. **Stringhe Maiuscole scambiate per Variabili Logiche:**  
   * *Causa:* Chiamare `add_belief("dirty", ["Kitchen"])` con la lettera maiuscola `"Kitchen"`. Il C++ lo interpreta come variabile non istanziata, fallendo l'unificazione con il pattern matching del piano.  
   * *Soluzione:* Usare sempre l'iniziale minuscola per costanti e atomi (`"kitchen"`).
3. **Mancata Inizializzazione dei Piani (`setup_agent_by_name`):**  
   * *Causa:* La proprietà `agent_name` nell'Inspector non coincide esattamente con il nome dell'agente definito nel file `.asl` compilato dal traspilatore (es. `"Cleaner"` vs `"cleaner_robot"`).  
   * *Soluzione:* Verificare che `agent_name` corrisponda al nome generato nel template C++.

---

## 11. Il Caso di Studio in Godot 4: Multi-Agent Cleaning Robots

Per validare l'architettura è stata sviluppata una simulazione 2D multi-agente in Godot 4:
* **Ambiente:** Stanze connesse (*chargestation, kitchen, living_room*) con sporco che appare dinamicamente.
* **Cleaner Robot (`cleaner_robot.asl`):**
  * Agente metodico: pattuglia le stanze in sequenza ciclica.
  * Monitoraggio energetico: se la batteria scende sotto il 30%, abbandona la pulizia, sospende le intenzioni correnti e attiva il piano di rientro al dock (`recharge`).
  * Revisione credenze: non appena pulisce, cancella la credenza `-dirty(R)`.
* **Smart Robot (`smart_robot.asl`):**
  * Agente opportunistico: ascolta gli eventi di sporco rilevati nell'ambiente e interviene solo nelle stanze non ancora presidiate dal primo robot, evitando sovrapposizioni.

> **Importanza Concettuale:** Dimostra che il codice AgentSpeak non gestisce coordinate cartesiane, vettori o animazioni, ma ragiona unicamente a livello di **scopi intenzionali ed epistemici**, delegando la cinematica al motore grafico tramite segnali.

---

## 12. I 4 Workbench di Benchmark e Confronto Diretto con Jason 3.3.0

I benchmark sono stati condotti su Linux x86_64, compilati con GCC 13 (`-O3`), confrontati con **Jason 3.3.0 su OpenJDK 21 LTS** con 64-Bit Server VM e G1GC.

### Tabella Riassuntiva: Testa a Testa Jason vs VESNAPRO C++

| Metrica / Operazione Cognitiva | Jason 3.3.0 (Java 21 LTS) | VESNAPRO C++ (Nativo C++17) | Vantaggio / Speedup |
| :--- | :--- | :--- | :--- |
| **Unificazione Termini (`bdi::unify`)** | $0.8774\,\mu\text{s}$ | $0.0845\,\mu\text{s}$ | **10.4&times; più veloce** |
| **Ciclo di Deliberazione BDI completo** | $15.8271\,\mu\text{s}$ | $1.3448\,\mu\text{s}$ | **11.8&times; più veloce** |
| **Inserimento 10.000 Fatti in BeliefBase** | $133.6700\,\text{ms}$ | $4.5700\,\text{ms}$ | **29.2&times; più veloce** |
| **Risoluzione SLD Regole di Horn** | $13.6823\,\mu\text{s}$ | $3.3400\,\mu\text{s}$ | **4.1&times; più veloce** |
| **Memoria RAM per Singolo Agente Attivo** | $\sim 85.00\,\text{KB}$ | $\sim 3.45\,\text{KB}$ | **24.6&times; meno RAM** |
| **Baseline Runtime Memory Overhead** | $\sim 150\text{--}300\,\text{MB}$ (JVM) | $0.00\,\text{MB}$ (Zero VM) | **Zero Overhead** |
| **Pause di Garbage Collection** | $5.0\text{--}30.0\,\text{ms}$ (Jitter) | **$0.0\,\text{ms}$ (RAII sincrono)** | **Zero Pause / Jitter Free** |

### Scalabilità su Popolazioni di Agenti (Frame Budget 16.6 ms):
* **1 Agente:** $0.64\,\mu\text{s}$ ($<0.01\%$ del frame).
* **100 Agenti:** $42.24\,\mu\text{s}$ ($0.25\%$ del frame).
* **500 Agenti:** $170.60\,\mu\text{s}$ ($1.02\%$ del frame).
* **1.000 Agenti Concorrenti:** **$359.71\,\mu\text{s}$ ($0.36\,\text{ms}$)**, pari a solo il **2.16% del frame budget** di $16.66\,\text{ms}$!
* *Significato pratico:* Resta oltre il **97.8% del tempo di calcolo di ogni frame** a disposizione per il rendering grafico a 60 FPS, la simulazione fisica e l'audio!

---

## 13. Risposte alle 3 Research Questions (Sintesi per l'Esame)

Se durante la discussione ti chiedono: *"Quali erano le Research Questions e cosa avete dimostrato?"*, ecco le risposte definitive:

### RQ1: Fedeltà Semantica AOT
> *"È possibile compilare Ahead-Of-Time la semantica completa di AgentSpeak in C++17 senza sacrificare la chiarezza dichiarativa ed eliminando la macchina virtuale?"*
* **Risposta:** **Sì.** Il transpiler basato su Lark traduce piani, guardie logiche, annotazioni `[source(...)]`, trigger ed eventi in classi C++ con automi a stati finiti FSM. L'autore scrive in puro codice dichiarativo AgentSpeak, e il codice generato mantiene la totale parità semantica rispetto a Jason, ma viene compilato in puro linguaggio macchina nativo.

### RQ2: Determinismo e Frame Budget 60/120 FPS
> *"Un'architettura BDI nativa può eliminare le pause del Garbage Collector e garantire tempi di deliberazione sub-millisecondo per frame budget a 60 e 120 FPS?"*
* **Risposta:** **Sì.** Il ciclo di ragionamento di un agente richiede $1.34\,\mu\text{s}$ (11.8x più veloce di Jason). 1.000 agenti simultanei consumano solo $0.36\,\text{ms}$ per frame (2.16% del frame). La deallocazione RAII sincrona azzera le pause GC ($0.0\,\text{ms}$ pause), garantendo stabilità a 60 e 120 FPS.

### RQ3: Efficienza Algoritmica DOD e Union-Find
> *"Quanto migliorano il throughput computazionale e l'impronta di memoria il Data-Oriented Design e l'unificazione Union-Find rispetto ai grafi ad oggetti JVM?"*
* **Risposta:** **Miglioramento eccezionale su tutte le dimensioni.** L'unificazione Union-Find su array contiguo con compressione del cammino è **10.4x più veloce** di Jason. L'impronta di memoria per singolo agente scende da $85\,\text{KB}$ a **$3.45\,\text{KB}$ (riduzione di 24.6x)**, azzerando l'overhead di $150\text{--}300\,\text{MB}$ della Java Virtual Machine.

---

## 14. Limiti Attuali e Sviluppi Futuri

Dimostrare la consapevolezza dei limiti della propria architettura è segno di grande maturità scientifica:

### Limiti Attuali:
1. **Scansione delle Intenzioni Sospese:** Lo scheduler round-robin itera su tutte le intenzioni attive; se un agente ha molte azioni durative in corso, esamina comunque intenzioni con stato `SUSPENDED`. *Soluzione futura:* separare le intenzioni in due code distinte (`running_intentions` e `suspended_intentions`) per complessità $\mathcal{O}(|\mathcal{I}_{run}|)$.
2. **Esecuzione Single-Threaded:** Attualmente tutti gli agenti deliberano sul thread principale dentro `_process`.
3. **Mancanza di Riconsiderazione Dinamica Asincrona:** Se durante un'azione durativa di 5 secondi una precondizione decade improvvisamente, serve una callback esplicita di abort dell'azione verso il motore fisico.

### Sviluppi Futuri:
1. **Coroutine Native C++20 (`co_await`):** Sostituire la macchina a stati `switch(step_index)` con vere coroutine stackless C++20:
   ```cpp
   co_await ctx.execute_action_async("move_to", { target });
   ```
2. **Parallel Job System Multi-Core:** Scalare a 10.000+ agenti distribuendo la valutazione dei contesti e il trigger matching su thread worker tramite un'architettura a ring buffer lock-free.
3. **Multiplayer e FIPA-ACL su Rete:** Usare FlatBuffers o Protobuf per scambiare messaggi FIPA tra server dedicati e client via Godot High-Level Multiplayer API.
4. **Porting su Unreal Engine 5 (MassEntity) e Unity (DOTS):** Incapsulare `bdi_core` con wrapper C-ABI per usarlo nei sistemi ECS industriali di Unreal e Unity.

---

## 15. Cheat Sheet delle Domande Trabocchetto della Commissione

Ecco le domande classiche che un relatore rigoroso o un controrelatore potrebbe farti durante la discussione:

#### D1: *"Perché non avete usato CArtAgO o EIS per collegare gli agenti all'ambiente?"*
* **Risposta:** CArtAgO ed EIS (Environment Interface Standard) sono middleware fantastici per la ricerca accademica, ma sono basati su Java o socket IPC. Aggiungere uno strato di astrazione IPC middleware avrebbe re-introdotto esattamente i colli di bottiglia di marshaling e latenza che volevamo debellare. VESNAPRO si collega direttamente al motore tramite GDExtension, dialogando via puntatori C++ in memoria condivisa con overhead zero.

#### D2: *"Perché non assegnare un thread del sistema operativo (`std::thread`) a ciascun agente?"*
* **Risposta:** Se abbiamo 500 agenti ciascuno con 2 intenzioni concorrenti, il sistema operativo dovrebbe gestire 1.000 thread. Il costo di context-switching del kernel tra 1.000 thread consumerebbe da solo tutto il frame budget di 16.6 ms, oltre a introdurre problemi di lock contention sulle credenze. Le coroutine cooperative stackless (slicing round-robin) permettono a 1.000 agenti di avanzare cooperativamente nello stesso thread in frazioni di millisecondo senza nessun lock.

#### D3: *"Come gestite l'Occur Check nell'unificazione?"*
* **Risposta:** Negli script multi-agente AgentSpeak i piani associano variabili logiche a costanti di gioco o a termini simbolici composti ben tipizzati, senza creare cicli autoreferenziali ($X = f(X)$). Per mantenere tempo strettamente ammortizzato $\mathcal{O}(\alpha(n))$, l'algoritmo Union-Find implementato non esegue l'Occur Check completo (esattamente come fanno la maggior parte dei compilatori Prolog industriali moderni per ragioni di efficienza), garantendo esecuzione sub-microsecondo.

#### D4: *"In cosa differisce l'Action Handle Pattern dal paradigma Task di Unreal o dalle Promise?"*
* **Risposta:** L'Action Handle si ispira concettualmente ai future/promise asincroni, ma è specializzato per il ciclo BDI. Non si limita a segnalare la fine dell'azione: gestisce il cambio di stato dell'intenzione BDI (`SUSPENDED` &rarr; `RUNNING`), permettendo al ciclo di ragionamento di continuare a valutare nuovi eventi reattivi prioritari mentre l'azione fisica è ancora in esecuzione nel motore di gioco.

---

*Compendio redatto per Francesco Matano – Tesi di Laurea Magistrale in Informatica, Università degli Studi di Genova.*
