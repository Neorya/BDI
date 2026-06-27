/**
 * @file generated_agent_plans.cpp
 * @brief Piani degli agenti generati automaticamente dal transpiler.
 * 
 * Questo file è generato automaticamente. Modificarlo manualmente
 * potrebbe comportare la perdita delle modifiche.
 */
#include <iostream>
#include "../CPP_LIB/bdi_core.hpp"

class Plan_Static_cleaner_robot_0 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("start", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        return true;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Robot pronto per le pulizie"));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ispeziona", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_0>(*this);
    }
};

class Plan_Static_cleaner_robot_1 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ispeziona", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    {
    bdi::Literal query_lit("batteria", {
        bdi::Term("B", true),
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        {
    {
        bdi::Term left  = bdi::find_root(bdi::Term("B", true), current_subst);
        bdi::Term right = bdi::find_root(bdi::Term(30.0), current_subst);
        bool ok = false; ok = left.as_double() > right.as_double();
        if (ok) { subst = current_subst; return true; }
    }
}
    }
}
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Batteria sufficiente ("));
                args.push_back(bdi::find_root(bdi::Term("B", true), subst));
                args.push_back(bdi::Term("%). Inizio ispezione..."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "pulisci_se_sporco", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_1>(*this);
    }
};

class Plan_Static_cleaner_robot_2 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ispeziona", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    {
    bdi::Literal query_lit("batteria", {
        bdi::Term("B", true),
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        {
    {
        bdi::Term left  = bdi::find_root(bdi::Term("B", true), current_subst);
        bdi::Term right = bdi::find_root(bdi::Term(30.0), current_subst);
        bool ok = false; ok = left.as_double() <= right.as_double();
        if (ok) { subst = current_subst; return true; }
    }
}
    }
}
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Batteria bassa ("));
                args.push_back(bdi::find_root(bdi::Term("B", true), subst));
                args.push_back(bdi::Term("%). Vado a ricaricare."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ricarica", args));
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_2>(*this);
    }
};

class Plan_Static_cleaner_robot_3 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("pulisci_se_sporco", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    bdi::Literal query_lit("sporco", {
        bdi::Term("S", true),
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Trovato sporco in: "));
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if ("+" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("pulisci", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 5;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 5: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                if ("-" == "+") ctx.add_belief("sporco", args);
                else ctx.remove_belief("sporco", args);
                current_step = 6;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 6: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Stanza "));
                args.push_back(bdi::find_root(bdi::Term("S", true), subst));
                args.push_back(bdi::Term(" pulita!"));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 7;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 7: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ispeziona", args));
                current_step = 8;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_3>(*this);
    }
};

class Plan_Static_cleaner_robot_4 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("pulisci_se_sporco", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    if (bb.query(bdi::Literal("sporco", {
        bdi::Term("__anon_1", true),
    }), current_subst).empty()) {
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Tutte le stanze sono pulite. Riposo."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 2;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("soggiorno"));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("cucina"));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if ("+" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_4>(*this);
    }
};

class Plan_Static_cleaner_robot_5 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ricarica", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    bdi::Literal query_lit("posizione", {
        bdi::Term("caricabatterie"),
    });
    for (auto& sol : bb.query(query_lit, current_subst)) {
        bdi::Substitution current_subst = sol;
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("In carica..."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("__anon_2", true), subst));
                if ("-" == "+") ctx.add_belief("batteria", args);
                else ctx.remove_belief("batteria", args);
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term(100.0));
                if ("+" == "+") ctx.add_belief("batteria", args);
                else ctx.remove_belief("batteria", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Ricarica completata."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 4: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ispeziona", args));
                current_step = 5;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_5>(*this);
    }
};

class Plan_Static_cleaner_robot_6 : public bdi::Plan {
private:
    int current_step = 0;

public:
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("ricarica", {
        }, {
        }).unify_with(event.literal, subst);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
    if (bb.query(bdi::Literal("posizione", {
        bdi::Term("caricabatterie"),
    }), current_subst).empty()) {
        subst = current_subst; return true;
    }
}
        return false;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if (!ctx.is_action_started()) {
                    ctx.act_on_environment("muoviti", args);
                    return bdi::ExecutionStatus::RUNNING;
                }
                if (ctx.is_action_completed()) {
                    current_step = 1;
                    ctx.reset_action_status();
                    return bdi::ExecutionStatus::RUNNING;
                }
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("__anon_3", true), subst));
                if ("-" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("caricabatterie"));
                if ("+" == "+") ctx.add_belief("posizione", args);
                else ctx.remove_belief("posizione", args);
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                ctx.post_event(bdi::Event("+!", "ricarica", args));
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_cleaner_robot_6>(*this);
    }
};

