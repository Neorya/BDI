#!/bin/bash
# Script di automazione per la compilazione del Plugin BDI per Godot

# Interrompe lo script in caso di errore
set -e

# Posizionati nella directory del plugin
cd "$(dirname "$0")"

echo "=== Avvio compilazione Plugin BDI per Godot ==="

# Trova l'eseguibile scons
if [ -f "$HOME/.local/bin/scons" ]; then
    SCONS_BIN="$HOME/.local/bin/scons"
elif command -v scons &> /dev/null; then
    SCONS_BIN="scons"
else
    echo "[ERRORE] scons non trovato."
    exit 1
fi

# Compila la libreria condivisa C++ con SCons
"$SCONS_BIN" platform=linux target=template_debug

echo ""
echo "=== [SUCCESSO] Compilazione completata! ==="
echo "La libreria 'libbdi_agent.linux.template_debug.x86_64.so' è in demo/bin/"
