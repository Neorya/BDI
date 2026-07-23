#!/bin/bash
# Script automation for the start of the 2D Godot simulation
GODOT_BIN="/home/samshia/Scaricati/Godot_v4.7.1-stable_linux.x86_64/godot_4.7"

if [ ! -f "$GODOT_BIN" ]; then
    echo "[ERROR - 1] Godot executable not found \n 
        [ERROR - 2] Please install Godot and try again. 
        [ERROR - 3] For linux users you can install it using the command: 
        [ERROR - 4] sudo apt install godot"
    exit 1
fi

echo "=== Starting the 2D Godot simulation (Multi-Agent BDI) ==="
"$GODOT_BIN" --path "$(dirname "$0")/demo" "$@"
