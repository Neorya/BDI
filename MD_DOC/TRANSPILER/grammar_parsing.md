# Pipeline di Transpilazione AOT: Da AgentSpeak(L) a C++17

In **VEsNA-ProC++**, la trasformazione da AgentSpeak(L) (`.asl`) a C++17 avviene interamente **Ahead-Of-Time (AOT)** a build-time, eliminando completamente il parsing e l'interpretazione dell'AST a runtime.

---

## 1. I 4 Stadi della Pipeline Python (`TRANSPILER/`)

```
*.asl  ──▶  [1. Grammar.py]  ──▶  [2. AgentSpeakToData.py]  ──▶  [3. Transpiler.py]  ──▶  [4. Cpp_template.py]  ──▶  C++17
             Lark LALR(1)          Typed Python AST               Normalizer & IR           Jinja2 Synthesis          (Standalone / Godot)
```

1. **Stadio 1 — `Grammar.py` + `Grammar.lark` (Parsing `LALR(1)` in $\mathcal{O}(n)$):**
   * Usa la libreria **Lark** in modalità `LALR(1)` (bottom-up deterministico senza backtracking, tempo lineare $\mathcal{O}(n)$ sul numero $n$ di token).
   * Riconosce credenze iniziali, regole di Horn (`Head :- Body.`), trigger (`+!g`, `-!g`, `+b`, `-b`, `+?g`), contesti booleani/relazionali con NAF (`not`), annotazioni `[source(...)]`, liste `[H|T]` e direttive `{ include("...") }`.
2. **Stadio 2 — `AgentSpeakToData.py` (Abbassamento ad AST tipizzato):**
   * Visita il parse tree di Lark tramite un `Transformer` e lo converte in dizionari Python strutturati e puliti (rimuovendo punteggiatura sintattica superflua).
3. **Stadio 3 — `Transpiler.py` (Normalizzazione Semantica & IR):**
   * **Espansione ricorsiva degli `include`:** risolve le direttive `{ include("file.asl") }` a build-time.
   * **Rinomina delle wildcard `_`:** converte ogni variabile anonima `_` in un identificatore univoco (`__anon_k`) per evitare collisioni durante l'unificazione.
   * **Iniezione `[source(self)]`:** timbra automaticamente le credenze iniziali dichiarate nel file `.asl`.
   * **Appiattimento delle regole di Horn (`flatten_rule_body`):** normalizza congiunzioni annidate in liste lineari di `bdi::Literal` pronte per `bdi::ResolutionEngine`.
4. **Stadio 4 — `Cpp_template.py` + Template Jinja2 (`templates/*.j2`):**
   * Sintetizza sottoclassi C++17 di `bdi::Plan` (`Plan_template.j2`) con `match()`, `check_context()`, `execute_step()` (`switch(step)`) e `clone()`.
   * Supporta due target di generazione:
     * **Standalone (`Main_template.j2`):** eseguibile C++17 per simulazioni headless e benchmark.
     * **Godot 4 (`--godot`, `GDAgent_template.j2` + `GDRegister_template.j2`):** sorgenti C++17 pronti per la compilazione SCons della GDExtension.

---

## 2. Compromesso Architetturale della Compilazione AOT
Compilare i piani staticamente in classi C++17 elimina completamente l'interprete AST e porta speedup fino a **67.1×** nello stepping dei piani (`WB1.3`). Il compromesso consapevole è l'assenza di meta-programmazione dinamica a runtime (primitive come `.add_plan` o `tellHow`), accettabile nei videogiochi commerciali dove i comportamenti degli NPC sono definiti a design-time.
