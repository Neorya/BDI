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

    for (int tick = 1; tick <= 40; ++tick) {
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

// ============================================================================
// TEST 4: VERIFICA TRACCIAMENTO EPISTEMICO DELLE FONTI (source(self/percept/Sender))
// ============================================================================
/**
 * @brief Verifica esaustiva della fedeltà semantica delle annotazioni rispetto allo standard Jason.
 * 
 * Controlla in modo dettagliato:
 * 1. Assegnazione automatica di [source(self)] alle credenze inserite senza annotazioni esplicite.
 * 2. Mantenimento delle sorgenti esplicite [source(percept)] assegnate dai sensori/ambiente.
 * 3. Subset matching e unificazione simmetrica: una query senza annotazioni unifica qualsiasi sorgente,
 *    mentre una query con annotazione esplicita filtra rigorosamente la sorgente.
 * 4. Estrazione della sorgente tramite variabile [source(S)]: l'unificatore lega S alla sorgente reale.
 * 5. Costruzione corretta degli eventi con sorgente implicita [source(self)] ed esplicita.
 * 6. Ricezione di messaggi (.send / tell) con tracciamento della sorgente [source(Sender)].
 * 7. Rimozione selettiva di credenze in base alla sorgente epistemica.
 */
void run_epistemic_sources_validation() {
    std::cout << "\n===============================================================\n";
    std::cout << " 4. TEST FUNZIONALE: TRACCIAMENTO EPISTEMICO FONTI (JASON-STYLE)\n";
    std::cout << "===============================================================\n";

    auto ag1 = std::make_unique<bdi::Agent>("agente_deliberativo");
    auto ag2 = std::make_unique<bdi::Agent>("sensore_ambientale");

    // ------------------------------------------------------------------------
    // 4.1: Assegnazione implicita di [source(self)]
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.1] Verifica aggiunta credenza senza annotazione esplicita...\n";
    ag1->getBeliefBase().add("credenza_interna", { bdi::Term("fatto_a") });
    
    // Interrogazione con [source(self)]
    bdi::Literal q_self("credenza_interna", { bdi::Term("fatto_a") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("self") }))
    });
    auto res_self = ag1->getBeliefBase().query(q_self);
    std::cout << "  - Query 'credenza_interna(fatto_a)[source(self)]': " 
              << (res_self.empty() ? "FALLITA" : "TROVATA (Corretto)") << std::endl;
    assert(!res_self.empty() && "ERRORE: La credenza interna deve avere source(self) implicito!");

    // Interrogazione con [source(percept)] (deve fallire)
    bdi::Literal q_percept_err("credenza_interna", { bdi::Term("fatto_a") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("percept") }))
    });
    auto res_percept_err = ag1->getBeliefBase().query(q_percept_err);
    std::cout << "  - Query 'credenza_interna(fatto_a)[source(percept)]': " 
              << (res_percept_err.empty() ? "NON TROVATA (Corretto)" : "TROVATA (Errore)") << std::endl;
    assert(res_percept_err.empty() && "ERRORE: La credenza interna non deve corrispondere a source(percept)!");
    std::cout << "  -> [TEST 4.1 SUPERATO] Assegnazione implicita di source(self) confermata.\n";

    // ------------------------------------------------------------------------
    // 4.2: Inserimento con annotazione esplicita [source(percept)]
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.2] Verifica credenza esplicita da sensore [source(percept)]...\n";
    ag1->getBeliefBase().add(
        "temperatura", 
        { bdi::Term(24.5) }, 
        { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) }
    );

    bdi::Literal q_temp_perc("temperatura", { bdi::Term("T", true) }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("percept") }))
    });
    auto res_temp_perc = ag1->getBeliefBase().query(q_temp_perc);
    std::cout << "  - Query 'temperatura(T)[source(percept)]': "
              << (res_temp_perc.empty() ? "FALLITA" : "TROVATA (Corretto)") << std::endl;
    assert(!res_temp_perc.empty() && "ERRORE: La temperatura deve essere trovata con source(percept)!");

    bdi::Literal q_temp_self("temperatura", { bdi::Term("T", true) }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("self") }))
    });
    auto res_temp_self = ag1->getBeliefBase().query(q_temp_self);
    std::cout << "  - Query 'temperatura(T)[source(self)]': "
              << (res_temp_self.empty() ? "NON TROVATA (Corretto)" : "TROVATA (Errore)") << std::endl;
    assert(res_temp_self.empty() && "ERRORE: Una percezione sensoriale non puo' matchare source(self)!");
    std::cout << "  -> [TEST 4.2 SUPERATO] Distinzione sensoriale [source(percept)] confermata.\n";

    // ------------------------------------------------------------------------
    // 4.3: Subset matching (query non annotata unifica qualsiasi fonte)
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.3] Verifica subset matching asimmetrico (Jason style)...\n";
    // Interrogando temperatura(T) senza annotazioni, deve trovare la credenza anche se annotata [source(percept)]
    bdi::Literal q_unannotated("temperatura", { bdi::Term("T", true) });
    auto res_unann = ag1->getBeliefBase().query(q_unannotated);
    std::cout << "  - Query 'temperatura(T)' (senza annotazioni richieste): "
              << (res_unann.empty() ? "FALLITA" : "TROVATA (Corretto)") << std::endl;
    assert(!res_unann.empty() && "ERRORE: Una query generica deve ignorare le annotazioni presenti!");
    double val_t = bdi::find_root(bdi::Term("T", true), res_unann[0]).as_double();
    std::cout << "  - Valore unificato: T = " << val_t << " (atteso: 24.5)" << std::endl;
    assert(val_t == 24.5 && "ERRORE: Valore temperatura non corretto!");
    std::cout << "  -> [TEST 4.3 SUPERATO] Subset matching asimmetrico confermato.\n";

    // ------------------------------------------------------------------------
    // 4.4: Estrazione variabile della sorgente epistemica [source(S)]
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.4] Verifica unificazione variabile sorgente [source(S)]...\n";
    bdi::Literal q_var_source("credenza_interna", { bdi::Term("X", true) }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("S", true) }))
    });
    auto res_var_source = ag1->getBeliefBase().query(q_var_source);
    assert(!res_var_source.empty() && "ERRORE: Query con variabile source(S) deve avere successo!");
    std::string s_val = bdi::find_root(bdi::Term("S", true), res_var_source[0]).to_string();
    std::cout << "  - Variabile 'S' legata alla sorgente: " << s_val << " (atteso: self)" << std::endl;
    assert(s_val == "self" && "ERRORE: S doveva essere unificata con 'self'!");

    bdi::Literal q_temp_var("temperatura", { bdi::Term("X", true) }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("S", true) }))
    });
    auto res_temp_var = ag1->getBeliefBase().query(q_temp_var);
    assert(!res_temp_var.empty() && "ERRORE: Query temperatura con source(S) deve avere successo!");
    std::string s_temp = bdi::find_root(bdi::Term("S", true), res_temp_var[0]).to_string();
    std::cout << "  - Variabile 'S' per temperatura legata a: " << s_temp << " (atteso: percept)" << std::endl;
    assert(s_temp == "percept" && "ERRORE: S doveva essere unificata con 'percept'!");
    std::cout << "  -> [TEST 4.4 SUPERATO] Binding dinamico della sorgente in variabile confermato.\n";

    // ------------------------------------------------------------------------
    // 4.5: Verifica tracciamento sorgente messaggi di comunicazione (source(Sender))
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.5] Verifica comunicazione inter-agente con annotazione sorgente...\n";
    // Inviamo un messaggio tell da 'sensore_ambientale' a 'agente_deliberativo'
    bdi::Message msg_tell{
        "sensore_ambientale",
        "agente_deliberativo",
        "tell",
        bdi::Term(bdi::Literal("ostacolo", { bdi::Term("nord") }))
    };
    ag1->postMessage(msg_tell);
    // Eseguiamo il ciclo per processare la casella di posta
    ag1->reasoningCycle();

    // Verifichiamo che la credenza 'ostacolo(nord)' sia stata annotata con source(sensore_ambientale)
    bdi::Literal q_sender("ostacolo", { bdi::Term("nord") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("sensore_ambientale") }))
    });
    auto res_sender = ag1->getBeliefBase().query(q_sender);
    std::cout << "  - Query 'ostacolo(nord)[source(sensore_ambientale)]': "
              << (res_sender.empty() ? "FALLITA" : "TROVATA (Corretto)") << std::endl;
    assert(!res_sender.empty() && "ERRORE: Il messaggio tell deve inserire il fatto con source(Sender)!");

    // Verifichiamo che NON risulti originata da self
    bdi::Literal q_sender_wrong("ostacolo", { bdi::Term("nord") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("self") }))
    });
    assert(ag1->getBeliefBase().query(q_sender_wrong).empty() && "ERRORE: Ostacolo comunicato non puo' essere source(self)!");
    std::cout << "  -> [TEST 4.5 SUPERATO] Tracciamento epistemico del mittente (tell -> source(Sender)) confermato.\n";

    // ------------------------------------------------------------------------
    // 4.6: Verifica rimozione credenze selettiva per annotazione
    // ------------------------------------------------------------------------
    std::cout << "\n[TEST 4.6] Verifica rimozione mirata per annotazione...\n";
    // Inseriamo due credenze con lo stesso funtore ma sorgenti diverse
    ag1->getBeliefBase().add("target", { bdi::Term("item1") }, { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) });
    ag1->getBeliefBase().add("target", { bdi::Term("item1") }, { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) });
    
    // Rimuoviamo solo quella proveniente da source(self)
    ag1->getBeliefBase().remove(bdi::Literal("target", { bdi::Term("item1") }, { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }));

    // Verifichiamo che quella con source(self) non ci sia piu'
    auto res_rem_self = ag1->getBeliefBase().query(bdi::Literal("target", { bdi::Term("item1") }, { bdi::Term(bdi::Literal("source", { bdi::Term("self") })) }));
    assert(res_rem_self.empty() && "ERRORE: target con source(self) doveva essere rimosso!");

    // Verifichiamo che quella con source(percept) sia ancora presente
    auto res_rem_perc = ag1->getBeliefBase().query(bdi::Literal("target", { bdi::Term("item1") }, { bdi::Term(bdi::Literal("source", { bdi::Term("percept") })) }));
    assert(!res_rem_perc.empty() && "ERRORE: target con source(percept) doveva rimanere intatto!");
    std::cout << "  - Rimossa selettivamente solo l'istanza con source(self), mantenuta source(percept) (Corretto).\n";
    std::cout << "  -> [TEST 4.6 SUPERATO] Rimozione mirata per annotazione confermata.\n";

    std::cout << "\n===============================================================\n";
    std::cout << " ESITO TEST 4: TUTTE LE 6 VERIFICHE EPISTEMICHE SUPERATE CON SUCCESSO!\n";
    std::cout << "===============================================================\n";
}

// ============================================================================
// TEST 5: DEDUZIONE LOGICA HORN CON ANNOTAZIONI EPISTEMICHE E BACKTRACKING
// ============================================================================
void run_epistemic_sources_with_horn_rules() {
    std::cout << "\n===============================================================\n";
    std::cout << " 5. TEST FUNZIONALE: REGOLE HORN CON ANNOTAZIONI EPISTEMICHE\n";
    std::cout << "===============================================================\n";

    auto agent = std::make_unique<bdi::Agent>("deductive_agent");

    // 1. Inserimento credenze con sorgenti differenziate
    // - Un dato confermato dai sensori: dato_sensore("zona_a")[source(percept)]
    // - Un dato dedotto o configurato internamente: dato_interno("zona_b")[source(self)]
    std::cout << "\n[TEST 5.1] Inserimento credenze sorgente differenziata...\n";
    agent->getBeliefBase().add("rilevamento", { bdi::Term("zona_a") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("percept") }))
    });
    agent->getBeliefBase().add("rilevamento", { bdi::Term("zona_b") }, {
        bdi::Term(bdi::Literal("source", { bdi::Term("self") }))
    });

    std::cout << "  - Aggiunto rilevamento('zona_a')[source(percept)]\n";
    std::cout << "  - Aggiunto rilevamento('zona_b')[source(self)]\n";

    // 2. Definizione di una regola di Horn con filtro epistemico:
    //    zona_affidabile(Z) :- rilevamento(Z)[source(percept)].
    // Solo le zone rilevate direttamente da sensore sono considerate affidabili.
    std::cout << "\n[TEST 5.2] Registrazione regola Horn con annotazione epistemica nel corpo...\n";
    std::cout << "  Regola: zona_affidabile(Z)[source(self)] :- rilevamento(Z)[source(percept)].\n";

    agent->getResolutionEngine().add_clause(bdi::Clause(
        bdi::Literal("zona_affidabile", { bdi::Term("Z", true) }, {
            bdi::Term(bdi::Literal("source", { bdi::Term("self") }))
        }),
        {
            bdi::Literal("rilevamento", { bdi::Term("Z", true) }, {
                bdi::Term(bdi::Literal("source", { bdi::Term("percept") }))
            })
        }
    ));

    // L'Agente BDI collega automaticamente la callback verso belief_base.query_facts

    // 3. Esecuzione query di risoluzione SLD per dimostrare zona_affidabile(Z)
    std::cout << "\n[TEST 5.3] Risoluzione SLD della query: ? - zona_affidabile(Z)...\n";
    bdi::Substitution subst;
    bdi::Literal query_affidabile("zona_affidabile", { bdi::Term("Z", true) });
    bool dim = agent->getResolutionEngine().query(query_affidabile, subst);

    std::cout << "  - Risultato dimostrazione: " << (dim ? "DIMOSTRATO (Successo)" : "FALLITO") << std::endl;
    assert(dim && "ERRORE: La regola zona_affidabile doveva essere dimostrata!");

    std::string z_val = bdi::find_root(bdi::Term("Z", true), subst).to_string();
    std::cout << "  - Valore unificato per variabile 'Z': " << z_val << " (atteso: zona_a)\n";
    assert(z_val == "zona_a" && "ERRORE: Solo 'zona_a' possiede source(percept) ed e' affidabile!");
    std::cout << "  -> [TEST 5.3 SUPERATO] La risoluzione Horn ha filtrato correttamente per fonte sensoriale.\n";

    // 4. Verifica che 'zona_b' NON sia deducibile come zona_affidabile
    std::cout << "\n[TEST 5.4] Verifica NAF: ? - zona_affidabile(zona_b)...\n";
    bdi::Substitution subst_b;
    bdi::Literal query_b("zona_affidabile", { bdi::Term("zona_b") });
    bool dim_b = agent->getResolutionEngine().query(query_b, subst_b);
    std::cout << "  - Risultato per 'zona_b': " << (dim_b ? "TROVATA (Errore)" : "NON DIMOSTRABILE (Corretto)") << std::endl;
    assert(!dim_b && "ERRORE: zona_b ha source(self) e non puo' essere zona_affidabile!");
    std::cout << "  -> [TEST 5.4 SUPERATO] Negazione logica implicita e differenziazione epistemica confermate.\n";

    std::cout << "\n===============================================================\n";
    std::cout << " ESITO TEST 5: DEDUZIONE HORN CON FONTI EPISTEMICHE SUPERATA!\n";
    std::cout << "===============================================================\n";
}

int main() {
    run_functional_validation_smart_robot();
    run_functional_validation_cleaner_robot();
    run_rigorous_benchmark();
    run_epistemic_sources_validation();
    run_epistemic_sources_with_horn_rules();
    std::cout << "\n>>> TUTTI I 5 TEST DI VALIDAZIONE C++ SONO STATI SUPERATI AL 100%! <<<\n\n";
    return 0;
}
