#!/bin/bash

# Verifica che siano stati passati degli argomenti (.asl)
if [ "$#" -eq 0 ]; then
    echo "Utilizzo: $0 <file1.asl> [file2.asl ...]"
    exit 1
fi

# Esegue il transpiler AgentSpeak -> C++
python3 Transpiler.py "$@"
if [ $? -ne 0 ]; then
    echo "[ERRORE] Generazione dei file C++ fallita."
    exit 1
fi

OUTPUT_DIR="generated_cpp_file"
MAIN_FILE="$OUTPUT_DIR/main.cpp"
PLANS_FILE="$OUTPUT_DIR/generated_agent_plans.cpp"
EXEC_NAME="run_agent"

# Verifica l'esistenza dei file generati
if [ ! -f "$MAIN_FILE" ] || [ ! -f "$PLANS_FILE" ]; then
    echo "[ERRORE] I file $MAIN_FILE o $PLANS_FILE non esistono."
    exit 1
fi

# Compilazione C++
echo "Eseguo: g++ -std=c++17 $MAIN_FILE $PLANS_FILE -o $EXEC_NAME"
g++ -std=c++17 "$MAIN_FILE" "$PLANS_FILE" -o "$EXEC_NAME"

if [ $? -ne 0 ]; then
    echo "[ERRORE] Compilazione fallita con g++."
    exit 1
fi

echo "[SUCCESSO] Compilazione terminata. Eseguibile: ./$EXEC_NAME"
echo ""

./"$EXEC_NAME"
