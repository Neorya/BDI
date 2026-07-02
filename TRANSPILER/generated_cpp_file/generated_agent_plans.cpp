/**
 * @file generated_agent_plans.cpp
 * @brief Piani degli agenti generati automaticamente dal transpiler.
 * 
 * Questo file è generato automaticamente. Modificarlo manualmente
 * potrebbe comportare la perdita delle modifiche.
 */
#include <iostream>
#include "../CPP_LIB/bdi_core.hpp"











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_smart_robot_0 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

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
                args.push_back(bdi::Term("Avvio dell'agente intelligente."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "clean_rooms", args));
                current_step = 2;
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
        return std::make_unique<Plan_Static_smart_robot_0>(*this);
    }
};











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_smart_robot_1 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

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
        return bdi::Literal("clean_rooms", {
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
        {
        bdi::Literal query_lit("needs_cleaning", {
            bdi::Term("R", true),
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
        return false;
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
                args.push_back(bdi::Term("Vado a pulire la stanza: "));
                args.push_back(bdi::find_root(bdi::Term("R", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("R", true), subst));
                if ("-" == "+") ctx.add_belief("dirt_detected", args);
                else ctx.remove_belief("dirt_detected", args);
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "clean_rooms", args));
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
        return std::make_unique<Plan_Static_smart_robot_1>(*this);
    }
};











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_smart_robot_2 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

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
        return bdi::Literal("clean_rooms", {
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
        {
        bdi::Literal query_lit("low_battery", {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
        return false;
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
                args.push_back(bdi::Term("Attenzione! La batteria e' troppo bassa. Ritorno alla base di ricarica."));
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
        return std::make_unique<Plan_Static_smart_robot_2>(*this);
    }
};











/**
 * @brief Classe generata per rappresentare un piano statico tradotto da AgentSpeak.
 * Eredita da bdi::Plan e ne implementa i metodi per la gestione del ciclo di vita:
 * unificazione (match), valutazione del contesto (check_context) ed esecuzione (execute_step).
 */
class Plan_Static_smart_robot_3 : public bdi::Plan {
private:
    /** @brief Indice del passo corrente in esecuzione nel corpo del piano. */
    int current_step = 0;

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
        return bdi::Literal("clean_rooms", {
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
                args.push_back(bdi::Term("Nessuna azione richiesta. Mi metto in standby."));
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
        return std::make_unique<Plan_Static_smart_robot_3>(*this);
    }
};

