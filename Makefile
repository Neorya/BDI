# ==============================================================================
# Makefile - BDI Agent Architecture, Transpiler, Godot Integration & Benchmarks
# ==============================================================================

SHELL := /bin/bash
PYTHON := python3
CXX := g++
CXXFLAGS := -std=c++17 -O3 -Wall -pthread

# Paths
REPO_ROOT := $(shell pwd)
TRANSPILER_DIR := $(REPO_ROOT)/TRANSPILER
TESTS_DIR := $(REPO_ROOT)/tests_and_benchmarks
GODOT_PLUGIN_DIR := $(REPO_ROOT)/godot_bdi_plugin
SYNC_SCRIPT := $(REPO_ROOT)/sync_transpiler.sh

# Terminal formatting
GREEN  := $(shell tput -Txterm setaf 2 2>/dev/null || echo '')
YELLOW := $(shell tput -Txterm setaf 3 2>/dev/null || echo '')
BLUE   := $(shell tput -Txterm setaf 4 2>/dev/null || echo '')
BOLD   := $(shell tput -Txterm bold 2>/dev/null || echo '')
RESET  := $(shell tput -Txterm sgr0 2>/dev/null || echo '')

.PHONY: all help compile-transpiler integrate-godot test benchmark clean sync-check build-godot-plugin

# ------------------------------------------------------------------------------
# DEFAULT TARGET: Help Banner
# ------------------------------------------------------------------------------
all: help

help:
	@echo ""
	@echo "$(BOLD)$(BLUE)======================================================================$(RESET)"
	@echo "$(BOLD)$(BLUE)       BDI AGENT FRAMEWORK & TRANSPILER - MAKEFILE AUTOMATION         $(RESET)"
	@echo "$(BOLD)$(BLUE)======================================================================$(RESET)"
	@echo ""
	@echo "Comandi principali disponibili:"
	@echo "  $(GREEN)make compile-transpiler$(RESET) : Esegue e valida il Transpiler (.asl -> C++ standalone)"
	@echo "  $(GREEN)make integrate-godot$(RESET)    : Sincronizza Transpiler e CPP_LIB con l'addon Godot e rigenera i file"
	@echo "  $(GREEN)make test$(RESET)               : Esegue TUTTI i test (Unitari, C++ Funzionali, 8 Scenari MAS)"
	@echo "  $(GREEN)make benchmark$(RESET)          : Esegue TUTTI i benchmark (Latenza, Memoria e Stress Test Complessi)"
	@echo "  $(GREEN)make benchmark-stress$(RESET)   : Esegue SOLO la suite di Stress Test complessi (Big Data, Grafi SLD, Flooding)"
	@echo "  $(GREEN)make compare-jason$(RESET)      : Esegue il confronto empirico DIRETTO 1:1 tra Jason 3.3.0 (Java) e C++"
	@echo "  $(GREEN)make sync-check$(RESET)         : Verifica la perfetta coerenza di tutte le copie del Transpiler"
	@echo "  $(GREEN)make clean$(RESET)              : Pulisce file temporanei, cache Python e binari compilati"
	@echo ""
	@echo "Target opzionali:"
	@echo "  $(YELLOW)make build-godot-plugin$(RESET)  : Compila la libreria condivisa GDExtension con SCons (se installato)"
	@echo ""

# ------------------------------------------------------------------------------
# TARGET 1: Compilare / Eseguire Transpiler
# ------------------------------------------------------------------------------
compile-transpiler:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> 1. COMPILAZIONE E VALIDAZIONE TRANSPILER AGENTSPEAK -> C++ <<<$(RESET)"
	@echo "[*] Verifica dipendenze Python (lark, jinja2)..."
	@$(PYTHON) -c "import lark; import jinja2" 2>/dev/null || { \
		echo "$(YELLOW)[!] Librerie lark o jinja2 mancanti. Installazione in corso...$(RESET)"; \
		$(PYTHON) -m pip install lark jinja2; \
	}
	@echo "[*] Transpilazione agenti dimostrativi (cleaner_robot.asl, smart_robot.asl)..."
	@cd $(TRANSPILER_DIR) && $(PYTHON) Transpiler.py cleaner_robot.asl smart_robot.asl
	@echo "[*] Compilazione eseguibile C++ standalone (run_agent)..."
	@cd $(TRANSPILER_DIR) && $(CXX) $(CXXFLAGS) \
		-I CPP_LIB \
		-I CPP_LIB/agent \
		-I generated_cpp_file \
		generated_cpp_file/main.cpp \
		generated_cpp_file/generated_agent_plans.cpp \
		-o run_agent
	@echo "$(GREEN)[+] [SUCCESSO] Transpiler compilato con successo. Eseguibile generato: TRANSPILER/run_agent$(RESET)"

# Alias
build-transpiler: compile-transpiler
transpile: compile-transpiler

# ------------------------------------------------------------------------------
# TARGET 2: Integrazione con Godot Engine
# ------------------------------------------------------------------------------
integrate-godot:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> 2. INTEGRAZIONE TRANSPILER E CPP_LIB CON GODOT ENGINE <<<$(RESET)"
	@echo "[*] Sincronizzazione file da TRANSPILER/ verso godot_bdi_plugin/demo/addons/bdi_agent/..."
	@$(SYNC_SCRIPT) --to-godot
	@echo "[*] Generazione dei sorgenti C++ e registri per Godot in godot_bdi_plugin/generated/..."
	@cd $(TRANSPILER_DIR) && $(PYTHON) Transpiler.py --godot \
		$(TRANSPILER_DIR)/cleaner_robot.asl \
		$(TRANSPILER_DIR)/smart_robot.asl
	@echo "[*] Verifica di coerenza finale..."
	@$(SYNC_SCRIPT) --check
	@echo "$(GREEN)[+] [SUCCESSO] Integrazione con Godot completata con successo!$(RESET)"

godot: integrate-godot
sync-godot: integrate-godot

# Target opzionale per compilare il plugin Godot con SCons (se richiesto)
build-godot-plugin: integrate-godot
	@echo "[*] Compilazione libreria dinamica Godot GDExtension..."
	@cd $(GODOT_PLUGIN_DIR) && ./build_plugin.sh

# ------------------------------------------------------------------------------
# TARGET 3: Esecuzione di TUTTI i Test
# ------------------------------------------------------------------------------
test:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> 3. ESECUZIONE SUITE COMPLETA DI TEST <<<$(RESET)"
	@$(TESTS_DIR)/run_all_tests.py

run-tests: test
check: test

# ------------------------------------------------------------------------------
# TARGET 4: Esecuzione di TUTTI i Benchmark
# ------------------------------------------------------------------------------
benchmark:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> 4. ESECUZIONE SUITE COMPLETA DI BENCHMARK <<<$(RESET)"
	@$(TESTS_DIR)/run_all_benchmarks.py

benchmark-stress:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> ESECUZIONE SUITE DI STRESS TEST COMPLESSI (BIG DATA / FLOODING) <<<$(RESET)"
	@$(TESTS_DIR)/run_all_benchmarks.py --stress-only

benchmark-basic:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> ESECUZIONE BENCHMARK BASE (LATENZA & MEMORIA) <<<$(RESET)"
	@$(TESTS_DIR)/run_all_benchmarks.py --basic-only

run-benchmarks: benchmark
bench: benchmark

# ------------------------------------------------------------------------------
# TARGET 4.1: Confronto Diretto Jason 3.3.0 (Java) vs Transpiler C++17
# ------------------------------------------------------------------------------
compare-jason:
	@echo ""
	@echo "$(BOLD)$(BLUE)>>> CONFRONTO EMPIRICO DIRETTO: JASON 3.3.0 (JAVA) VS TRANSPILER C++17 <<<$(RESET)"
	@$(PYTHON) $(TESTS_DIR)/jason_comparison/run_direct_comparison.py

# ------------------------------------------------------------------------------
# TARGET 5: Verifica Coerenza Copie
# ------------------------------------------------------------------------------
sync-check:
	@$(SYNC_SCRIPT) --check

# ------------------------------------------------------------------------------
# TARGET 6: Pulizia File Temporanei e Build
# ------------------------------------------------------------------------------
clean:
	@echo "[*] Pulizia file temporanei, binari ed artefatti di build..."
	@rm -rf $(TESTS_DIR)/build_tmp
	@rm -rf $(TRANSPILER_DIR)/tests/build_tmp 2>/dev/null || true
	@rm -rf $(TRANSPILER_DIR)/test_output_dir
	@rm -f $(TRANSPILER_DIR)/run_agent
	@rm -f $(TRANSPILER_DIR)/run_benchmark
	@rm -f $(TRANSPILER_DIR)/run_mem_benchmark
	@rm -f $(TRANSPILER_DIR)/test_val
	@rm -f $(TRANSPILER_DIR)/mock_agent.asl
	@find . -type d -name "__pycache__" -exec rm -rf {} + 2>/dev/null || true
	@find . -type f -name "*.pyc" -delete 2>/dev/null || true
	@echo "$(GREEN)[+] Pulizia completata.$(RESET)"
