## AgentContext
---

Classe che viene usata solo come ponte tra il piano e l'agente, così da evitare: 
- dipendenze circolari
- che il piano acceda direttamente all'agente

```cpp
class AgentContext {
public:
    virtual ~AgentContext() = default;

    /** @brief Esegue un'azione nell'ambiente esterno. */
    virtual void act_on_environment(const std::string& action, const std::vector<Term>& args) = 0;
    /** @brief Verifica se l'azione corrente è iniziata. */
    virtual bool is_action_started() const = 0;
    /** @brief Verifica se l'azione corrente è completata. */
    virtual bool is_action_completed() const = 0;
    /** @brief Verifica se l'ultima azione nell'ambiente è fallita. */
    virtual bool environment_action_failed() const = 0;
    /** @brief Resetta lo stato delle azioni per il prossimo passo. */
    virtual void reset_action_status() = 0;
    /** @brief Restituisce il nome identificativo dell'agente. */
    virtual std::string get_agent_name() const = 0;
    /** @brief Inserisce un nuovo evento nella coda dell'agente (es: sotto-obiettivi). */
    virtual void post_event(const Event& e) = 0;
    /** @brief Verifica se una credenza esiste nella Belief Base. */
    virtual bool check_belief(const Literal& query) const = 0;
    /** 
     * @brief Esegue una query complessa e restituisce tutte le possibili unificazioni.
     * @return Vettore di mappe di sostituzione (una per ogni fatto che unifica).
     */
    virtual std::vector<Substitution> query_beliefs(const Literal& query) const = 0;
    /** @brief Aggiunge internamente una nuova credenza. */
    virtual void add_belief(const std::string& functor, const std::vector<Term>& args) = 0;
    /** @brief Rimuove internamente una credenza esistente. */
    virtual void remove_belief(const std::string& functor, const std::vector<Term>& args) = 0;
    /** @brief Esegue una funzione custom registrata dal programmatore. */
    virtual bool execute_custom_action(const std::string& name, const std::vector<Term>& args, Substitution& subst) = 0;
    /** @brief Sospende l'intenzione corrente per un certo numero di millisecondi. */
    virtual void suspend_for(long long ms) = 0;
};
```