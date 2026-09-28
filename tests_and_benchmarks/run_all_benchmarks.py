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
        print("[*] Generating plans for benchmarks from smart_robot.asl and cleaner_robot.asl...")
        compile_mas([str(asl_cleaner), str(asl_smart)], output_dir=str(out_dir), mode="standalone")
    else:
        print("[*] C++ plans found in:", plans_file)

def run_latency_benchmark() -> bool:
    print("\n" + "=" * 70)
    print(" [BENCHMARK 1/2] REASONING LATENCY & FRAME BUDGET (60/120 FPS)")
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

    print(f"[*] Compiling with -O3 optimization: {src_file.name}")
    res = subprocess.run(cmd_compile, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"[-] [ERROR] Compilation failed:\n{res.stderr}")
        return False

    print("[*] Executing reasoning cycle benchmark...")
    res_run = subprocess.run([str(out_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    print(res_run.stdout)
    return res_run.returncode == 0

def run_memory_benchmark() -> bool:
    print("\n" + "=" * 70)
    print(" [BENCHMARK 2/2] HEAP CONSUMPTION, ALLOCATIONS & SCALABILITY")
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

    print(f"[*] Compiling with -O3 optimization: {src_file.name}")
    res = subprocess.run(cmd_compile, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"[-] [ERROR] Compilation failed:\n{res.stderr}")
        return False

    print("[*] Executing heap memory benchmark...")
    res_run = subprocess.run([str(out_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    print(res_run.stdout)
    return res_run.returncode == 0

def run_stress_benchmark() -> bool:
    print("\n" + "=" * 70)
    print(" [BENCHMARK 3/3] COMPLEX STRESS TESTS: SCALABILITY, SLD GRAPHS & FLOODING")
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

    print(f"[*] Compiling with -O3 optimization: {src_file.name}")
    res = subprocess.run(cmd_compile, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if res.returncode != 0:
        print(f"[-] [ERROR] Compilation failed:\n{res.stderr}")
        return False

    print("[*] Executing complex stress test suite...")
    res_run = subprocess.run([str(out_bin)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    print(res_run.stdout)
    return res_run.returncode == 0

def main():
    start_time = time.time()
    BUILD_TMP_DIR.mkdir(parents=True, exist_ok=True)

    print("=" * 70)
    print(" GLOBAL BDI C++ ENGINE BENCHMARK SUITE")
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
    print(" FINAL BENCHMARK SUMMARY")
    print("=" * 70)
    if run_basic:
        print(f"  1. Latency & Frame Budget Benchmark: {'COMPLETED SUCCESSFULLY' if b1 else 'FAILED'}")
        print(f"  2. Memory & Allocations Benchmark:   {'COMPLETED SUCCESSFULLY' if b2 else 'FAILED'}")
    if run_stress:
        print(f"  3. Complex Stress Tests (Big Data):  {'COMPLETED SUCCESSFULLY' if b3 else 'FAILED'}")
    print(f"  Total Execution Time:                {elapsed:.2f} seconds")
    print("=" * 70)

    if b1 and b2 and b3:
        print("\n>>> ALL BENCHMARKS COMPLETED SUCCESSFULLY! <<<\n")
        sys.exit(0)
    else:
        print("\n>>> ERROR OCCURRED DURING BENCHMARK EXECUTION. <<<\n")
        sys.exit(1)

if __name__ == "__main__":
    main()

