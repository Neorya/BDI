"""
@file run_all_mas_tests.py
@brief Test Runner globale per la validazione automatizzata del Transpiler e dell'engine BDI Multi-Agente in C++.
"""

import os
import sys
import subprocess
import shutil
import unittest

# Path setup
BASE_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, BASE_DIR)

from Transpiler import compile_mas
from tests.test_transpiler_suite import TestTranspilerSuite

SCENARIOS_DIR = os.path.join(os.path.dirname(__file__), "mas_scenarios")
BUILD_DIR = os.path.join(os.path.dirname(__file__), "build_tmp")

def run_python_unit_tests():
    print("==================================================")
    print(" 1. ESECUZIONE TEST UNITARI PYTHON (Transpiler AST)")
    print("==================================================")
    suite = unittest.TestLoader().loadTestsFromTestCase(TestTranspilerSuite)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        print("[ERRORE] Test unitari Python falliti!")
        return False
    print("[OK] Tutti i test unitari Python sono passati con successo.\n")
    return True

def run_e2e_scenario(scenario_name, asl_files, expected_tokens):
    print("--------------------------------------------------")
    print(f" Test E2E Scenario: {scenario_name}")
    print("--------------------------------------------------")
    
    out_dir = os.path.join(BUILD_DIR, scenario_name)
    os.makedirs(out_dir, exist_ok=True)

    # 1. Transpilazione dei file ASL
    print(f" [*] Transpilazione dei file .asl in corso: {asl_files}")
    full_asl_paths = [os.path.join(SCENARIOS_DIR, scenario_name, f) for f in asl_files]
    try:
        compile_mas(full_asl_paths, output_dir=out_dir, mode="standalone")
    except Exception as e:
        print(f" [ERRORE] Transpilazione fallita per {scenario_name}: {e}")
        return False

    main_cpp = os.path.join(out_dir, "main.cpp")
    exe_binary = os.path.join(out_dir, "mas_sim")

    # 2. Compilazione C++ con g++
    print(f" [*] Compilazione g++ C++17 in corso: {exe_binary}")
    cmd_build = ["g++", "-std=c++17", "-pthread", main_cpp, "-o", exe_binary]
    res_build = subprocess.run(cmd_build, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res_build.returncode != 0:
        print(f" [ERRORE] Compilazione C++ fallita:\n{res_build.stderr}")
        return False

    # 3. Esecuzione del binario
    print(" [*] Esecuzione del sistema multi-agente C++ in corso...")
    try:
        res_exec = subprocess.run([exe_binary], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, timeout=10)
    except subprocess.TimeoutExpired:
        print(" [ERRORE] Timeout durante l'esecuzione della simulazione (possibile deadlock)!")
        return False

    output = res_exec.stdout
    print("--- OUTPUT SIMULAZIONE ---")
    print(output.strip())
    print("--------------------------")

    # 4. Verifica dei token attesi nell'output
    all_ok = True
    for token in expected_tokens:
        if token in output:
            print(f" [PASSED] Token trovato: '{token}'")
        else:
            print(f" [FAILED] Token mancante: '{token}'")
            all_ok = False

    if all_ok:
        print(f"[OK] Scenario '{scenario_name}' VERIFICATO CON SUCCESSO.\n")
    else:
        print(f"[ERRORE] Scenario '{scenario_name}' NON VERIFICATO COMPLETAMENTE.\n")

    return all_ok

def main():
    if os.path.exists(BUILD_DIR):
        shutil.rmtree(BUILD_DIR)
    os.makedirs(BUILD_DIR, exist_ok=True)
    shutil.copytree(os.path.join(BASE_DIR, "CPP_LIB"), os.path.join(BUILD_DIR, "CPP_LIB"))

    if not run_python_unit_tests():
        sys.exit(1)

    print("==================================================")
    print(" 2. ESECUZIONE TEST MULTI-AGENTE END-TO-END (C++)")
    print("==================================================")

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
        }
    ]

    total_scenarios = len(scenarios)
    passed_scenarios = 0

    for sc in scenarios:
        if run_e2e_scenario(sc["name"], sc["files"], sc["expected"]):
            passed_scenarios += 1

    if os.path.exists(BUILD_DIR):
        shutil.rmtree(BUILD_DIR)

    print("==================================================")
    print(f" RISULTATO FINALE SUITE DI TEST: {passed_scenarios}/{total_scenarios} SCENARI PASSI")
    print("==================================================")

    if passed_scenarios == total_scenarios:
        print("TUTTI I TEST MULTI-AGENTE BDI HANNO AVUTO ESITO POSITIVO!")
        sys.exit(0)
    else:
        print("ALCUNI TEST SONO FALLITI. VERIFICARE I LOG DI OUTPUT.")
        sys.exit(1)

if __name__ == "__main__":
    main()
