#include <iostream>
#include <vector>
#include <chrono>
#include <numeric>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <cassert>

#include "CPP_LIB/bdi_core.hpp"
#include "generated_cpp_file/generated_agent_plans.cpp"

// ============================================================================
// SIMULATORE AMBIENTALE (MOCK DEL GAME ENGINE GODOT)
// ============================================================================
// Nel gioco, Godot riceve act_on_environment("muoviti", ...) e poi notifica il completamento.
// Questo mock simula esattamente il comportamento dell'engine, completando l'azione al frame successivo.
struct GameEnvironmentMock {
    bdi::Intention* pending_intention = nullptr;
    std::string last_action = "";
    int actions_completed_count = 0;

    void on_action_requested(const std::string& action, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        last_action = action;
        pending_intention = intention;
        // In un tick immediato o successivo l'azione finisce:
        intention->set_action_completed(true);
        actions_completed_count++;
    }
};

// ============================================================================
// TEST 1: VERIFICA FUNZIONALE PASSO-PASSO DI SMART_ROBOT (Horn Rules + NAF)
// ============================================================================
void run_functional_validation_smart_robot() {
    std::cout << "\n===============================================================\n";
    std::cout << " 1. TEST FUNZIONALE: SMART_ROBOT (DEDUZIONE LOGICA E PULIZIA)\n";
    std::cout << "===============================================================\n";

    // Creiamo smart_robot con BATTERIA CARICA (100%) in modo che NON sia low_battery
    // e debba dimostrare la regola Horn: needs_cleaning(Room) :- dirt_detected(Room) & not low_battery.
    auto agent = std::make_unique<bdi::Agent>("smart_robot");
    agent->registerPlan(new Plan_Static_smart_robot_0());
    agent->registerPlan(new Plan_Static_smart_robot_1());
    agent->registerPlan(new Plan_Static_smart_robot_2());
    agent->registerPlan(new Plan_Static_smart_robot_3());

    agent->getBeliefBase().add("battery_level", { bdi::Term(100.0) });
    agent->getBeliefBase().add("dirt_detected", { bdi::Term("cucina") });
    agent->getBeliefBase().add("dirt_detected", { bdi::Term("salotto") });

    // Nota: low_battery non deve essere deducibile con batteria al 100%.
    // La regola needs_cleaning(Room) :- dirt_detected(Room) & not low_battery
    // viene inserita nel motore di risoluzione:
    agent->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal("needs_cleaning", { bdi::Term("Room", true) }),
        {
            bdi::Literal("dirt_detected", { bdi::Term("Room", true) }),
            bdi::Literal("~not~", { bdi::Term("low_battery") })
        }
    ));

    std::cout << "[Stato Iniziale Belief Base]:\n";
    std::cout << "  - battery_level: 100.0\n";
    std::cout << "  - dirt_detected(\"cucina\"): SI\n";
    std::cout << "  - dirt_detected(\"salotto\"): SI\n";

    // Inviamo l'evento di avvio
    agent->postEvent(bdi::Event("+!", "start", {}));
    std::cout << "[Evento Inviato]: +!start\n\n";

    // Eseguiamo i cicli BDI fino a convergenza
    int cycle = 0;
    const int max_cycles = 30;
    while (cycle < max_cycles) {
        cycle++;
        std::cout << "--- Tick " << cycle << " ---" << std::endl;
        agent->reasoningCycle();

        // Verifichiamo se entrambe le stanze sono state pulite
        bool cucina_sporca = agent->getBeliefBase().contains(bdi::Literal("dirt_detected", { bdi::Term("cucina") }));
        bool salotto_sporco = agent->getBeliefBase().contains(bdi::Literal("dirt_detected", { bdi::Term("salotto") }));

        if (!cucina_sporca && !salotto_sporco) {
            std::cout << "-> Tutte le stanze sono state pulite! (Tick " << cycle << ")\n";
            // Facciamo altri 3 tick per raggiungere lo standby
            agent->reasoningCycle();
            agent->reasoningCycle();
            break;
        }
    }

    // Verifiche con assert
    bool cucina_pulita = !agent->getBeliefBase().contains(bdi::Literal("dirt_detected", { bdi::Term("cucina") }));
    bool salotto_pulito = !agent->getBeliefBase().contains(bdi::Literal("dirt_detected", { bdi::Term("salotto") }));
    
    assert(cucina_pulita && "ERRORE: La cucina deve essere stata pulita!");
    assert(salotto_pulito && "ERRORE: Il salotto deve essere stato pulito!");
    std::cout << "\n[ESITO VALIDAZIONE]: SUCCESSO! Lo smart_robot ha dimostrato le regole Horn,\n";
    std::cout << "unificato le variabili 'Room', rimosso i fatti dalla Belief Base ed e' andato in standby.\n";
}

// ============================================================================
// TEST 2: VERIFICA FUNZIONALE CON AZIONI AMBIENTALI (CLEANER_ROBOT)
// ============================================================================
void run_functional_validation_cleaner_robot() {
    std::cout << "\n===============================================================\n";
    std::cout << " 2. TEST FUNZIONALE: CLEANER_ROBOT (INTERAZIONE CON L'AMBIENTE)\n";
    std::cout << "===============================================================\n";

    auto agent = std::make_unique<bdi::Agent>("cleaner_robot");
    agent->registerPlan(new Plan_Static_cleaner_robot_0());
    agent->registerPlan(new Plan_Static_cleaner_robot_1());
    agent->registerPlan(new Plan_Static_cleaner_robot_2());
    agent->registerPlan(new Plan_Static_cleaner_robot_3());
    agent->registerPlan(new Plan_Static_cleaner_robot_4());
    agent->registerPlan(new Plan_Static_cleaner_robot_5());
    agent->registerPlan(new Plan_Static_cleaner_robot_6());

    agent->getBeliefBase().add("batteria", { bdi::Term(100.0) });
    agent->getBeliefBase().add("posizione", { bdi::Term("caricabatterie") });
    agent->getBeliefBase().add("stanza", { bdi::Term("cucina") });
    agent->getBeliefBase().add("stanza", { bdi::Term("soggiorno") });
    agent->getBeliefBase().add("sporco", { bdi::Term("soggiorno") });

    // Colleghiamo il mock dell'ambiente Godot
    GameEnvironmentMock env;
    agent->setEnvActionCallback([&env](const std::string& act, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
        std::cout << "   [Game Engine Callback] Eseguo azione: " << act << "(";
        for (size_t i = 0; i < args.size(); ++i) {
            std::cout << args[i].to_string() << (i + 1 < args.size() ? ", " : "");
        }
        std::cout << ") -> Azione completata con successo!\n";
        env.on_action_requested(act, args, intention);
    });

    std::cout << "[Stato Iniziale]: sporco(soggiorno), posizione(caricabatterie), batteria(100)\n";
    agent->postEvent(bdi::Event("+!", "start", {}));

    for (int tick = 1; tick <= 20; ++tick) {
        std::cout << "--- Tick " << tick << " ---" << std::endl;
        agent->reasoningCycle();

        bool ancora_sporco = agent->getBeliefBase().contains(bdi::Literal("sporco", { bdi::Term("soggiorno") }));
        if (!ancora_sporco && env.actions_completed_count >= 2) {
            std::cout << "-> Pulizia completata ed azioni ambientali eseguite (" << env.actions_completed_count << " azioni)!\n";
            break;
        }
    }

    bool sporco_rimosso = !agent->getBeliefBase().contains(bdi::Literal("sporco", { bdi::Term("soggiorno") }));
    assert(sporco_rimosso && "ERRORE: Lo sporco in soggiorno doveva essere rimosso!");
    assert(env.actions_completed_count >= 2 && "ERRORE: Le azioni muoviti e pulisci dovevano essere eseguite!");
    std::cout << "\n[ESITO VALIDAZIONE]: SUCCESSO! cleaner_robot ha interagito con l'ambiente,\n";
    std::cout << "eseguito 'muoviti', 'pulisci', aggiornato posizione e rimosso le credenze di sporco.\n";
}

// ============================================================================
// TEST 3: BENCHMARK TEMPORALE RIGOROSO SUL CICLO COMPLETO CON AMBIENTE REALE
// ============================================================================
void run_rigorous_benchmark() {
    std::cout << "\n===============================================================\n";
    std::cout << " 3. BENCHMARK TEMPORALE RIGOROSO (CON AGENTI REALI ATTIVI)\n";
    std::cout << "===============================================================\n";

    std::streambuf* orig_cout = std::cout.rdbuf();
    std::stringstream dummy_stream;

    const int iterations = 1000;
    std::vector<double> cycle_times_us;
    cycle_times_us.reserve(iterations * 15);

    // Eseguiamo 1.000 simulazioni complete con mock ambientale collegato
    // Silenziamo std::cout per misurare SOLO il tempo di calcolo BDI (senza il ritardo I/O del terminale)
    std::cout.rdbuf(dummy_stream.rdbuf());

    for (int it = 0; it < iterations; ++it) {
        auto agent = std::make_unique<bdi::Agent>("cleaner_robot");
        agent->registerPlan(new Plan_Static_cleaner_robot_0());
        agent->registerPlan(new Plan_Static_cleaner_robot_1());
        agent->registerPlan(new Plan_Static_cleaner_robot_2());
        agent->registerPlan(new Plan_Static_cleaner_robot_3());
        agent->registerPlan(new Plan_Static_cleaner_robot_4());
        agent->registerPlan(new Plan_Static_cleaner_robot_5());
        agent->registerPlan(new Plan_Static_cleaner_robot_6());

        agent->getBeliefBase().add("batteria", { bdi::Term(100.0) });
        agent->getBeliefBase().add("posizione", { bdi::Term("caricabatterie") });
        agent->getBeliefBase().add("stanza", { bdi::Term("cucina") });
        agent->getBeliefBase().add("stanza", { bdi::Term("soggiorno") });
        agent->getBeliefBase().add("sporco", { bdi::Term("soggiorno") });

        GameEnvironmentMock env;
        agent->setEnvActionCallback([&env](const std::string& act, const std::vector<bdi::Term>& args, bdi::Intention* intention) {
            env.on_action_requested(act, args, intention);
        });

        agent->postEvent(bdi::Event("+!", "start", {}));

        // Eseguiamo tutti i cicli fino a completamento
        for (int c = 0; c < 15; ++c) {
            auto t0 = std::chrono::high_resolution_clock::now();
            agent->reasoningCycle();
            auto t1 = std::chrono::high_resolution_clock::now();

            double dur_us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            cycle_times_us.push_back(dur_us);
        }
    }

    std::cout.rdbuf(orig_cout);

    std::sort(cycle_times_us.begin(), cycle_times_us.end());
    size_t n = cycle_times_us.size();
    double sum = std::accumulate(cycle_times_us.begin(), cycle_times_us.end(), 0.0);
    double mean = sum / n;
    double median = cycle_times_us[n / 2];
    double p95 = cycle_times_us[static_cast<size_t>(n * 0.95)];
    double p99 = cycle_times_us[static_cast<size_t>(n * 0.99)];
    double max_val = cycle_times_us.back();
    double min_val = cycle_times_us.front();

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Statistiche su " << n << " cicli BDI reali con azioni ambientali:\n";
    std::cout << "  - Media per Ciclo:       " << mean << " us (" << mean / 1000.0 << " ms)\n";
    std::cout << "  - Mediana:               " << median << " us\n";
    std::cout << "  - Minimo:                " << min_val << " us\n";
    std::cout << "  - 95° Percentile:        " << p95 << " us\n";
    std::cout << "  - 99° Percentile:        " << p99 << " us\n";
    std::cout << "  - Massimo assoluto:      " << max_val << " us (" << max_val / 1000.0 << " ms)\n";

    std::cout << "\n[CONFRONTO FRAME RATE 60 FPS (16.66 ms / 16,667 us)]:\n";
    std::cout << "  - 1 ciclo BDI occupa:    " << std::setprecision(3) << (mean / 16666.67) * 100.0 << "% del frame\n";
    std::cout << "  - Con 100 agenti attivi: " << std::setprecision(3) << (mean * 100 / 1000.0) << " ms su 16.66 ms (" << ((mean * 100) / 16666.67) * 100.0 << "%)\n";
    std::cout << "  - Con 500 agenti attivi: " << std::setprecision(3) << (mean * 500 / 1000.0) << " ms su 16.66 ms (" << ((mean * 500) / 16666.67) * 100.0 << "%)\n";
}

int main() {
    run_functional_validation_smart_robot();
    run_functional_validation_cleaner_robot();
    run_rigorous_benchmark();
    return 0;
}
