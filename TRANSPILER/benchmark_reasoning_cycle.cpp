#include <iostream>
#include <vector>
#include <chrono>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "CPP_LIB/bdi_core.hpp"
#include "generated_cpp_file/generated_agent_plans.cpp"

// Struttura per raccogliere statistiche temporali
struct BenchmarkStats {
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
        std::cout << "\n=======================================================\n";
        std::cout << " BENCHMARK: " << name << "\n";
        std::cout << " (Campioni: " << count << " cicli)\n";
        std::cout << "=======================================================\n";
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "  - Media:               " << std::setw(10) << mean_us << " us (" << mean_us / 1000.0 << " ms)\n";
        std::cout << "  - Mediana (50%):       " << std::setw(10) << median_us << " us\n";
        std::cout << "  - Minimo:              " << std::setw(10) << min_us << " us\n";
        std::cout << "  - Massimo (Peak):      " << std::setw(10) << max_us << " us (" << max_us / 1000.0 << " ms)\n";
        std::cout << "  - 95° Percentile:      " << std::setw(10) << p95_us << " us\n";
        std::cout << "  - 99° Percentile:      " << std::setw(10) << p99_us << " us\n";
        std::cout << "  - Deviazione Standard: " << std::setw(10) << stddev_us << " us\n";
        
        // Confronto con Frame Budget 60 FPS (16.66 ms) e 120 FPS (8.33 ms)
        double pct_60fps = (mean_us / 16666.67) * 100.0;
        double pct_120fps = (mean_us / 8333.33) * 100.0;
        double pct_ai_budget = (mean_us / 1500.0) * 100.0; // 1.5ms budget consigliato per l'AI
        
        std::cout << "  [FRAME RATE ANALYSIS]\n";
        std::cout << "    * Impatto su Frame a 60 FPS (16.6 ms): " << std::setprecision(3) << pct_60fps << " %\n";
        std::cout << "    * Impatto su Frame a 120 FPS (8.3 ms): " << std::setprecision(3) << pct_120fps << " %\n";
        std::cout << "    * Impatto su Budget AI (1.5 ms):        " << std::setprecision(3) << pct_ai_budget << " %\n";
    }
};

BenchmarkStats compute_stats(const std::string& name, std::vector<double>& times_us) {
    std::sort(times_us.begin(), times_us.end());
    size_t n = times_us.size();
    double sum = std::accumulate(times_us.begin(), times_us.end(), 0.0);
    double mean = sum / n;

    double sq_sum = 0.0;
    for (double t : times_us) {
        sq_sum += (t - mean) * (t - mean);
    }
    double stddev = std::sqrt(sq_sum / n);

    BenchmarkStats s;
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

// Mock dell'ambiente di gioco (Godot Engine)
// Simula il completamento delle azioni ambientali (es. muoviti, pulisci)
struct GameEnvironmentMock {
    void on_action(const std::string& act, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        if (intention) {
            intention->set_action_completed(true);
        }
    }
};

static GameEnvironmentMock g_env_mock;

// Funzione di utilità per creare cleaner_robot configurato
std::unique_ptr<bdi::Agent> create_cleaner_robot() {
    auto a = std::make_unique<bdi::Agent>("cleaner_robot");
    a->registerPlan(new Plan_Static_cleaner_robot_0());
    a->registerPlan(new Plan_Static_cleaner_robot_1());
    a->registerPlan(new Plan_Static_cleaner_robot_2());
    a->registerPlan(new Plan_Static_cleaner_robot_3());
    a->registerPlan(new Plan_Static_cleaner_robot_4());
    a->registerPlan(new Plan_Static_cleaner_robot_5());
    a->registerPlan(new Plan_Static_cleaner_robot_6());

    a->getBeliefBase().add("batteria", { bdi::Term(100.0) });
    a->getBeliefBase().add("posizione", { bdi::Term("caricabatterie") });
    a->getBeliefBase().add("stanza", { bdi::Term("cucina") });
    a->getBeliefBase().add("stanza", { bdi::Term("soggiorno") });
    a->getBeliefBase().add("sporco", { bdi::Term("soggiorno") });

    // Collega la callback ambientale reale:
    a->setEnvActionCallback([](const std::string& act, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        g_env_mock.on_action(act, args, intention);
    });

    return a;
}

// Funzione di utilità per creare smart_robot con regole Horn
std::unique_ptr<bdi::Agent> create_smart_robot() {
    auto a = std::make_unique<bdi::Agent>("smart_robot");
    a->registerPlan(new Plan_Static_smart_robot_0());
    a->registerPlan(new Plan_Static_smart_robot_1());
    a->registerPlan(new Plan_Static_smart_robot_2());
    a->registerPlan(new Plan_Static_smart_robot_3());

    a->getBeliefBase().add("battery_level", { bdi::Term(15.0) });
    a->getBeliefBase().add("dirt_detected", { bdi::Term("cucina") });
    a->getBeliefBase().add("dirt_detected", { bdi::Term("salotto") });

    a->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal("low_battery", {}),
        { bdi::Literal("battery_level", { bdi::Term("B", true) }) }
    ));
    a->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal("needs_cleaning", { bdi::Term("Room", true) }),
        {
            bdi::Literal("dirt_detected", { bdi::Term("Room", true) }),
            bdi::Literal("~not~", { bdi::Term("low_battery") })
        }
    ));
    return a;
}

int main() {
    // Reindirizziamo cout su uno stringstream per isolare la misurazione CPU
    // evitando che la syscall di I/O su console falsi i benchmark del reasoning loop.
    std::streambuf* orig_cout = std::cout.rdbuf();
    std::stringstream dummy_stream;

    std::cout << "===============================================================\n";
    std::cout << "   BENCHMARK SCIENTIFICO: TEMPI DI RAGIONAMENTO BDI (VESNAPRO) \n";
    std::cout << "   Verifica di adeguatezza per Game Loop a 60 FPS e 120 FPS     \n";
    std::cout << "===============================================================\n";

    // -------------------------------------------------------------
    // TEST 1: Ciclo a vuoto (Idle Tick)
    // Nessun evento, nessuna intenzione: controllo code mailbox/eventi.
    // -------------------------------------------------------------
    {
        auto agent = create_cleaner_robot();
        const int iterations = 100000;
        std::vector<double> times_us;
        times_us.reserve(iterations);

        std::cout.rdbuf(dummy_stream.rdbuf());
        for (int i = 0; i < iterations; ++i) {
            auto t0 = std::chrono::high_resolution_clock::now();
            agent->reasoningCycle();
            auto t1 = std::chrono::high_resolution_clock::now();
            double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            times_us.push_back(dur_us);
        }
        std::cout.rdbuf(orig_cout);

        auto stats = compute_stats("1. Ciclo a Vuoto (Idle Tick / Zero Carico)", times_us);
        stats.print();
    }

    // -------------------------------------------------------------
    // TEST 2: Ciclo con Ricezione Evento e Plan Trigger Matching
    // Evento "+!ispeziona", unificazione con PlanLibrary e context check.
    // -------------------------------------------------------------
    {
        const int iterations = 10000;
        std::vector<double> times_us;
        times_us.reserve(iterations);

        std::cout.rdbuf(dummy_stream.rdbuf());
        for (int i = 0; i < iterations; ++i) {
            auto agent = create_cleaner_robot();
            agent->postEvent(bdi::Event("+!", "ispeziona", {}));

            auto t0 = std::chrono::high_resolution_clock::now();
            agent->reasoningCycle(); // Esegue matching, unificazione contesto e creazione intenzione
            auto t1 = std::chrono::high_resolution_clock::now();

            double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            times_us.push_back(dur_us);
        }
        std::cout.rdbuf(orig_cout);

        auto stats = compute_stats("2. Plan Trigger Matching + Unificazione + Context Check", times_us);
        stats.print();
    }

    // -------------------------------------------------------------
    // TEST 3: Esecuzione di Step di Piano con Aggiornamento Credenze
    // -------------------------------------------------------------
    {
        const int iterations = 10000;
        std::vector<double> times_us;
        times_us.reserve(iterations);

        std::cout.rdbuf(dummy_stream.rdbuf());
        for (int i = 0; i < iterations; ++i) {
            auto agent = create_cleaner_robot();
            agent->postEvent(bdi::Event("+!", "pulisci_se_sporco", {}));
            agent->reasoningCycle(); // Ciclo 1: trigger matching e creazione intenzione

            // Misuriamo il Ciclo 2: esecuzione effettiva dello step del piano
            auto t0 = std::chrono::high_resolution_clock::now();
            agent->reasoningCycle();
            auto t1 = std::chrono::high_resolution_clock::now();

            double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            times_us.push_back(dur_us);
        }
        std::cout.rdbuf(orig_cout);

        auto stats = compute_stats("3. Esecuzione Step di Piano (run_step + Belief Mutation)", times_us);
        stats.print();
    }

    // -------------------------------------------------------------
    // TEST 4: Risoluzione SLD con Regole di Horn e Negation as Failure (smart_robot)
    // -------------------------------------------------------------
    {
        const int iterations = 10000;
        std::vector<double> times_us;
        times_us.reserve(iterations);

        std::cout.rdbuf(dummy_stream.rdbuf());
        for (int i = 0; i < iterations; ++i) {
            auto agent = create_smart_robot();
            agent->postEvent(bdi::Event("+!", "clean_rooms", {}));

            auto t0 = std::chrono::high_resolution_clock::now();
            agent->reasoningCycle(); // Valuta context con risoluzione SLD e regole
            auto t1 = std::chrono::high_resolution_clock::now();

            double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            times_us.push_back(dur_us);
        }
        std::cout.rdbuf(orig_cout);

        auto stats = compute_stats("4. Risoluzione Deduttiva SLD (Horn Rules + NAF)", times_us);
        stats.print();
    }

    // -------------------------------------------------------------
    // TEST 5: Ciclo di Vita Completo di un Agente (Tutti i cicli dall'inizio alla fine)
    // -------------------------------------------------------------
    {
        const int agent_runs = 1000;
        std::vector<double> all_cycles_us;
        all_cycles_us.reserve(agent_runs * 30);

        std::cout.rdbuf(dummy_stream.rdbuf());
        for (int r = 0; r < agent_runs; ++r) {
            auto agent = create_cleaner_robot();
            agent->postEvent(bdi::Event("+!", "start", {}));

            for (int c = 0; c < 30; ++c) {
                auto t0 = std::chrono::high_resolution_clock::now();
                agent->reasoningCycle();
                auto t1 = std::chrono::high_resolution_clock::now();
                double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
                all_cycles_us.push_back(dur_us);
            }
        }
        std::cout.rdbuf(orig_cout);

        auto stats = compute_stats("5. Simulazione Completa Agente (Tutti i cicli misti)", all_cycles_us);
        stats.print();
    }

    // -------------------------------------------------------------
    // TEST 6: Scalabilità Multi-Agente per Frame (1, 10, 50, 100, 200, 500 Agenti)
    // -------------------------------------------------------------
    std::cout << "\n=======================================================\n";
    std::cout << " 6. SCALABILITÀ MULTI-AGENTE NELLO STESSO FRAME TICK\n";
    std::cout << " (Verifica quanti agenti possono girare in un frame)\n";
    std::cout << "=======================================================\n";
    std::cout << std::left << std::setw(15) << "Num Agenti"
              << std::setw(20) << "Tempo Frame (us)"
              << std::setw(20) << "Tempo Frame (ms)"
              << std::setw(20) << "% su 16.6ms (60 FPS)"
              << std::setw(20) << "Entro Frame Budget?" << "\n";
    std::cout << "---------------------------------------------------------------------------------------\n";

    std::vector<int> agent_counts = {1, 5, 10, 25, 50, 100, 200, 500, 1000};
    const int frame_repetitions = 200;

    std::cout.rdbuf(dummy_stream.rdbuf());
    for (int count : agent_counts) {
        std::vector<double> frame_times_us;
        frame_times_us.reserve(frame_repetitions);

        for (int rep = 0; rep < frame_repetitions; ++rep) {
            // Creiamo count agenti
            std::vector<std::unique_ptr<bdi::Agent>> squad;
            squad.reserve(count);
            for (int i = 0; i < count; ++i) {
                auto a = (i % 2 == 0) ? create_cleaner_robot() : create_smart_robot();
                if (rep == 0) {
                    a->postEvent(bdi::Event("+!", "start", {}));
                } else if (rep % 2 == 0) {
                    a->postEvent(bdi::Event("+!", "ispeziona", {}));
                }
                squad.push_back(std::move(a));
            }

            // Misuriamo il tempo per eseguire il reasoning cycle di TUTTI gli agenti
            auto t0 = std::chrono::high_resolution_clock::now();
            for (auto& a : squad) {
                a->reasoningCycle();
            }
            auto t1 = std::chrono::high_resolution_clock::now();
            double frame_dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            frame_times_us.push_back(frame_dur_us);
        }

        double avg_frame_us = std::accumulate(frame_times_us.begin(), frame_times_us.end(), 0.0) / frame_times_us.size();
        double avg_frame_ms = avg_frame_us / 1000.0;
        double pct_60fps = (avg_frame_us / 16666.67) * 100.0;
        bool ok = avg_frame_ms <= 1.5; // Sta nel budget di 1.5ms per l'AI

        std::cout.rdbuf(orig_cout);
        std::cout << std::left << std::setw(15) << count
                  << std::fixed << std::setprecision(2)
                  << std::setw(20) << avg_frame_us
                  << std::setw(20) << avg_frame_ms
                  << std::setw(20) << pct_60fps
                  << (ok ? "SI (Ottimo)" : (avg_frame_ms <= 16.6 ? "SI (Carico elevato)" : "NO (Supera Frame)")) << "\n";
        std::cout.rdbuf(dummy_stream.rdbuf());
    }
    std::cout.rdbuf(orig_cout);

    std::cout << "\n=======================================================\n";
    std::cout << " CONCLUSIONE DEL BENCHMARK COMPLETATA CON SUCCESSO.\n";
    std::cout << "=======================================================\n";

    return 0;
}
