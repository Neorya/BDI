# Concorrenza Cooperativa, Macchine a Stati `switch(step)` e Coroutine C++20

L'esecuzione di migliaia di agenti BDI dentro un game loop sincrono a 60/120 FPS richiede un modello di concorrenza cooperativa a costo quasi nullo, evitando sia l'approccio *1 thread OS per agente* sia il blocco del thread principale durante azioni fisiche durative.

---

## 1. Perché NON 1 Thread OS per Agente
* **Overhead di memoria e context switch:** ogni thread OS alloca uno stack dedicato (tipicamente $1\text{--}8\,\text{MB}$) e introduce *context switching* del kernel.
* **Conflitto con il Game Loop:** Godot 4 esegue rendering, fisica e script dentro `_process(delta)` sul main thread; accedere allo SceneTree da centinaia di thread esterni richiede mutex e genera lock contention e jitter.

---

## 2. Soluzione Attuale in VEsNA-ProC++ (C++17): Coroutine Stackless via `switch(step)`
Per restare compatibile con **C++17 puro** senza dipendere da coroutine C++20 né da thread secondari, il transpiler compila il corpo di ogni piano `.asl` in una **macchina a stati riprendibile** (`bdi::Plan::execute_step()`):

```cpp
ExecutionStatus execute_step(size_t& step, AgentContext& ctx, Substitution& s) override {
    switch (step) {
        case 0: // Azione esterna durativa: move_to(R)
            if (!ctx.is_action_started()) {
                ctx.act_on_environment("move_to", {s.apply(Var("R"))});
                return ExecutionStatus::SUSPENDED;
            }
            if (!ctx.is_action_completed())
                return ExecutionStatus::SUSPENDED;
            ctx.reset_action_status();
            step++;
            return ExecutionStatus::RUNNING;
        case 1: // Passo successivo del piano...
            ...
    }
}
```

### I 3 Vantaggi Chiave
1. **1 Step per Tick:** ogni chiamata esegue al massimo un'istruzione del piano, mantenendo il costo per frame deterministico.
2. **Sospensione Non Bloccante (`SUSPENDED`):** quando un'azione fisica dura decine di frame (es. camminata o animazione in Godot), l'intenzione ritorna `ExecutionStatus::SUSPENDED` e cede subito il controllo al game loop.
3. **Scheduling Round-Robin delle Intenzioni:** un agente può portare avanti più intenzioni attive in parallelo (`next_intention_idx`); le intenzioni sospese vengono saltate in $\mathcal{O}(1)$ controllando solo un flag booleano (`WB5.2`: $2.92\,\text{ms}$ per $5.000$ agenti $\times$ $5$ intenzioni = **13.7×** più veloce di Jason).

---

## 3. Ciclo Completo con `BDIActionHandle` in Godot 4
1. **Frame $t$:** `execute_step()` invoca `act_on_environment("move_to", args)`. `BDIAgentNative` crea un `BDIActionHandle` legato al puntatore `bdi::Intention*`, emette il segnale Godot `environment_action(name, args, handle)` e l'intenzione va in **`SUSPENDED`**.
2. **Frame $t+1 \dots t+k$:** GDScript muove lo sprite tramite `Tween` / `NavigationAgent2D` a 60 FPS fluidi.
3. **Frame $t+k+1$:** al termine dell'animazione, GDScript invoca esplicitamente **`handle.call("complete")`** (o `handle.call("fail")`). Al tick successivo `execute_step()` vede `is_action_completed() == true` e avanza a `step + 1`.

> **Nota critica (Responsabilità lato host):** il runtime BDI non ha modo di sapere da solo quando un'animazione o un movimento fisico finisce in Godot. Se lo script utente dimentica di chiamare `handle.complete()` o `handle.fail()`, l'intenzione resta `SUSPENDED` indefinitamente.

---

## 4. Evoluzioni Future: Coroutine C++20 e Parallelismo Multi-Core
* **Coroutine Native C++20 (`co_await`):** invece dello `switch(step)` generato dal transpiler, il compilatore C++20 gestirebbe nativamente sospensione e ripresa su `BDIActionHandle`, semplificando cicli/condizionali annidati e rimuovendo anche il polling $\mathcal{O}(1)$ tramite risveglio event-driven diretto.
* **Parallelismo su `WorkerThreadPool` di Godot:** per scalare oltre $10.000\text{--}50.000$ agenti, partizionare gli agenti in $M$ slice indipendenti su più core (Fase 1: ingestion percezioni → Barriera 1 → Fase 2: deliberazione & SLD parallela → Barriera 2: commit double-buffered e dispatch segnali sul main thread).
