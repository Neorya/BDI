#!/usr/bin/env python3
"""
tools/sync_transpiler.py
Synchronizes and verifies consistency between the master transpiler / CPP_LIB
in `TRANSPILER/` and the Godot plugin addon copies in `godot_bdi_plugin/demo/addons/bdi_agent/`.

Usage:
    python3 tools/sync_transpiler.py --check
    python3 tools/sync_transpiler.py --to-godot
    python3 tools/sync_transpiler.py --to-transpiler
    python3 tools/sync_transpiler.py --sync-newer
"""

import os
import sys
import shutil
import filecmp
import argparse
from pathlib import Path

# Paths relative to repo root
REPO_ROOT = Path(__file__).resolve().parent.parent

TRANSPILER_DIR = REPO_ROOT / "TRANSPILER"
GODOT_ADDON_DIR = REPO_ROOT / "godot_bdi_plugin" / "demo" / "addons" / "bdi_agent"

TRANSPILER_PYTHON_FILES = [
    "AgentSpeakToData.py",
    "Cpp_template.py",
    "Grammar.py",
    "Grammar.lark",
    "Transpiler.py",
]

def get_mappings():
    """
    Returns list of tuples (src_path, dst_path, is_dir) representing
    mapped files/directories between TRANSPILER and Godot addon.
    """
    mappings = []
    
    # 1. Transpiler python and lark files
    for fname in TRANSPILER_PYTHON_FILES:
        t_file = TRANSPILER_DIR / fname
        g_file = GODOT_ADDON_DIR / "transpiler" / fname
        mappings.append((t_file, g_file, False))
        
    # 2. Templates directory
    t_tpl = TRANSPILER_DIR / "templates"
    g_tpl = GODOT_ADDON_DIR / "transpiler" / "templates"
    mappings.append((t_tpl, g_tpl, True))
    
    # 3. CPP_LIB directory
    t_cpp = TRANSPILER_DIR / "CPP_LIB"
    g_cpp = GODOT_ADDON_DIR / "CPP_LIB"
    mappings.append((t_cpp, g_cpp, True))
    
    return mappings

def compare_dirs(dir1: Path, dir2: Path, ignore=None):
    """
    Recursively compares two directories.
    Returns (match: bool, differences: list[str])
    """
    if ignore is None:
        ignore = [".vscode", "__pycache__", "*.pyc"]
    
    diffs = []
    
    def _cmp(d1: Path, d2: Path):
        cmp = filecmp.dircmp(str(d1), str(d2), ignore=ignore)
        for f in cmp.left_only:
            diffs.append(f"Solo in {d1.name}: {f}")
        for f in cmp.right_only:
            diffs.append(f"Solo in {d2.name}: {f}")
        for f in cmp.diff_files:
            diffs.append(f"File differenti: {d1.name}/{f} != {d2.name}/{f}")
        for sub in cmp.common_dirs:
            _cmp(d1 / sub, d2 / sub)
            
    _cmp(dir1, dir2)
    return len(diffs) == 0, diffs

def check_consistency():
    print("=" * 65)
    print(" VERIFICA CONSISTENZA COPIE TRANSPILER & CPP_LIB")
    print("=" * 65)
    
    all_ok = True
    mappings = get_mappings()
    
    for t_path, g_path, is_dir in mappings:
        if is_dir:
            ok, diffs = compare_dirs(t_path, g_path)
            rel_t = t_path.relative_to(REPO_ROOT)
            rel_g = g_path.relative_to(REPO_ROOT)
            if ok:
                print(f" [OK] Directory coerente: {rel_t} == {rel_g}")
            else:
                all_ok = False
                print(f" [DISCORDANZA] Directory: {rel_t} != {rel_g}")
                for d in diffs:
                    print(f"    - {d}")
        else:
            rel_t = t_path.relative_to(REPO_ROOT)
            rel_g = g_path.relative_to(REPO_ROOT)
            if not t_path.exists() or not g_path.exists():
                all_ok = False
                print(f" [MANCANTE] File non trovato: {rel_t} o {rel_g}")
            elif filecmp.cmp(str(t_path), str(g_path), shallow=False):
                print(f" [OK] File coerente: {rel_t}")
            else:
                all_ok = False
                print(f" [DISCORDANZA] File differente: {rel_t} != {rel_g}")
                
    print("-" * 65)
    if all_ok:
        print("[SUCCESSO] Tutte le copie del transpiler e di CPP_LIB sono PERFETTAMENTE IDENTICHE.")
    else:
        print("[ATTENZIONE] Sono state rilevate discordanze. Esegui la sincronizzazione con:")
        print("   python3 tools/sync_transpiler.py --to-godot       (da TRANSPILER -> Godot)")
        print("   python3 tools/sync_transpiler.py --to-transpiler  (da Godot -> TRANSPILER)")
    print("=" * 65)
    return all_ok

def sync(source_to_dest: str):
    """
    Synchronizes files according to the selected direction:
    'to-godot', 'to-transpiler', or 'sync-newer'
    """
    print("=" * 65)
    print(f" AVVIO SINCRONIZZAZIONE: modalità '{source_to_dest}'")
    print("=" * 65)
    
    mappings = get_mappings()
    synced_count = 0
    
    for t_path, g_path, is_dir in mappings:
        if source_to_dest == "to-godot":
            src, dst = t_path, g_path
        elif source_to_dest == "to-transpiler":
            src, dst = g_path, t_path
        elif source_to_dest == "sync-newer":
            if is_dir:
                # For directories, sync individual files by timestamp
                for root, _, files in os.walk(str(t_path)):
                    if any(ign in root for ign in [".vscode", "__pycache__"]):
                        continue
                    for f in files:
                        p1 = Path(root) / f
                        rel = p1.relative_to(t_path)
                        p2 = g_path / rel
                        if not p2.exists() or p1.stat().st_mtime > p2.stat().st_mtime:
                            p2.parent.mkdir(parents=True, exist_ok=True)
                            shutil.copy2(str(p1), str(p2))
                            synced_count += 1
                        elif p2.stat().st_mtime > p1.stat().st_mtime:
                            shutil.copy2(str(p2), str(p1))
                            synced_count += 1
                continue
            else:
                if not g_path.exists() or t_path.stat().st_mtime >= g_path.stat().st_mtime:
                    src, dst = t_path, g_path
                else:
                    src, dst = g_path, t_path
        else:
            raise ValueError(f"Modalità non valida: {source_to_dest}")

        if is_dir:
            dst.parent.mkdir(parents=True, exist_ok=True)
            # Copy directory tree excluding pycache and vscode
            for root, dirs, files in os.walk(str(src)):
                if any(ign in root for ign in [".vscode", "__pycache__"]):
                    continue
                rel_root = Path(root).relative_to(src)
                target_root = dst / rel_root
                target_root.mkdir(parents=True, exist_ok=True)
                for file in files:
                    if file.endswith(".pyc") or file == ".DS_Store":
                        continue
                    s_file = Path(root) / file
                    d_file = target_root / file
                    if not d_file.exists() or not filecmp.cmp(str(s_file), str(d_file), shallow=False):
                        shutil.copy2(str(s_file), str(d_file))
                        print(f" -> Copiato: {s_file.relative_to(REPO_ROOT)} -> {d_file.relative_to(REPO_ROOT)}")
                        synced_count += 1
        else:
            dst.parent.mkdir(parents=True, exist_ok=True)
            if not dst.exists() or not filecmp.cmp(str(src), str(dst), shallow=False):
                shutil.copy2(str(src), str(dst))
                print(f" -> Copiato: {src.relative_to(REPO_ROOT)} -> {dst.relative_to(REPO_ROOT)}")
                synced_count += 1
                
    print("-" * 65)
    print(f"[COMPLETATO] File sincronizzati: {synced_count}")
    print("=" * 65)
    return True

def main():
    parser = argparse.ArgumentParser(description="Strumento di sincronizzazione e coerenza Transpiler / CPP_LIB")
    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument("--check", action="store_true", help="Verifica consistenza senza effettuare modifiche")
    group.add_argument("--to-godot", action="store_true", help="Sincronizza da TRANSPILER/ verso godot_bdi_plugin/")
    group.add_argument("--to-transpiler", action="store_true", help="Sincronizza da godot_bdi_plugin/ verso TRANSPILER/")
    group.add_argument("--sync-newer", action="store_true", help="Sincronizza in base al timestamp più recente")
    
    args = parser.parse_args()
    
    if args.check:
        ok = check_consistency()
        sys.exit(0 if ok else 1)
    elif args.to_transpiler:
        sync("to-transpiler")
    elif args.sync_newer:
        sync("sync-newer")
    else:
        # Default: --to-godot
        sync("to-godot")
        check_consistency()

if __name__ == "__main__":
    main()
