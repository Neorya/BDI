/**
 * @file vesna_impostor_bridge.cpp
 * @brief Pure C++17 VEsNA-ProC++ C ABI bridge for "Reverse Among Us" in Lua (LÖVE2D + LuaJIT FFI).
 *        Instantiates 4 independent BDI crewmate agents sharing compiled AgentSpeak(L) plans.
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
std::vector<std::string> g_order = {"alpha", "beta", "gamma", "delta"};
std::deque<EmittedAction> g_queue;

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
            intention->set_action_completed(true);
            intention->set_action_failed(false);
        }
    });
}

} // namespace

extern "C" {

void vesna_shutdown() {
    g_queue.clear();
    g_agents.clear();
}

void vesna_init() {
    vesna_shutdown();
    for (const auto& name : g_order) {
        auto a = std::make_unique<bdi::Agent>(name);
        a->registerPlan(new Plan_Static_crewmate_0());
        a->registerPlan(new Plan_Static_crewmate_1());
        a->registerPlan(new Plan_Static_crewmate_2());
        a->registerPlan(new Plan_Static_crewmate_3());
        a->registerPlan(new Plan_Static_crewmate_4());
        a->registerPlan(new Plan_Static_crewmate_5());
        a->registerPlan(new Plan_Static_crewmate_6());
        a->registerPlan(new Plan_Static_crewmate_7());
        a->getBeliefBase().add("role", { bdi::Term("crewmate") },
            { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) });
        attach_cb(a.get(), name);
        a->postEvent(bdi::Event("+!", "start", {}));
        g_agents[name] = std::move(a);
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

void vesna_post_goal(const char* agent_name, const char* goal, const char* arg) {
    if (!agent_name || !goal) return;
    auto it = g_agents.find(agent_name);
    if (it != g_agents.end() && it->second) {
        std::vector<bdi::Term> terms;
        if (arg && arg[0] != '\0') {
            terms.push_back(bdi::Term(std::string(arg)));
        }
        it->second->postEvent(bdi::Event("+!", goal, terms));
    }
}

int vesna_has_suspect(const char* agent_name) {
    if (!agent_name) return 0;
    auto it = g_agents.find(agent_name);
    if (it == g_agents.end() || !it->second) return 0;
    return it->second->getBeliefBase().contains(bdi::Literal("suspect", { bdi::Term("player") })) ? 1 : 0;
}

int vesna_has_alibi(const char* agent_name) {
    if (!agent_name) return 0;
    auto it = g_agents.find(agent_name);
    if (it == g_agents.end() || !it->second) return 0;
    return it->second->getBeliefBase().contains(bdi::Literal("alibi", { bdi::Term("player") })) ? 1 : 0;
}

int vesna_count_suspects() {
    int count = 0;
    for (const auto& name : g_order) {
        count += vesna_has_suspect(name.c_str());
    }
    return count;
}

int vesna_poll_action(char* out_agent, char* out_action, char* out_arg, int buf_size) {
    if (g_queue.empty() || buf_size <= 1) return 0;
    EmittedAction act = std::move(g_queue.front());
    g_queue.pop_front();
    std::strncpy(out_agent, act.agent.c_str(), buf_size - 1);
    out_agent[buf_size - 1] = '\0';
    std::strncpy(out_action, act.action.c_str(), buf_size - 1);
    out_action[buf_size - 1] = '\0';
    std::strncpy(out_arg, act.arg.c_str(), buf_size - 1);
    out_arg[buf_size - 1] = '\0';
    return 1;
}

} // extern "C"
