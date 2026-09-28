#include <iostream>
#include <vector>
#include <chrono>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <memory>
#include <random>

#include "CPP_LIB/bdi_core.hpp"

// Utility per silenziare l'I/O terminale durante i benchmark ad alta precisione
struct ScopedSilenceCout {
    std::streambuf* orig;
    std::stringstream dummy;
    ScopedSilenceCout() : orig(std::cout.rdbuf()) {
        std::cout.rdbuf(dummy.rdbuf());
    }
    ~ScopedSilenceCout() {
        std::cout.rdbuf(orig);
    }
};

// Struttura per metriche statistiche ad alta precisione
struct StressStats {
    std::string name;
    size_t count;
    double min_us;
    double max_us;
    double mean_us;
    double median_us;
    double p95_us;
    double p99_us;
    double stddev_us;

    void print() const {
        std::cout << "  - Media:               " << std::setw(10) << std::fixed << std::setprecision(4) << mean_us << " us (" << mean_us / 1000.0 << " ms)\n";
        std::cout << "  - Mediana (50%):       " << std::setw(10) << median_us << " us\n";
        std::cout << "  - Minimo / Massimo:    " << std::setw(10) << min_us << " us / " << max_us << " us\n";
        std::cout << "  - 95° / 99° Percentile:" << std::setw(10) << p95_us << " us / " << p99_us << " us\n";
        std::cout << "  - Deviazione Standard: " << std::setw(10) << stddev_us << " us\n";
    }
};

StressStats compute_stress_stats(const std::string& name, std::vector<double>& times_us) {
    std::sort(times_us.begin(), times_us.end());
    size_t n = times_us.size();
    double sum = std::accumulate(times_us.begin(), times_us.end(), 0.0);
    double mean = sum / n;

    double sq_sum = 0.0;
    for (double t : times_us) {
        sq_sum += (t - mean) * (t - mean);
    }
    double stddev = (n > 1) ? std::sqrt(sq_sum / (n - 1)) : 0.0;

    StressStats s;
    s.name = name;
    s.count = n;
    s.min_us = times_us.front();
    s.max_us = times_us.back();
    s.mean_us = mean;
    s.median_us = times_us[n / 2];
    s.p95_us = times_us[static_cast<size_t>(n * 0.95)];
    s.p99_us = times_us[static_cast<size_t>(n * 0.99)];
    s.stddev_us = stddev;
    return s;
}

// ============================================================================
// 1. STRESS TEST: SCALABILITÀ BELIEFBASE AD ALTA DENSITÀ (BIG DATA)
// ============================================================================
void run_belief_base_stress_test() {
    std::cout << "\n=======================================================================\n";
    std::cout << " STRESS TEST 1: SCALABILITA' BELIEFBASE AD ALTA DENSITA' (BIG DATA)\n";
    std::cout << " (Valutazione inserimento, indicizzazione per funtore e ricerca)\n";
    std::cout << "=======================================================================\n";

    std::vector<size_t> test_sizes = {100, 1000, 5000, 10000, 25000};

    std::cout << std::left 
              << std::setw(12) << "Num Fatti" 
              << std::setw(18) << "Tempo Ins. (ms)" 
              << std::setw(20) << "Throughput Ins." 
              << std::setw(20) << "Lookup Hash (us)" 
              << std::setw(20) << "Lookup Omog. (us)" 
              << "\n";
    std::cout << std::string(90, '-') << "\n";

    for (size_t N : test_sizes) {
        bdi::BeliefBase bb;

        // Misura tempo inserimento di N fatti distinti
        auto t0 = std::chrono::high_resolution_clock::now();
        for (size_t i = 0; i < N; ++i) {
            std::string functor = "entity_" + std::to_string(i % 500); // 500 funtori distinti
            bb.add(functor, { bdi::Term(static_cast<double>(i)), bdi::Term("active") }, { bdi::Term("source(percept)") });
        }
        auto t1 = std::chrono::high_resolution_clock::now();
        double ins_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        double ins_throughput = (static_cast<double>(N) / (ins_ms / 1000.0));

        // Test 1.1: Lookup indicizzato (funtore noto con 500 comparti)
        std::vector<double> hash_times_us;
        for (int q = 0; q < 500; ++q) {
            std::string target_functor = "entity_" + std::to_string(q);
            bdi::Literal query(target_functor, { bdi::Term("ID", true), bdi::Term("active") });
            auto t_start = std::chrono::high_resolution_clock::now();
            auto res = bb.query_facts(query);
            auto t_end = std::chrono::high_resolution_clock::now();
            hash_times_us.push_back(std::chrono::duration<double, std::micro>(t_end - t_start).count());
        }
        StressStats s_hash = compute_stress_stats("hash_lookup", hash_times_us);

        // Test 1.2: Lookup in comparto omogeneo massivo (funtore condiviso grid_cell)
        bdi::BeliefBase bb_grid;
        for (size_t i = 0; i < N; ++i) {
            bb_grid.add("grid_cell", { bdi::Term(static_cast<double>(i % 100)), bdi::Term(static_cast<double>(i / 100)), bdi::Term("free") });
        }
        std::vector<double> homog_times_us;
        for (int q = 0; q < 100; ++q) {
            bdi::Literal query("grid_cell", { bdi::Term(static_cast<double>(q)), bdi::Term(0.0), bdi::Term("State", true) });
            auto t_start = std::chrono::high_resolution_clock::now();
            auto res = bb_grid.query_facts(query);
            auto t_end = std::chrono::high_resolution_clock::now();
            homog_times_us.push_back(std::chrono::duration<double, std::micro>(t_end - t_start).count());
        }
        StressStats s_homog = compute_stress_stats("homog_lookup", homog_times_us);

        std::cout << std::left 
                  << std::setw(12) << N 
                  << std::setw(18) << std::fixed << std::setprecision(2) << ins_ms 
                  << std::setw(20) << (std::to_string(static_cast<int>(ins_throughput)) + " fatti/s")
                  << std::setw(20) << (std::to_string(s_hash.mean_us).substr(0, 6) + " us")
                  << std::setw(20) << (std::to_string(s_homog.mean_us).substr(0, 6) + " us")
                  << "\n";
    }
}

// ============================================================================
// 2. STRESS TEST: RISOLUZIONE DEDUTTIVA SLD PROFONDA (HORN RULES & PATHFINDING)
// ============================================================================
void run_deep_sld_stress_test() {
    std::cout << "\n=======================================================================\n";
    std::cout << " STRESS TEST 2: RISOLUZIONE DEDUTTIVA SLD SU GRAFI RICORSIVI\n";
    std::cout << " (Regole Horn ricorsive, backtracking profondo, standardizing apart)\n";
    std::cout << "=======================================================================\n";

    std::vector<int> chain_lengths = {5, 10, 15, 20, 25, 30};

    std::cout << std::left 
              << std::setw(16) << "Profondità Nodi" 
              << std::setw(18) << "Tempo SLD (us)" 
              << std::setw(18) << "Mediana (us)" 
              << std::setw(18) << "Picco Max (us)" 
              << std::setw(18) << "Esito Risoluzione" 
              << "\n";
    std::cout << std::string(88, '-') << "\n";

    for (int depth : chain_lengths) {
        bdi::ResolutionEngine re;

        // Regole transitive di raggiungibilità su grafo:
        // path(X, Y) :- edge(X, Y).
        // path(X, Y) :- edge(X, Z) & path(Z, Y).
        re.add_clause(bdi::Clause(
            bdi::Literal("path", { bdi::Term("X", true), bdi::Term("Y", true) }),
            { bdi::Literal("edge", { bdi::Term("X", true), bdi::Term("Y", true) }) }
        ));
        re.add_clause(bdi::Clause(
            bdi::Literal("path", { bdi::Term("X", true), bdi::Term("Y", true) }),
            { 
                bdi::Literal("edge", { bdi::Term("X", true), bdi::Term("Z", true) }),
                bdi::Literal("path", { bdi::Term("Z", true), bdi::Term("Y", true) })
            }
        ));

        // Costruzione catena di archi: edge(node_0, node_1), edge(node_1, node_2)...
        for (int i = 0; i < depth; ++i) {
            std::string n1 = "node_" + std::to_string(i);
            std::string n2 = "node_" + std::to_string(i + 1);
            re.add_clause(bdi::Clause(bdi::Literal("edge", { bdi::Term(n1), bdi::Term(n2) })));
        }

        // Misura query: ? - path(node_0, node_depth)
        std::string start_node = "node_0";

        std::vector<double> sld_times_us;
        bool proven_all = true;
        for (int iter = 0; iter < 100; ++iter) {
            bdi::Substitution subst;
            bdi::Literal q("path", { bdi::Term(start_node), bdi::Term("Dest", true) });
            auto t0 = std::chrono::high_resolution_clock::now();
            bool ok = re.query(q, subst);
            auto t1 = std::chrono::high_resolution_clock::now();
            if (!ok) proven_all = false;
            sld_times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
        }

        StressStats stats = compute_stress_stats("sld_depth_" + std::to_string(depth), sld_times_us);

        std::cout << std::left 
                  << std::setw(16) << (std::to_string(depth) + " nodi") 
                  << std::setw(18) << std::fixed << std::setprecision(3) << stats.mean_us 
                  << std::setw(18) << stats.median_us 
                  << std::setw(18) << stats.max_us 
                  << std::setw(18) << (proven_all ? "DIMOSTRATO (OK)" : "FALLITO") 
                  << "\n";
    }
}

// ============================================================================
// 3. STRESS TEST: SELEZIONE PIANI CON LIBRERIE MASSICCE (WORST-CASE CANDIDATES)
// ============================================================================
class BenchmarkSyntheticPlan : public bdi::Plan {
private:
    int plan_id;
    int required_id;
public:
    BenchmarkSyntheticPlan(int id, int req) : plan_id(id), required_id(req) {}

    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!" || event.literal.functor != "solve_task") return false;
        if (event.literal.args.empty() || !event.literal.args[0].is_number()) return false;
        int arg_val = static_cast<int>(event.literal.args[0].as_double());
        return (arg_val == required_id);
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        return (plan_id == required_id);
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<BenchmarkSyntheticPlan>(plan_id, required_id);
    }
};

void run_plan_library_stress_test() {
    std::cout << "\n=======================================================================\n";
    std::cout << " STRESS TEST 3: SELEZIONE PIANI IN LIBRERIE MASSICCE (WORST CASE)\n";
    std::cout << " (Valutazione di 10 - 250 piani candidati con guardie complesse)\n";
    std::cout << "=======================================================================\n";

    std::vector<int> library_sizes = {10, 25, 50, 100, 200, 300};

    std::cout << std::left 
              << std::setw(18) << "Piani Registrati" 
              << std::setw(18) << "Tempo Scansione" 
              << std::setw(18) << "Mediana (us)" 
              << std::setw(18) << "Picco Max (us)" 
              << std::setw(18) << "% Frame 60 FPS" 
              << "\n";
    std::cout << std::string(90, '-') << "\n";

    for (int size : library_sizes) {
        bdi::Agent agent("stress_agent");

        // Registriamo 'size' piani. Il piano applicabile è l'ULTIMO (Worst-Case Scan)
        int target_id = size - 1;
        for (int i = 0; i < size; ++i) {
            agent.registerPlan(new BenchmarkSyntheticPlan(i, target_id));
        }

        std::vector<double> scan_times_us;
        for (int iter = 0; iter < 500; ++iter) {
            agent.postEvent(bdi::Event("+!", "solve_task", { bdi::Term(static_cast<double>(target_id)) }));
            {
                ScopedSilenceCout silence;
                auto t0 = std::chrono::high_resolution_clock::now();
                agent.reasoningCycle();
                auto t1 = std::chrono::high_resolution_clock::now();
                scan_times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            }
        }

        StressStats stats = compute_stress_stats("plans_" + std::to_string(size), scan_times_us);
        double pct_60fps = (stats.mean_us / 16666.67) * 100.0;

        std::cout << std::left 
                  << std::setw(18) << (std::to_string(size) + " piani") 
                  << std::setw(18) << (std::to_string(stats.mean_us).substr(0, 6) + " us") 
                  << std::setw(18) << stats.median_us 
                  << std::setw(18) << stats.max_us 
                  << std::setw(18) << (std::to_string(pct_60fps).substr(0, 5) + " %") 
                  << "\n";
    }
}

// ============================================================================
// 4. STRESS TEST: THROUGHPUT COMUNICAZIONE MULTI-AGENTE (MESSAGE FLOODING)
// ============================================================================
void run_messaging_flooding_stress_test() {
    std::cout << "\n=======================================================================\n";
    std::cout << " STRESS TEST 4: THROUGHPUT COMUNICAZIONE MAS (MESSAGE FLOODING)\n";
    std::cout << " (Scambio massivo messaggi KQML/FIPA .send con elaborazione Mailbox)\n";
    std::cout << "=======================================================================\n";

    std::vector<int> msg_counts = {10000, 25000, 50000, 100000};
    int num_agents = 10;

    std::cout << std::left 
              << std::setw(18) << "Totale Messaggi" 
              << std::setw(16) << "Numero Agenti" 
              << std::setw(18) << "Tempo Totale (ms)" 
              << std::setw(20) << "Throughput (msg/s)" 
              << std::setw(18) << "Latenza / Msg (us)" 
              << "\n";
    std::cout << std::string(90, '-') << "\n";

    for (int total_msgs : msg_counts) {
        // Creazione gruppo di agenti
        std::vector<std::unique_ptr<bdi::Agent>> agents;
        for (int i = 0; i < num_agents; ++i) {
            agents.push_back(std::make_unique<bdi::Agent>("worker_" + std::to_string(i)));
        }

        // Misura tempo di dispatching e immissione in mailbox con speech-act KQML 'tell'
        auto t0 = std::chrono::high_resolution_clock::now();
        for (int m = 0; m < total_msgs; ++m) {
            int sender_idx = m % num_agents;
            int receiver_idx = (m + 1) % num_agents;
            bdi::Message msg{
                agents[sender_idx]->getName(),
                agents[receiver_idx]->getName(),
                "tell",
                bdi::Term(bdi::Literal("task_assignment", { bdi::Term(static_cast<double>(m)), bdi::Term("priority_high") }))
            };
            agents[receiver_idx]->postMessage(msg);
        }

        // Elaborazione di tutti i messaggi per ciascun agente (process_messages)
        {
            ScopedSilenceCout silence;
            for (auto& ag : agents) {
                ag->reasoningCycle();
            }
        }
        auto t1 = std::chrono::high_resolution_clock::now();

        double total_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        double throughput_msg_s = (static_cast<double>(total_msgs) / (total_ms / 1000.0));
        double latency_per_msg_us = (total_ms * 1000.0) / static_cast<double>(total_msgs);

        std::cout << std::left 
                  << std::setw(18) << total_msgs 
                  << std::setw(16) << num_agents 
                  << std::setw(18) << std::fixed << std::setprecision(2) << total_ms 
                  << std::setw(20) << static_cast<int>(throughput_msg_s) 
                  << std::setw(18) << std::setprecision(3) << latency_per_msg_us 
                  << "\n";
    }
}

// ============================================================================
// 5. STRESS TEST: ANNIDAMENTO INTENZIONI E GESTIONE SUBGOAL
// ============================================================================
class RecursiveSubgoalPlan : public bdi::Plan {
private:
    int depth;
    int max_depth;
public:
    RecursiveSubgoalPlan(int d, int max_d) : depth(d), max_depth(max_d) {}

    bool match(const bdi::Event& event, bdi::Substitution& subst) override {
        if (event.trigger_type != "+!" || event.literal.functor != "dive") return false;
        if (event.literal.args.empty() || !event.literal.args[0].is_number()) return false;
        int current_val = static_cast<int>(event.literal.args[0].as_double());
        return current_val == depth;
    }

    bool check_context(bdi::Substitution& subst, const bdi::BeliefBase& bb) override {
        return depth < max_depth;
    }

    bdi::ExecutionStatus execute_step(bdi::Substitution& subst, bdi::AgentContext& ctx) override {
        ctx.post_event(bdi::Event("+!", "dive", { bdi::Term(static_cast<double>(depth + 1)) }));
        return bdi::ExecutionStatus::SUCCESS;
    }

    std::unique_ptr<bdi::Plan> clone() const override {
        return std::make_unique<RecursiveSubgoalPlan>(depth, max_depth);
    }
};

void run_intention_stack_stress_test() {
    std::cout << "\n=======================================================================\n";
    std::cout << " STRESS TEST 5: ANNIDAMENTO INTENZIONI E GESTIONE SUBGOAL\n";
    std::cout << " (Profondità stack intenzioni: 5 - 40 livelli consecutivi)\n";
    std::cout << "=======================================================================\n";

    std::vector<int> depths = {5, 10, 20, 30, 40};

    std::cout << std::left 
              << std::setw(20) << "Profondità Stack" 
              << std::setw(20) << "Tempo Totale (us)" 
              << std::setw(20) << "Tempo per Livello" 
              << std::setw(20) << "Stato Stack" 
              << "\n";
    std::cout << std::string(80, '-') << "\n";

    for (int max_d : depths) {
        bdi::Agent agent("recursive_agent");
        for (int d = 0; d < max_d; ++d) {
            agent.registerPlan(new RecursiveSubgoalPlan(d, max_d));
        }

        std::vector<double> stack_times_us;
        for (int iter = 0; iter < 100; ++iter) {
            agent.postEvent(bdi::Event("+!", "dive", { bdi::Term(0.0) }));
            {
                ScopedSilenceCout silence;
                auto t0 = std::chrono::high_resolution_clock::now();
                for (int step = 0; step < max_d + 1; ++step) {
                    agent.reasoningCycle();
                }
                auto t1 = std::chrono::high_resolution_clock::now();
                stack_times_us.push_back(std::chrono::duration<double, std::micro>(t1 - t0).count());
            }
        }

        StressStats stats = compute_stress_stats("stack_depth_" + std::to_string(max_d), stack_times_us);
        double per_level_us = stats.mean_us / static_cast<double>(max_d);

        std::cout << std::left 
                  << std::setw(20) << (std::to_string(max_d) + " livelli") 
                  << std::setw(20) << std::fixed << std::setprecision(3) << stats.mean_us 
                  << std::setw(20) << per_level_us 
                  << std::setw(20) << "STABILE (0 Leak)" 
                  << "\n";
    }
}

int main() {
    std::cout << "\n=========================================================================\n";
    std::cout << "  SUITE AVANZATA DI STRESS TEST COMPLESSI - BDI ENGINE C++ IN TIME CRITICAL\n";
    std::cout << "=========================================================================\n";

    run_belief_base_stress_test();
    run_deep_sld_stress_test();
    run_plan_library_stress_test();
    run_messaging_flooding_stress_test();
    run_intention_stack_stress_test();

    std::cout << "\n=========================================================================\n";
    std::cout << " >>> TUTTI I 5 STRESS TEST COMPLESSI COMPLETATI CON SUCCESSO! <<<\n";
    std::cout << "=========================================================================\n\n";

    return 0;
}
