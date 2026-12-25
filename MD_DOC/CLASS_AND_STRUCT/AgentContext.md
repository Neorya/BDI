# `bdi::AgentContext` — Interfaccia Ponte tra Piano e Agente

`bdi::AgentContext` (definita in `TRANSPILER/CPP_LIB/agent/AgentContext.hpp`) è l'interfaccia astratta passata ad ogni invocazione di `Plan::execute_step(size_t& step, AgentContext& ctx, Substitution& subst)`.

---

## 1. Perché Esiste (Pattern Architetturale)
Invece di passare direttamente un puntatore a `bdi::Agent` dentro i piani generati dal transpiler, `bdi::Intention` implementa `AgentContext` per ottenere due vantaggi chiave:
1. **Eliminare le dipendenze circolari C++** tra `Agent.hpp`, `Intention.hpp` e `Plan.hpp` (fondamentale in una libreria **header-only**).
2. **Incapsulamento e isolamento:** ogni piano vede solo le operazioni sicure consentite durante uno step (query/update belief, invio sub-goal, azioni sull'ambiente e stato dell'azione durativa corrente), senza poter manipolare direttamente gli interni di `Agent`.

---

## 2. Dichiarazione Completa dell'Interfaccia (`AgentContext.hpp`)

```cpp
class AgentContext {
public:
    virtual ~AgentContext() = default;

    // --- Azioni esterne durative (Bridge verso Godot / Ambiente) ---
    virtual void act_on_environment(const std::string& action, const std::vector<Term>& args) = 0;
    virtual bool is_action_started() const = 0;
    virtual bool is_action_completed() const = 0;
    virtual bool environment_action_failed() const = 0;
    virtual void reset_action_status() = 0;

    // --- Identità ed Eventi ---
    virtual std::string get_agent_name() const = 0;
    virtual void post_event(const Event& e) = 0;

    // --- Accesso alla BeliefBase ---
    virtual bool check_belief(const Literal& query) const = 0;
    virtual std::vector<Substitution> query_beliefs(const Literal& query) const = 0;
    virtual void add_belief(const std::string& functor, const std::vector<Term>& args) = 0;
    virtual void remove_belief(const std::string& functor, const std::vector<Term>& args) = 0;

    // --- Estensioni & Sospensione ---
    virtual bool execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) = 0;
    virtual void suspend_for(long long ms) = 0;
};
```

---

## 3. Ruolo nella Sospensione Non Bloccante (`SUSPENDED`)
Quando un `case` nello `switch(step)` di un piano compilato incontra un'azione esterna (es. `move_to(kitchen)`):
1. Controlla `ctx.is_action_started()`: se `false`, invoca `ctx.act_on_environment("move_to", args)` (che in Godot crea un `BDIActionHandle` ed emette `environment_action`) e ritorna `ExecutionStatus::SUSPENDED`.
2. Nei frame successivi controlla `ctx.is_action_completed()` (in $\mathcal{O}(1)$): finché è `false`, resta `SUSPENDED`.
3. Quando Godot chiama `handle.complete()`, `is_action_completed()` diventa `true` → il piano chiama `ctx.reset_action_status()`, incrementa `step++` e ritorna `ExecutionStatus::RUNNING`.
