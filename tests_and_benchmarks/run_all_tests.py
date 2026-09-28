#!/usr/bin/env python3
"""
tests_and_benchmarks/run_all_tests.py
Master Test Runner for BDI Multi-Agent Transpiler and C++ Execution Engine.

Executes:
1. Python Unit Tests (AST, Grammar, Logic Normalization, Epistemic Sources)
2. C++ Unit Tests (SLD Resolution Engine)
3. C++ Functional Validation (smart_robot, cleaner_robot, epistemic sources, Horn rules)
4. Multi-Agent System (MAS) End-to-End Scenarios (8 Scenarios: A to H)
"""

import os
import sys
import shutil
import subprocess
import unittest
import time
from pathlib import Path

# Paths configuration
REPO_ROOT = Path(__file__).resolve().parent.parent
TRANSPILER_DIR = REPO_ROOT / "TRANSPILER"
TESTS_DIR = REPO_ROOT / "tests_and_benchmarks"
BUILD_TMP_DIR = TESTS_DIR / "build_tmp"

# Ensure TRANSPILER module is importable
sys.path.insert(0, str(TRANSPILER_DIR))
sys.path.insert(0, str(TESTS_DIR / "unit"))

from Transpiler import compile_mas
from test_transpiler_suite import TestTranspilerSuite
from test_transpiler import TestTranspiler

def run_python_unit_tests() -> bool:
    print("\n" + "=" * 70)
    print(" [FASE 1/4] TEST UNITARI PYTHON (AST, Grammatica Lark, Fonti Epistemiche)")
    print("=" * 70)

    loader = unittest.TestLoader()
    suite = unittest.TestSuite()
    suite.addTests(loader.loadTestsFromTestCase(TestTranspilerSuite))
    suite.addTests(loader.loadTestsFromTestCase(TestTranspiler))

    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)

    if not result.wasSuccessful():
        print("[-] [ERRORE] Alcuni test unitari Python sono falliti.")
        return False

    print(f"[+] [SUCCESSO] Tutti i {result.testsRun} test unitari Python sono passati.")
    return True

def run_cpp_resolution_test() -> bool:
    print("\n" + "=" * 70)
    print(" [FASE 2/4] TEST UNITARIO C++ (Motore di Risoluzione SLD Unify)")
    print("=" * 70)

    src_file = TESTS_DIR / "unit" / "test_resolution.cpp"
    out_bin = BUILD_TMP_DIR / "test_resolution"
    BUILD_TMP_DIR.mkdir(parents=True, exist_ok=True)

    cmd_compile = [
        "g++", "-std=c++17", "-O2",
        f"-I{TRANSPILER_DIR}/CPP_LIB",
        f"-I{TRANSPILER_DIR}/CPP_LIB/types",
        f"-I{TRANSPILER_DIR}/CPP_LIB/resolution",
        f"-I{TRANSPILER_DIR}/CPP_LIB/agent",
        str(src_file),
        "-o", str(out_bin)
    ]

    print(f"[*] Compilazione: {' '.join(cmd_compile)}")
    res = subprocess.run(cmd_compile, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"[-] [ERRORE] Compilazione fallita per {src_file.name}:\n{res.stderr}")
        return False

    print("[*] Esecuzione test di risoluzione SLD...")
    res_run = subprocess.run([str(out_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    print(res_run.stdout)
    if res_run.returncode != 0 or "SUCCESS" not in res_run.stdout:
        print("[-] [ERRORE] Test di risoluzione fallito.")
        return False

    print("[+] [SUCCESSO] Test di risoluzione SLD completato con successo.")
    return True

def run_cpp_functional_validation() -> bool:
    print("\n" + "=" * 70)
    print(" [FASE 3/4] TEST FUNZIONALI C++ (Smart Robot, Cleaner, Epistemic Sources, Horn)")
    print("=" * 70)

    # Assicuriamoci che i piani statici generati esistano
    asl_smart = TRANSPILER_DIR / "smart_robot.asl"
    asl_cleaner = TRANSPILER_DIR / "cleaner_robot.asl"
    if not (TRANSPILER_DIR / "generated_cpp_file" / "generated_agent_plans.cpp").exists():
        print("[*] Generazione piani per test funzionali da smart_robot.asl e cleaner_robot.asl...")
        compile_mas([str(asl_cleaner), str(asl_smart)], output_dir=str(TRANSPILER_DIR / "generated_cpp_file"), mode="standalone")

    src_file = TESTS_DIR / "functional" / "test_bdi_validation.cpp"
    out_bin = BUILD_TMP_DIR / "test_val"

    cmd_compile = [
        "g++", "-std=c++17", "-O2",
        f"-I{TRANSPILER_DIR}",
        f"-I{TRANSPILER_DIR}/CPP_LIB",
        f"-I{TRANSPILER_DIR}/CPP_LIB/agent",
        f"-I{TRANSPILER_DIR}/generated_cpp_file",
        str(src_file),
        "-o", str(out_bin)
    ]

    print(f"[*] Compilazione test funzionale: {out_bin.name}")
    res = subprocess.run(cmd_compile, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"[-] [ERRORE] Compilazione fallita:\n{res.stderr}")
        return False

    print("[*] Esecuzione validazione funzionale ed epistemica...")
    res_run = subprocess.run([str(out_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    print(res_run.stdout)
    if res_run.returncode != 0 or "SUPERATI AL 100%" not in res_run.stdout:
        print(f"[-] [ERRORE] Test funzionali non superati (exit code {res_run.returncode}).")
        return False

    print("[+] [SUCCESSO] Tutte le 5 suite di validazione funzionale sono state superate al 100%.")
    return True

def run_mas_scenarios() -> bool:
    print("\n" + "=" * 70)
    print(" [FASE 4/4] SCENARI MULTI-AGENTE (MAS) END-TO-END (8 Scenari: A - H)")
    print("=" * 70)

    scenarios = [
        {
            "name": "scenario_a_buyer_vendor",
            "files": ["buyer.asl", "vendor.asl"],
            "expected": [
                "Buyer: Richiedo preventivo per laptop a max 80",
                "Vendor: Offerta per laptop di 80 ACCETTATA.",
                "Buyer: Accetto l'offerta per laptop al prezzo di 80",
                "Buyer: Transazione completata. Nuovo budget: 20"
            ]
        },
        {
            "name": "scenario_b_leader_workers",
            "files": ["leader.asl", "worker1.asl", "worker2.asl"],
            "expected": [
                "Leader: Inizio trasmissione broadcast a tutti i worker...",
                "Worker1: Esecuzione del task broadcast: ispezione_area",
                "Worker2: Esecuzione del task broadcast: ispezione_area"
            ]
        },
        {
            "name": "scenario_c_recovery",
            "files": ["recovery_agent.asl"],
            "expected": [
                "RecoveryAgent: Avvio sistema...",
                "RecoveryAgent: Connessione primaria FALLITA. Attivo rete di emergenza.",
                "RecoveryAgent: Rete di emergenza ATTIVATA con successo."
            ]
        },
        {
            "name": "scenario_d_logic_lists",
            "files": ["logic_agent.asl"],
            "expected": [
                "LogicAgent: Avvio test logica e liste...",
                "LogicAgent: Elementi trovati > 8: [10] Conteggio: 1",
                "LogicAgent: Lunghezza lista: 3 Lista ordinata: [10, 20, 30]"
            ]
        },
        {
            "name": "scenario_e_contract_net",
            "files": ["manager.asl", "contractor1.asl", "contractor2.asl"],
            "expected": [
                "Manager: Avvio Call For Proposal (CFP) per: trasporto_pesante",
                "Contractor1: Valutazione CFP per trasporto_pesante",
                "Contractor2: Valutazione CFP per trasporto_pesante",
                "Manager: Ricevuta proposta con costo: 45",
                "Manager: Offerta eccellente ricevuta ( 45 ) - Assegnazione immediata.",
                "Contractor1: Aggiudicato task trasporto_pesante - Inizio lavoro!",
                "Contractor1: Task trasporto_pesante COMPLETATO con successo."
            ]
        },
        {
            "name": "scenario_f_warehouse_logistics",
            "files": ["dispatcher.asl", "robot_alpha.asl"],
            "expected": [
                "Dispatcher: Assegnazione ordini di magazzino in corso...",
                "Dispatcher: Assegno ordine: Pacco_A destinato a: Zona_North",
                "RobotAlpha: Preso in carico Pacco_A per Zona_North . Batteria iniziale: 100",
                "RobotAlpha: Consegna di Pacco_A effettuata in Zona_North . Batteria residua: 65",
                "RobotAlpha: Preso in carico Pacco_B per Zona_South . Batteria iniziale: 65",
                "RobotAlpha: Consegna di Pacco_B effettuata in Zona_South . Batteria residua: 30"
            ]
        },
        {
            "name": "scenario_g_complex_mas",
            "files": ["coordinator.asl", "worker_alpha.asl", "worker_beta.asl"],
            "expected": [
                "Coordinator: Avvio sistema complesso MAS...",
                "Coordinator: Calcolata lunghezza lista input:",
                "Coordinator: Lista invertita tramite internal action:",
                "Coordinator: Supervisione in background attivata (parallel goal)!",
                "Coordinator: Assegno task da testa lista cons:",
                "WorkerAlpha: Ricevuto task cons:",
                "WorkerAlpha: Applicata annotazione al task:",
                "Coordinator: Tutti i task della lista cons sono stati distribuiti!"
            ]
        },
        {
            "name": "scenario_h_epistemic_sources",
            "files": ["sensor_agent.asl", "controller.asl"],
            "expected": [
                "SensorAgent: Inizializzazione sensori completata.",
                "Controller: Rilevato ostacolo in direzione:  nord",
                "Controller: Sorgente epistemica unificata per ostacolo:  sensor_agent",
                "Controller: [TEST PASSED 1] Unificazione sorgente dinamica da tell riuscita!",
                "Controller: Ricevuta lettura temperatura:  23.500000",
                "Controller: Verificato stato interno con source(self):  attivo",
                "Controller: [TEST PASSED 2] Subset matching asimmetrico e query source(self) riusciti!",
                "Controller: Ricevuto obiettivo di monitoraggio inviato da:  sensor_agent",
                "Controller: [TEST PASSED 3] Tracciamento epistemico in goal achieve riuscito!",
                "Controller: TUTTE LE VERIFICHE EPISTEMICHE SCENARIO H COMPLETATE CON SUCCESSO."
            ]
        }
    ]

    all_passed = True
    scenarios_dir = TESTS_DIR / "mas_scenarios"

    # Crea symlink verso CPP_LIB in BUILD_TMP_DIR così che '#include "../CPP_LIB/bdi_core.hpp"' risolva sempre
    cpp_lib_link = BUILD_TMP_DIR / "CPP_LIB"
    if not cpp_lib_link.exists():
        try:
            cpp_lib_link.symlink_to(TRANSPILER_DIR / "CPP_LIB", target_is_directory=True)
        except OSError:
            pass

    for sc in scenarios:
        sc_name = sc["name"]
        print(f"\n--- Scenario: {sc_name} ---")
        out_dir = BUILD_TMP_DIR / sc_name
        out_dir.mkdir(parents=True, exist_ok=True)

        asl_paths = [str(scenarios_dir / sc_name / f) for f in sc["files"]]
        try:
            compile_mas(asl_paths, output_dir=str(out_dir), mode="standalone")
        except Exception as e:
            print(f"[-] [ERRORE] Transpilazione fallita per {sc_name}: {e}")
            all_passed = False
            continue

        main_cpp = out_dir / "main.cpp"
        exe_bin = out_dir / "mas_sim"
        cmd_build = [
            "g++", "-std=c++17", "-pthread",
            f"-I{TRANSPILER_DIR}",
            f"-I{TRANSPILER_DIR}/CPP_LIB",
            f"-I{TRANSPILER_DIR}/CPP_LIB/agent",
            f"-I{out_dir}",
            str(main_cpp), "-o", str(exe_bin)
        ]
        res_build = subprocess.run(cmd_build, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
        if res_build.returncode != 0:
            print(f"[-] [ERRORE] Compilazione C++ fallita per {sc_name}:\n{res_build.stderr}")
            all_passed = False
            continue

        try:
            res_run = subprocess.run([str(exe_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, timeout=10)
            output = res_run.stdout
        except subprocess.TimeoutExpired:
            print(f"[-] [TIMEOUT] Lo scenario {sc_name} ha superato il timeout di 10s!")
            all_passed = False
            continue

        scenario_ok = True
        for token in sc["expected"]:
            if token in output:
                print(f"  [PASSED] Token trovato: '{token[:60]}...'")
            else:
                print(f"  [FAILED] Token mancante: '{token}'")
                scenario_ok = False

        if scenario_ok:
            print(f"[+] Scenario '{sc_name}': OK.")
        else:
            print(f"[-] Scenario '{sc_name}': FALLITO.")
            all_passed = False

    return all_passed

def main():
    start_time = time.time()
    BUILD_TMP_DIR.mkdir(parents=True, exist_ok=True)

    print("=" * 70)
    print(" SUITE GLOBALE DI TEST BDI MULTI-AGENTE & TRANSPILER")
    print("=" * 70)

    p1 = run_python_unit_tests()
    p2 = run_cpp_resolution_test()
    p3 = run_cpp_functional_validation()
    p4 = run_mas_scenarios()

    # Pulizia cartella build temporanea
    if BUILD_TMP_DIR.exists():
        shutil.rmtree(BUILD_TMP_DIR)

    elapsed = time.time() - start_time

    print("\n" + "=" * 70)
    print(" RIEPILOGO FINALE SUITE DI TEST")
    print("=" * 70)
    print(f"  1. Test Unitari Python:      {'SUPERATI' if p1 else 'FALLITI'}")
    print(f"  2. Test Risoluzione C++:     {'SUPERATI' if p2 else 'FALLITI'}")
    print(f"  3. Validazione Funzionale:   {'SUPERATI' if p3 else 'FALLITI'}")
    print(f"  4. Scenari Multi-Agente:     {'SUPERATI (8/8)' if p4 else 'FALLITI'}")
    print(f"  Tempo Totale Esecuzione:     {elapsed:.2f} secondi")
    print("=" * 70)

    if p1 and p2 and p3 and p4:
        print("\n>>> TUTTI I TEST SONO STATI COMPLETATI CON SUCCESSO! <<<\n")
        sys.exit(0)
    else:
        print("\n>>> ALCUNI TEST SONO FALLITI. VERIFICARE I LOG SOPRASTANTI. <<<\n")
        sys.exit(1)

if __name__ == "__main__":
    main()
