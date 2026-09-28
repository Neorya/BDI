#!/usr/bin/env python3
"""
tests_and_benchmarks/run_all_benchmarks.py
Master Benchmark Runner for the BDI Multi-Agent Engine.

Compiles and executes:
1. Reasoning Cycle Latency & Frame Budget Benchmark (benchmark_reasoning_cycle.cpp)
2. Memory Allocation & Heap Scalability Benchmark (benchmark_memory.cpp)
"""

import os
import sys
import subprocess
import time
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
TRANSPILER_DIR = REPO_ROOT / "TRANSPILER"
BENCHMARKS_DIR = REPO_ROOT / "tests_and_benchmarks" / "benchmarks"
BUILD_TMP_DIR = REPO_ROOT / "tests_and_benchmarks" / "build_tmp"

# Ensure TRANSPILER module is importable
sys.path.insert(0, str(TRANSPILER_DIR))
from Transpiler import compile_mas

def ensure_generated_plans():
    """Generates C++ static plans needed by the benchmarks."""
    asl_smart = TRANSPILER_DIR / "smart_robot.asl"
    asl_cleaner = TRANSPILER_DIR / "cleaner_robot.asl"
    out_dir = TRANSPILER_DIR / "generated_cpp_file"
    plans_file = out_dir / "generated_agent_plans.cpp"
    
    if not plans_file.exists():
        print("[*] Generazione piani per benchmark da smart_robot.asl e cleaner_robot.asl...")
        compile_mas([str(asl_cleaner), str(asl_smart)], output_dir=str(out_dir), mode="standalone")
    else:
        print("[*] Piani C++ trovati in:", plans_file)

def run_latency_benchmark() -> bool:
    print("\n" + "=" * 70)
    print(" [BENCHMARK 1/2] TEMPI DI RAGIONAMENTO & FRAME BUDGET (60/120 FPS)")
    print("=" * 70)

    src_file = BENCHMARKS_DIR / "benchmark_reasoning_cycle.cpp"
    out_bin = BUILD_TMP_DIR / "run_benchmark_cycle"
    BUILD_TMP_DIR.mkdir(parents=True, exist_ok=True)

    cmd_compile = [
        "g++", "-std=c++17", "-O3",
        f"-I{TRANSPILER_DIR}",
        f"-I{TRANSPILER_DIR}/CPP_LIB",
        f"-I{TRANSPILER_DIR}/CPP_LIB/agent",
        f"-I{TRANSPILER_DIR}/generated_cpp_file",
        str(src_file),
        "-o", str(out_bin)
    ]

    print(f"[*] Compilazione con ottimizzazione -O3: {src_file.name}")
    res = subprocess.run(cmd_compile, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"[-] [ERRORE] Compilazione fallita:\n{res.stderr}")
        return False

    print("[*] Esecuzione benchmark del ciclo di ragionamento...")
    res_run = subprocess.run([str(out_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    print(res_run.stdout)
    return res_run.returncode == 0

def run_memory_benchmark() -> bool:
    print("\n" + "=" * 70)
    print(" [BENCHMARK 2/2] CONSUMO MEMORIA HEAP, ALLOCAZIONI & SCALABILITÀ")
    print("=" * 70)

    src_file = BENCHMARKS_DIR / "benchmark_memory.cpp"
    out_bin = BUILD_TMP_DIR / "run_benchmark_mem"
    BUILD_TMP_DIR.mkdir(parents=True, exist_ok=True)

    cmd_compile = [
        "g++", "-std=c++17", "-O3",
        f"-I{TRANSPILER_DIR}",
        f"-I{TRANSPILER_DIR}/CPP_LIB",
        f"-I{TRANSPILER_DIR}/CPP_LIB/agent",
        f"-I{TRANSPILER_DIR}/generated_cpp_file",
        str(src_file),
        "-o", str(out_bin)
    ]

    print(f"[*] Compilazione con ottimizzazione -O3: {src_file.name}")
    res = subprocess.run(cmd_compile, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"[-] [ERRORE] Compilazione fallita:\n{res.stderr}")
        return False

    print("[*] Esecuzione benchmark di memoria heap...")
    res_run = subprocess.run([str(out_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    print(res_run.stdout)
    return res_run.returncode == 0

def run_stress_benchmark() -> bool:
    print("\n" + "=" * 70)
    print(" [BENCHMARK 3/3] STRESS TEST COMPLESSI: SCALABILITÀ, GRAFI SLD & FLOODING")
    print("=" * 70)

    src_file = BENCHMARKS_DIR / "benchmark_complex_stress.cpp"
    out_bin = BUILD_TMP_DIR / "run_benchmark_stress"
    BUILD_TMP_DIR.mkdir(parents=True, exist_ok=True)

    cmd_compile = [
        "g++", "-std=c++17", "-O3",
        f"-I{TRANSPILER_DIR}",
        f"-I{TRANSPILER_DIR}/CPP_LIB",
        f"-I{TRANSPILER_DIR}/CPP_LIB/agent",
        f"-I{TRANSPILER_DIR}/generated_cpp_file",
        str(src_file),
        "-o", str(out_bin)
    ]

    print(f"[*] Compilazione con ottimizzazione -O3: {src_file.name}")
    res = subprocess.run(cmd_compile, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"[-] [ERRORE] Compilazione fallita:\n{res.stderr}")
        return False

    print("[*] Esecuzione suite di stress-test complessi...")
    res_run = subprocess.run([str(out_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    print(res_run.stdout)
    return res_run.returncode == 0

def main():
    start_time = time.time()
    BUILD_TMP_DIR.mkdir(parents=True, exist_ok=True)

    print("=" * 70)
    print(" SUITE GLOBALE DI BENCHMARK ENGINE BDI C++")
    print("=" * 70)

    ensure_generated_plans()
    
    run_all = "--stress-only" not in sys.argv and "--basic-only" not in sys.argv
    run_stress = "--stress-only" in sys.argv or run_all
    run_basic = "--basic-only" in sys.argv or run_all

    b1 = True
    b2 = True
    b3 = True

    if run_basic:
        b1 = run_latency_benchmark()
        b2 = run_memory_benchmark()
    if run_stress:
        b3 = run_stress_benchmark()

    elapsed = time.time() - start_time

    print("\n" + "=" * 70)
    print(" RIEPILOGO FINALE BENCHMARK")
    print("=" * 70)
    if run_basic:
        print(f"  1. Benchmark Latenza & Frame Budget: {'COMPLETATO CON SUCCESSO' if b1 else 'FALLITO'}")
        print(f"  2. Benchmark Allocazioni & Memoria:   {'COMPLETATO CON SUCCESSO' if b2 else 'FALLITO'}")
    if run_stress:
        print(f"  3. Stress Test Complessi (Big Data): {'COMPLETATO CON SUCCESSO' if b3 else 'FALLITO'}")
    print(f"  Tempo Totale Esecuzione:             {elapsed:.2f} secondi")
    print("=" * 70)

    if b1 and b2 and b3:
        print("\n>>> TUTTI I BENCHMARK SONO STATI COMPLETATI CON SUCCESSO! <<<\n")
        sys.exit(0)
    else:
        print("\n>>> ERRORE DURANTE L'ESECUZIONE DEI BENCHMARK. <<<\n")
        sys.exit(1)

if __name__ == "__main__":
    main()

