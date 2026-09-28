#!/bin/bash
# Script rapido per verificare e sincronizzare le copie del transpiler e di CPP_LIB
set -e

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
python3 "$DIR/tools/sync_transpiler.py" "$@"
