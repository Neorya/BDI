/**
 * @file vesna_lua_bridge.cpp
 * @brief Pure C++17 VEsNA-ProC++ C ABI bridge for the 6-agent BDI Café simulation in LÖVE2D (LuaJIT FFI).
 *        Agents: 1 Chef (chef), 2 Waiters (waiter_1, waiter_2), 3 Customers (alice, marco, clara).
 *        Physical actions (move_to, cook_dish, pickup, serve_table, eat) pause the BDI Intention until
 *        LÖVE2D finishes the animation and calls vesna_complete_action(agent_name) — just like BDIActionHandle!
 */

#include <chrono>
#include <cstring>
#include <deque>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "CPP_LIB/bdi_core.hpp"
#include "generated/generated_agent_plans.cpp"

namespace {

struct EmittedAction {
    std::string agent;
    std::string action;
    std::string arg;
};

std::unordered_map<std::string, std::unique_ptr<bdi::Agent>> g_agents;
std::unordered_map<std::string, std::deque<bdi::Intention*>> g_pending;
std::vector<std::string> g_order = {"chef", "waiter_1", "waiter_2", "alice", "marco", "clara"};
std::deque<EmittedAction> g_queue;

bool is_instant_action(const std::string& action) {
    return action == "say";
}

void attach_cb(bdi::Agent* a, const std::string& name) {
    a->setEnvActionCallback([name](const std::string& action,
                                   const std::vector<bdi::Term>& args,
                                   bdi::Intention* intention) {
        std::string arg_str;
        if (!args.empty()) {
            arg_str = args[0].to_string();
            if (arg_str.size() >= 2 && arg_str.front() == '"' && arg_str.back() == '"') {
                arg_str = arg_str.substr(1, arg_str.size() - 2);
            }
        }
        g_queue.push_back({name, action, arg_str});
        if (intention) {
            if (is_instant_action(action)) {
                intention->set_action_completed(true);
                intention->set_action_failed(false);
            } else {
                // Pause this BDI intention until LÖVE2D finishes animating the physical action!
                intention->set_action_completed(false);
                intention->set_action_failed(false);
                g_pending[name].push_back(intention);
            }
        }
    });
}

void add_self_belief(bdi::Agent* a, const std::string& functor, const std::vector<bdi::Term>& args = {}) {
    a->getBeliefBase().add(
        functor,
        args,
        { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }
    );
}

void register_chef_plans(bdi::Agent* a) {
    a->registerPlan(new Plan_Static_chef_0());
    a->registerPlan(new Plan_Static_chef_1());
    a->registerPlan(new Plan_Static_chef_2());
    a->registerPlan(new Plan_Static_chef_3());
}

void register_waiter_plans(bdi::Agent* a) {
    a->registerPlan(new Plan_Static_waiter_0());
    a->registerPlan(new Plan_Static_waiter_1());
    a->registerPlan(new Plan_Static_waiter_2());
    a->registerPlan(new Plan_Static_waiter_3());
    a->registerPlan(new Plan_Static_waiter_4());
    a->registerPlan(new Plan_Static_waiter_5());
}

void register_customer_plans(bdi::Agent* a) {
    a->registerPlan(new Plan_Static_customer_0());
    a->registerPlan(new Plan_Static_customer_1());
    a->registerPlan(new Plan_Static_customer_2());
    a->registerPlan(new Plan_Static_customer_3());
}

} // namespace

extern "C" {

void vesna_shutdown() {
    g_queue.clear();
    g_pending.clear();
    g_agents.clear();
}

void vesna_init() {
    vesna_shutdown();

    // 1. Chef
    {
        auto a = std::make_unique<bdi::Agent>("chef");
        register_chef_plans(a.get());
        add_self_belief(a.get(), "role", { bdi::Term("chef") });
        attach_cb(a.get(), "chef");
        a->postEvent(bdi::Event("+!", "start", {}));
        g_agents["chef"] = std::move(a);
    }

    // 2. Waiter 1 (handles Table 1 & Table 3)
    {
        auto a = std::make_unique<bdi::Agent>("waiter_1");
        register_waiter_plans(a.get());
        add_self_belief(a.get(), "role", { bdi::Term("waiter") });
        add_self_belief(a.get(), "my_home", { bdi::Term("counter_1") });
        attach_cb(a.get(), "waiter_1");
        a->postEvent(bdi::Event("+!", "start", {}));
        g_agents["waiter_1"] = std::move(a);
    }

    // 3. Waiter 2 (handles Table 2)
    {
        auto a = std::make_unique<bdi::Agent>("waiter_2");
        register_waiter_plans(a.get());
        add_self_belief(a.get(), "role", { bdi::Term("waiter") });
        add_self_belief(a.get(), "my_home", { bdi::Term("counter_2") });
        attach_cb(a.get(), "waiter_2");
        a->postEvent(bdi::Event("+!", "start", {}));
        g_agents["waiter_2"] = std::move(a);
    }

    // 4. Customer Alice (Table 1 -> espresso -> waiter_1)
    {
        auto a = std::make_unique<bdi::Agent>("alice");
        register_customer_plans(a.get());
        add_self_belief(a.get(), "role", { bdi::Term("customer") });
        add_self_belief(a.get(), "my_table", { bdi::Term("table_1") });
        add_self_belief(a.get(), "my_waiter", { bdi::Term("waiter_1") });
        add_self_belief(a.get(), "my_order", { bdi::Term("espresso") });
        attach_cb(a.get(), "alice");
        a->postEvent(bdi::Event("+!", "start", {}));
        g_agents["alice"] = std::move(a);
    }

    // 5. Customer Marco (Table 2 -> cappuccino -> waiter_2)
    {
        auto a = std::make_unique<bdi::Agent>("marco");
        register_customer_plans(a.get());
        add_self_belief(a.get(), "role", { bdi::Term("customer") });
        add_self_belief(a.get(), "my_table", { bdi::Term("table_2") });
        add_self_belief(a.get(), "my_waiter", { bdi::Term("waiter_2") });
        add_self_belief(a.get(), "my_order", { bdi::Term("cappuccino") });
        attach_cb(a.get(), "marco");
        a->postEvent(bdi::Event("+!", "start", {}));
        g_agents["marco"] = std::move(a);
    }

    // 6. Customer Clara (Table 3 -> croissant -> waiter_1)
    {
        auto a = std::make_unique<bdi::Agent>("clara");
        register_customer_plans(a.get());
        add_self_belief(a.get(), "role", { bdi::Term("customer") });
        add_self_belief(a.get(), "my_table", { bdi::Term("table_3") });
        add_self_belief(a.get(), "my_waiter", { bdi::Term("waiter_1") });
        add_self_belief(a.get(), "my_order", { bdi::Term("croissant") });
        attach_cb(a.get(), "clara");
        a->postEvent(bdi::Event("+!", "start", {}));
        g_agents["clara"] = std::move(a);
    }
}

double vesna_step_all(int cycles) {
    auto t0 = std::chrono::high_resolution_clock::now();
    for (int c = 0; c < cycles; ++c) {
        for (const auto& name : g_order) {
            auto it = g_agents.find(name);
            if (it != g_agents.end() && it->second) {
                it->second->reasoningCycle();
            }
        }
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::micro>(t1 - t0).count();
}

void vesna_complete_action(const char* agent_name) {
    if (!agent_name) return;
    auto it = g_pending.find(agent_name);
    if (it != g_pending.end() && !it->second.empty()) {
        bdi::Intention* intent = it->second.front();
        it->second.pop_front();
        if (intent) {
            intent->set_action_completed(true);
            intent->set_action_failed(false);
        }
    }
}

void vesna_post_goal(const char* agent_name, const char* goal) {
    if (!agent_name || !goal) return;
    auto it = g_agents.find(agent_name);
    if (it != g_agents.end() && it->second) {
        it->second->postEvent(bdi::Event("+!", goal, {}));
    }
}

int vesna_poll_action(char* out_agent, char* out_action, char* out_arg, int buf_size) {
    if (g_queue.empty() || buf_size <= 1) return 0;
    EmittedAction act = std::move(g_queue.front());
    g_queue.pop_front();
    std::snprintf(out_agent, buf_size, "%s", act.agent.c_str());
    std::snprintf(out_action, buf_size, "%s", act.action.c_str());
    std::snprintf(out_arg, buf_size, "%s", act.arg.c_str());
    return 1;
}

} // extern "C"
