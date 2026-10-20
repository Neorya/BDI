#include <iostream>
#include "../CPP_LIB/bdi_core.hpp"

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_buyer_0 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("start", {
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        bdi::Literal query_lit("wanted", {
            bdi::Term("Item", true),
            bdi::Term("Price", true),
        }, {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Buyer: Requesting quote for"));
                args.push_back(bdi::find_root(bdi::Term("Item", true), subst));
                args.push_back(bdi::Term("at max"));
                args.push_back(bdi::find_root(bdi::Term("Price", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("vendor"));
                args.push_back(bdi::Term("achieve"));
                {
        std::vector<bdi::Term> lit_step_args;
        lit_step_args.push_back(bdi::find_root(bdi::Term("Item", true), subst));lit_step_args.push_back(bdi::find_root(bdi::Term("Price", true), subst));
        args.push_back(bdi::Term(bdi::Literal("request_quote", lit_step_args)));
    }
                if (!bdi::execute_internal_action("send", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_buyer_0>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_buyer_1 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("deal_accepted", {
            bdi::Term("Item", true),
            bdi::Term("FinalPrice", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        {
        bdi::Literal query_lit("budget", {
            bdi::Term("B", true),
        }, {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            {
        {
            bdi::Term left  = bdi::find_root(bdi::Term("B", true), current_subst);
            bdi::Term right = bdi::find_root(bdi::Term("FinalPrice", true), current_subst);
            bool ok = false; ok = left.as_double() >= right.as_double();
            if (ok) { subst = current_subst; return true; }
        }
}
        }
}
}
        return false;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Buyer: Accepting offer for"));
                args.push_back(bdi::find_root(bdi::Term("Item", true), subst));
                args.push_back(bdi::Term("at price"));
                args.push_back(bdi::find_root(bdi::Term("FinalPrice", true), subst));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::find_root(bdi::Term("B", true), subst));
                
                ctx.remove_belief("budget", args);
                
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 2: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term((bdi::find_root(bdi::find_root(bdi::Term("B", true), subst), subst).as_double() - bdi::find_root(bdi::find_root(bdi::Term("FinalPrice", true), subst), subst).as_double())));
                
                ctx.add_belief("budget", args);
                
                current_step = 3;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 3: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Buyer: Transaction complete. New budget:"));
                args.push_back(bdi::Term((bdi::find_root(bdi::find_root(bdi::Term("B", true), subst), subst).as_double() - bdi::find_root(bdi::find_root(bdi::Term("FinalPrice", true), subst), subst).as_double())));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 4;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_buyer_1>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_vendor_0 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("request_quote", {
            bdi::Term("Item", true),
            bdi::Term("OfferPrice", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        bdi::Literal query_lit("can_sell", {
            bdi::Term("Item", true),
            bdi::Term("OfferPrice", true),
        }, {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Vendor: Offer for"));
                args.push_back(bdi::find_root(bdi::Term("Item", true), subst));
                args.push_back(bdi::Term("of"));
                args.push_back(bdi::find_root(bdi::Term("OfferPrice", true), subst));
                args.push_back(bdi::Term("ACCEPTED."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            case 1: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("buyer"));
                args.push_back(bdi::Term("achieve"));
                {
        std::vector<bdi::Term> lit_step_args;
        lit_step_args.push_back(bdi::find_root(bdi::Term("Item", true), subst));lit_step_args.push_back(bdi::find_root(bdi::Term("OfferPrice", true), subst));
        args.push_back(bdi::Term(bdi::Literal("deal_accepted", lit_step_args)));
    }
                if (!bdi::execute_internal_action("send", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 2;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_vendor_0>(*this);
    }
};

/**
 * @file Plan_template.j2
 * @brief Jinja2 template for generating the C++ class of an AgentSpeak plan (Plan_Static_<id>).
 * 
 * This template translates the structure of an AgentSpeak plan (+!trigger : context <- body)
 * into a native C++ class derived from `bdi::Plan`. It manages:
 * - Unification and trigger matching (method `match`).
 * - Logical evaluation of context conditions (method `check_context`).
 * - State machine sequential execution of the plan body (method `execute_step`).
 * - Dynamic instance cloning for active intentions (method `clone`).
 * 
 * @param plan_id Unique identifier generated for the plan.
 * @param data AgentSpeak AST data structure containing trigger, context, and body.
 */











/**
 * @brief Generated class representing a static plan translated from AgentSpeak.
 * Inherits from bdi::Plan and implements lifecycle methods:
 * unification (match), context evaluation (check_context), and execution (execute_step).
 */
class Plan_Static_vendor_1 : public bdi::Plan {
private:
    /** @brief Index of the current step executing in the plan body. */
    int current_step = 0;
    bool subgoal_posted = false;

public:
    /**
     * @brief Checks if the current event activates this plan.
     * Performs unification between the plan trigger and the received event.
     * @param event The triggering event to check.
     * @param subst The current substitution, updated upon unification.
     * @return true if the plan is activable by the event, false otherwise.
     */
    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!") return false;
        return bdi::Literal("request_quote", {
            bdi::Term("Item", true),
            bdi::Term("OfferPrice", true),
        }, {
        }).unify_with(event.literal, subst);
    }

    /**
     * @brief Evaluates the context condition of the plan.
     * Evaluates logical expressions against the belief base.
     * @param subst The current substitution to use and update.
     * @param bb The agent's belief base (BeliefBase).
     * @return true if the context is satisfied and the plan can proceed, false otherwise.
     */
    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        bdi::Substitution current_subst = subst;
        {
        if ([&]() -> bool {
            bdi::Substitution local_subst = current_subst;
            bdi::Substitution& subst = local_subst;
            bdi::Substitution current_subst = local_subst;
            {
        bdi::Literal query_lit("can_sell", {
            bdi::Term("Item", true),
            bdi::Term("OfferPrice", true),
        }, {
        });
        for (auto& sol : bb.query(query_lit, current_subst)) {
            bdi::Substitution current_subst = sol;
            subst = current_subst; return true;
        }
}
            return false;
        }()) {
            // Negation failed (internal expression found a solution)
        } else {
            subst = current_subst; return true;
        }
}
        return false;
    }

    /**
     * @brief Executes sequentially the steps defined in the plan body.
     * Implements a state machine via switch-case based on current_step.
     * Supports internal actions, external actions, mental updates, and sub-goals.
     * @param subst The current substitution of the plan.
     * @param ctx The agent execution context (AgentContext).
     * @return RUNNING if more cycles are needed, FAILED on failure, SUCCESS when completed.
     */
    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        switch (current_step) {
            case 0: {
                std::vector<bdi::Term> args;
                args.push_back(bdi::Term("Vendor: Offer for"));
                args.push_back(bdi::find_root(bdi::Term("Item", true), subst));
                args.push_back(bdi::Term("of"));
                args.push_back(bdi::find_root(bdi::Term("OfferPrice", true), subst));
                args.push_back(bdi::Term("REJECTED. Insufficient price."));
                if (!bdi::execute_internal_action("print", args, subst, ctx))
                    return bdi::ExecutionStatus::FAILED;
                current_step = 1;
                return bdi::ExecutionStatus::RUNNING;
            }
            default: return bdi::ExecutionStatus::SUCCESS;
        }
    }

    /**
     * @brief Creates and returns an independent copy (clone) of this plan.
     * Necessary to instantiate new plans from the template stored in PlanLibrary.
     * @return A unique pointer (std::unique_ptr) to the new cloned plan instance.
     */
    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<Plan_Static_vendor_1>(*this);
    }
};

