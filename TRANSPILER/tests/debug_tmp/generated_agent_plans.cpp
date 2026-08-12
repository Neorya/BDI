#include <iostream>
#include "../CPP_LIB/bdi_core.hpp"

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_coordinator_0 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("start", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Coordinator: Avvio sistema complesso MAS..."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("tell"));
                args.push_back(bdi::Term("team_member"));
                if (!bdi::execute_internal_action("broadcast", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                {
        std::vector<bdi::Term> _list_elems;
            _list_elems.push_back(bdi::Term(10.0));
            _list_elems.push_back(bdi::Term(20.0));
            _list_elems.push_back(bdi::Term(30.0));
            _list_elems.push_back(bdi::Term(40.0));
        args.push_back(bdi::Term(_list_elems));
    }
                args.push_back(bdi::find_root(bdi::Term("N", true), subst));
                if (!bdi::execute_internal_action("length", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Coordinator: Calcolata lunghezza lista input: "));
                args.push_back(bdi::find_root(bdi::Term("N", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                {
        std::vector<bdi::Term> _list_elems;
            _list_elems.push_back(bdi::Term(10.0));
            _list_elems.push_back(bdi::Term(20.0));
            _list_elems.push_back(bdi::Term(30.0));
            _list_elems.push_back(bdi::Term(40.0));
        args.push_back(bdi::Term(_list_elems));
    }
                args.push_back(bdi::find_root(bdi::Term("RisInvertito", true), subst));
                if (!bdi::execute_internal_action("list_reverse", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 5: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Coordinator: Lista invertita tramite internal action: "));
                args.push_back(bdi::find_root(bdi::Term("RisInvertito", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 6;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 6: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "supervisiona", args));
                current_step = 7;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 7: {
                std::vector<bdi::Term> args;
                {
        std::vector<bdi::Term> _list_elems;
            _list_elems.push_back(bdi::Term("task_pesante"));
            _list_elems.push_back(bdi::Term("task_leggero"));
        args.push_back(bdi::Term(_list_elems));
    }
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "assegna_gruppo", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("assegna_gruppo")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("assegna_gruppo")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 8;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_coordinator_0>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_coordinator_1 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("assegna_gruppo", {
            bdi::Term(std::vector<bdi::Term>{ bdi::Term(bdi::ListCons(bdi::Term("H", true), bdi::Term("T", true))) }),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Coordinator: Assegno task da testa lista cons: "));
                args.push_back(bdi::find_root(bdi::Term("H", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("worker_alpha"));
                args.push_back(bdi::Term("achieve"));
                {
        std::vector<bdi::Term> lit_step_args;
        lit_step_args.push_back(bdi::find_root(bdi::Term("H", true), subst));
        args.push_back(bdi::Term(bdi::Literal("esegui_task", lit_step_args)));
    }
                if (!bdi::execute_internal_action("send", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("T", true), subst));
                if (!subgoal_posted) {
                    ctx.post_event(bdi::Event("+!", "assegna_gruppo", args));
                    subgoal_posted = true;
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_active_goal("assegna_gruppo")) {
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.has_failed_goal("assegna_gruppo")) {
                    subgoal_posted = false;
                    return bdi::ExecutionStatus::FAILED;
                }
                subgoal_posted = false;
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_coordinator_1>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_coordinator_2 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("assegna_gruppo", {
            bdi::Term(std::vector<bdi::Term>{  }),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Coordinator: Tutti i task della lista cons sono stati distribuiti!"));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_coordinator_2>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_coordinator_3 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("supervisiona", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Coordinator: Supervisione in background attivata (parallel goal)!"));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("W", true), subst));
                args.push_back(bdi::Term("team_member"));
                args.push_back(bdi::find_root(bdi::Term("Membri", true), subst));
                if (!bdi::execute_internal_action("findall", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("Membri", true), subst));
                args.push_back(bdi::find_root(bdi::Term("Conteggio", true), subst));
                if (!bdi::execute_internal_action("length", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Coordinator: Trovati membri del gruppo tramite findall: "));
                args.push_back(bdi::find_root(bdi::Term("Membri", true), subst));
                args.push_back(bdi::Term(" totale: "));
                args.push_back(bdi::find_root(bdi::Term("Conteggio", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_coordinator_3>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_worker_alpha_0 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+") return false;
        return bdi::Literal("team_member", {
        }, {
            bdi::Term(bdi::Literal("source", { bdi::Term("M", true) })),
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("WorkerAlpha: Registrato segnale team dal coordinator: "));
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_worker_alpha_0>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_worker_alpha_1 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("esegui_task", {
            bdi::Term("T", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("WorkerAlpha: Ricevuto task cons: "));
                args.push_back(bdi::find_root(bdi::Term("T", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("T", true), subst));
                args.push_back(bdi::Term("completato"));
                args.push_back(bdi::find_root(bdi::Term("TAnnotato", true), subst));
                if (!bdi::execute_internal_action("add_annot", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("WorkerAlpha: Applicata annotazione al task: "));
                args.push_back(bdi::find_root(bdi::Term("TAnnotato", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_worker_alpha_1>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Template Jinja2 per la generazione della classe C++ di un piano AgentSpeak (Plan_Static_<id>).
 * 
 * Questo template traduce la struttura di un piano AgentSpeak (+!trigger : context <- body)
 * in una classe C++ nativa derivata da `bdi::Plan`. Gestisce:
 * - Unificazione e corrispondenza del trigger (metodo `match`).
 * - Valutazione logica delle condizioni di contesto (metodo `check_context`).
 * - Esecuzione sequenziale a macchina a stati del corpo del piano (metodo `execute_step`).
 * - Clonazione dinamica dell'istanza per le intenzioni attive (metodo `clone`).
 * 
 * @param plan_id Identificativo univoco generato per il piano.
 * @param data Struttura dati AST AgentSpeak contenente trigger, context e body.
 */











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_worker_beta_0 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Verifica se l'evento corrente attiva questo piano.
     * Effettua l'unificazione tra il trigger del piano e l'evento ricevuto.
     * @param event L'evento scatenante da controllare.
     * @param subst La sostituzione corrente, che verrà aggiornata in caso di unificazione.
     * @return true se il piano è attivabile dall'evento, false altrimenti.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+") return false;
        return bdi::Literal("team_member", {
        }, {
            bdi::Term(bdi::Literal("source", { bdi::Term("M", true) })),
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Valuta la condizione di contesto (context) del piano.
     * Esegue le espressioni logiche tradotte sulla base di credenze.
     * @param subst La sostituzione corrente da utilizzare e aggiornare.
     * @param bb La base di credenze (BeliefBase) dell'agente.
     * @return true se il contesto è soddisfatto e il piano può procedere, false altrimenti.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    /**
     * @brief Esegue in sequenza i passi definiti nel corpo (body) del piano.
     * Implementa una macchina a stati tramite switch-case basata su current_step.
     * Supporta azioni interne, esterne, operazioni mentali (mental update) e gestione di sub-goal.
     * @param subst La sostituzione attuale del piano.
     * @param ctx Il contesto di esecuzione dell'agente (AgentContext).
     * @return RUNNING se il piano necessita di altri cicli, FAILED in caso di fallimento di un'azione, SUCCESS se completato.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("WorkerBeta: Registrato segnale team dal coordinator: "));
                args.push_back(bdi::find_root(bdi::Term("M", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Crea e restituisce una copia indipendente (clone) di questo piano.
     * Necessario per istanziare nuovi piani a partire dal template memorizzato nel PlanLibrary.
     * @return Un puntatore unico (std::unique_ptr) alla nuova istanza clonata del piano.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_worker_beta_0>(*this);
    }
};

