#!/bin/bash
# Script di avvio per la simulazione 2D Godot
GODOT_BIN="/home/samshia/Scaricati/Godot_v4.7.1-stable_linux.x86_64/godot_4.7"

if [ ! -f "$GODOT_BIN" ]; then
    echo "[ERRORE] Eseguibile Godot non trovato in: $GODOT_BIN"
    exit 1
fi

echo "=== Avvio Simulazione 2D Godot (Multi-Agente BDI) ==="
"$GODOT_BIN" --path "$(dirname "$0")/demo" "$@"
