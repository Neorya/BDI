# VEsNA-ProC++ — Complete Defense Q&A Bank (40 Questions)

> **Usage tip:** Every answer is written in **simple, direct English** (2–3 sentences max) so you can say it aloud naturally without sounding memorized. Where relevant, the matching **Backup Slide (`O` in `index.html`)** is noted.

---

## 1. Motivation, Game AI & BDI Theory (Q1–Q6)

1. **When is BDI overkill compared to a Behavior Tree (BT) or FSM?**
   - *"For simple reactive enemies (e.g., patrol → chase → attack), an FSM or Behavior Tree is simpler and completely fine. BDI shines when NPCs need explicit beliefs about the world, long-term goals, dynamic replanning when plans fail, or multi-agent coordination via FIPA-KQML."*

2. **Why is the AI frame budget only 1.0–2.5 ms if a 60 FPS frame is 16.66 ms?**
   - *"Rendering takes roughly 8–10 ms, physics takes ~3 ms, and audio/engine overhead takes another 2–3 ms. That leaves only 1.0–2.5 ms for the entire AI subsystem — and at 120 FPS (8.33 ms total), the AI slice is even tighter."*

3. **How does BDI compare to GOAP (Goal-Oriented Action Planning) or Utility AI?**
   - *"GOAP searches an action graph at runtime, which can explode combinatorially; Utility AI scores actions numerically without explicit logical beliefs or multi-step plans. BDI uses pre-authored declarative plans (`AgentSpeak(L)`) matched against a logical Belief Base, giving predictable reactivity and white-box explainability."*

4. **How does VEsNA-ProC++ fit into UniGe's VEsNA / VEsNA-Pro / Regia ecosystem?**
   - *"Regia compiles high-level narrative specifications into AgentSpeak(L), which previously ran on Jason (JVM) over WebSockets in VEsNA and VEsNA-Pro. VEsNA-ProC++ replaces the JVM + WebSocket backend with native C++17 directly inside Godot 4."*

5. **Why use symbolic BDI instead of LLMs for game NPCs?**
   - *"LLMs take hundreds of milliseconds (or cloud calls), are non-deterministic, and cannot run for 1,000 NPCs at 60 FPS. Symbolic BDI runs in microseconds locally, is 100% deterministic, and can even act as the fast executive layer underneath an LLM for dialogue."*

6. **What is the real benefit of declarative AgentSpeak(L) for a game developer?**
   - *"Behavior is separated from engine plumbing: adding a new reaction (e.g., low-battery recharge or cooperative task claiming) means adding a single plan rule rather than rewiring a large state graph."*

---

## 2. AOT Transpiler & Compiler Design (Q7–Q13)

7. **Why did you write the transpiler in Python (Lark + Jinja2) instead of C++ or LLVM?**
   - *"Transpilation runs strictly ahead-of-time at build time, never at runtime, so Python's speed is more than enough (milliseconds per `.asl` file). Lark gives a clean declarative LALR(1) grammar, and Jinja2 generates readable, debuggable C++17 code."*

8. **Why LALR(1) instead of Earley or PEG? Did you hit grammar ambiguities?**
   - *"LALR(1) parses in deterministic linear time and immediately flags grammar conflicts at build time. AgentSpeak(L)'s syntax (triggers, contexts, bodies, Prolog terms) fits LALR(1) cleanly once operator precedence is specified."*

9. **What exactly does the Normalizer (Phase 3) do before C++ generation?**
   - *"It flattens `{ include(...) }` directives, replaces anonymous wildcards `_` with unique variables (`_anon_0`, `_anon_1`) so they never accidentally unify with each other, attaches default `[source(self)]` annotations, and separates Horn inference rules from facts."*

10. **Why generate a `switch(current_step)` state machine instead of C++20 coroutines or a bytecode VM?** *(Backup 5)*
    - *"We targeted C++17 for maximum compatibility with `godot-cpp` and compilers. A `switch(current_step)` has zero coroutine frame heap allocations, zero VM dispatch overhead, and makes step-by-step white-box debugging trivial."*

11. **What happens if a developer writes a syntax error in an `.asl` file?**
    - *"Lark catches it immediately during Phase 1 and reports the exact line, column, and unexpected token in the Godot Editor output panel before any C++ compilation starts."*

12. **How large is the generated C++ code, and does it slow down compilation?**
    - *"Each AgentSpeak plan becomes one small C++ class with a `check_context()` method and a `switch` in `execute_step()`. For typical agents (10–50 plans), it is a few hundred lines of C++ that compile in under a second."*

13. **Why don't `.add_plan`, `.remove_plan`, and `tellHow` work in VEsNA-ProC++? Could they be supported?**
    - *"Because plans are compiled ahead-of-time into C++ classes, there is no runtime parser/compiler inside the game binary. To support them in the future, one could add a small hybrid fallback interpreter only for dynamically injected plans while keeping static plans compiled."*

---

## 3. Native C++17 Runtime (`CPP_LIB`) & Logic Engine (Q14–Q21)

14. **Why didn't you embed SWI-Prolog? Couldn't you isolate agents using Prolog modules (`module:fact`)?**
    - *"We tested SWI-Prolog first, but its C++ foreign interface relies on global thread-local `PL_engine` state and a single shared Prolog stack/GC. Even with module namespaces, isolating 5,000 independent agents with deterministic RAII memory and zero C++↔Prolog marshalling overhead inside 60 FPS wasn't practical."*

15. **How does `ResolutionEngine` perform SLD resolution and backtracking without stack overflow?**
    - *"It uses an explicit heap-allocated stack of `ChoicePoint` frames instead of unbounded C++ recursion. Each `ChoicePoint` stores the remaining goal list, a snapshot of `UnionFind`, and the next candidate fact/rule index."*

16. **How do you implement Negation-as-Failure (`not p(X)`)?**
    - *"We invoke a nested SLD sub-query for `p(X)` under the current substitution: if the sub-query finds no proof, `not p(X)` succeeds without modifying bindings; if a proof exists, it fails and triggers backtracking."*

17. **Why use a 24-byte `std::vector<Node>` in `bdi::UnionFind` instead of `std::unordered_map`? What if a plan has 50 variables?**
    - *"An `unordered_map` takes >80 bytes plus heap buckets, making `ChoicePoint` snapshots slow. In BDI plans, 99% of contexts have 1–8 variables, so a flat `vector<Node>` fits in a single 64-byte L1 cache line and copies in nanoseconds — and if a plan has 50 variables, `std::vector` still grows dynamically and works correctly."*

18. **In `bdi::Term`, you use `std::shared_ptr<Literal>` — doesn't reference counting hurt performance or risk memory leaks (cycles)?**
    - *"Common numbers and short strings sit inline inside `std::variant` with zero heap allocation and zero refcounting. `shared_ptr` is only used for nested compound literals or `[Head|Tail]` lists, and because AgentSpeak terms are immutable trees (DAGs), reference cycles cannot form."*

19. **How does `BeliefBase` index beliefs for fast lookup?**
    - *"Beliefs are indexed by predicate functor (and arity), so checking `dirty(R)` or `battery(B)` only scans literals with that exact functor instead of the entire belief base."*

20. **How does plan failure recovery (`-!goal`) work in `bdi::Agent`?**
    - *"If a plan step returns `ExecutionStatus::FAILED`, `Agent::reasoningCycle()` removes the failed intention and posts a failure event `-!goal` (or `-?goal`) into the Event Queue so a recovery plan can handle it on the next cycle."*

21. **How do FIPA-KQML messages (`.send`) work between C++ agents?** *(Backup 6)*
    - *"All agents register in an in-process directory (`bdi::Agent::get_agent`). Calling `.send(Receiver, Performative, Content)` pushes a `bdi::Message` directly into the target agent's mutex-protected mailbox queue — supporting `tell`, `untell`, `achieve`, `askOne`, and broadcast with zero sockets."*

---

## 4. Godot 4 Integration & Demo (Q22–Q28)

22. **Why GDExtension instead of a Godot C++ engine module or an external WebSocket server?**
    - *"WebSockets add IPC serialization and network jitter; engine modules force recompiling the entire Godot engine. GDExtension loads our `.so / .dll` directly into Godot's memory space via the C ABI without recompiling Godot."*

23. **How do `BDIAgentNative` and `BDIActionHandle` work together?**
    - *"In `_ready()`, `BDIAgentNative` attaches `handle_env_action` as the `env_action_callback` of `bdi::Agent`. Whenever a plan hits an external action, `BDIAgentNative` creates a `Ref<BDIActionHandle>` holding the `bdi::Intention*` pointer and emits `environment_action(action, args, handle)` to GDScript; when Godot finishes animating, GDScript calls `handle.complete()`."*

24. **Why does a durative Godot action return `RUNNING` (on the same step) instead of `SUSPENDED`?**
    - *"In `Agent::reasoningCycle()`, `RUNNING` and `SUSPENDED` behave identically in round-robin scheduling (both keep the intention alive and yield to the next one). `SUSPENDED` is used for `.wait(ms)` timers before entering `execute_step()`, while durative Godot actions stay on the same `current_step` checking `is_action_completed()`."*

25. **What happens if a GDScript developer forgets to call `handle.complete()` or `fail()`?**
    - *"Only that specific intention stays waiting on its current step without freezing Godot's 60 FPS loop or blocking other intentions. Adding an optional timeout watchdog on `BDIActionHandle` is a straightforward next improvement."*

26. **If `cycles_per_frame = 1`, doesn't a 10-step internal plan take 10 frames (166 ms) to finish?**
    - *"Yes at `cycles_per_frame = 1`, which is why `cycles_per_frame` is exposed as an `@export` Inspector property on `BDIAgentNode` — developers can raise it (e.g., 5–10) whenever they want multi-step deliberation inside a single frame."*

27. **Does the live White-Box BDI Inspector hurt 60 FPS performance?**
    - *"No — in the demo it only queries `get_beliefs_list()` and `get_intentions_list()` for UI display when the Inspector is visible, and in release builds it has zero overhead because nothing calls those getters."*

28. **Is VEsNA-ProC++ thread-safe? How would you parallelize 5,000 agents in Godot?**
    - *"Currently all agents step sequentially on Godot's main `_process()` thread, so there are zero data races on the SceneTree. `bdi::Agent`'s event queue and mailbox already use `std::mutex` locks, so a worker thread pool can run `reasoningCycle()` in parallel and flush `environment_action` signals back to the main thread via Godot's `call_deferred()`."*

---

## 5. Benchmarks, Methodology & Statistics (Q29–Q35)

29. **Does `p95` make sense with only `R = 10` runs? And why is `p95 > μ + σ`?** *(Backup 1)*
    - *"Statistically you are right: with 10 runs, `p95` interpolates between the 9th and 10th slowest runs, so it acts as an observed near-worst-case rather than a tight asymptotic percentile (chosen to keep 3,400 total runs tractable). And `μ + σ` only covers ~84.1% of samples, while `p95` sits around `μ + 1.645σ`, so `p95 > μ + σ` is mathematically expected."*

30. **How did you get 3,400 measured runs?**
    - *"17 benchmark sub-tests × 10 swarm sizes (1 to 5,000 agents) × 2 engines (VEsNA-ProC++ and Jason 3.3.0) × 10 measured runs = 3,400 measured runs, plus 5 discarded warm-up runs per configuration (5,100 total executions)."*

31. **Was the benchmark comparison against Jason 3.3.0 truly fair?**
    - *"Yes — we actually gave Jason its best-case setup: we removed OS thread pools, pre-parsed `.asl` files in memory, disabled sockets/logging/Mind Inspector via `FastEnvAgArch`, and ran 5 warm-ups so Java's C2 JIT compiled hot loops before timing. In a real game with sockets and threads, our advantage would be even larger."*

32. **Why are C++ and Java close (~1×) on SLD guard (`WB1.4`) and KQML flood (`WB3.4`) at 5,000 agents?** *(Backup 2 & 3)*
    - *"After warm-up, Java's C2 JIT compiles tight loops into native machine code, and string/map lookups cost similarly in both languages. Even there, C++ still wins on tail predictability, >3× lower RAM, and zero GC pauses."*

33. **How did you measure heap memory fairly between C++ and the JVM?**
    - *"We measured the live heap delta before and after spawning the swarm: `mallinfo2().uordblks` in C++ vs. `Runtime.totalMemory() - freeMemory()` in Java right after forcing `System.gc()` so only live retained objects were counted."*

34. **How reproducible are your benchmark numbers across different machines or runs?**
    - *"Memory ratios are stable to the first decimal across runs. Timings vary by roughly ±20% on large swarms (and up to 2× on tiny `N ≤ 10` where a run lasts only a few microseconds), which is why we treat speedups near 1× as parity."*

35. **Why did you run the benchmarks in standalone C++/Java harnesses instead of inside Godot 4?**
    - *"Running standalone isolates pure BDI reasoning time and heap memory from Godot's rendering/physics noise and enables an exact 1-to-1 comparison against Jason (which cannot run in-process inside Godot)."*

---

## 6. Languages, Verification & Portability (Q36–Q40)

36. **Why C++17 instead of C# (which Unity and Godot both support, with `struct`/`Span<T>`)?** *(Backup 5)*
    - *"C# `struct` and `Span<T>` reduce GC for flat numeric data, but BDI agents dynamically manipulate beliefs, nested terms, strings, and substitutions — which still allocate on the managed heap and trigger GC. C++17 gives deterministic RAII and native GDExtension/Unreal integration."*

37. **Why C++17 instead of Rust?** *(Backup 5)*
    - *"Rust is a strong alternative for memory safety and zero-GC performance, but C++17 has the official first-party `godot-cpp` GDExtension bindings and native Unreal Engine compatibility."*

38. **How did you verify that transpiled C++ agents are semantically equivalent to Jason?**
    - *"We ran an equivalence test suite covering unification, backtracking, Horn rules, NAF, `-!goal` failure recovery, and FIPA-KQML `.send` using the exact same `.asl` files in both Jason 3.3.0 and VEsNA-ProC++, verifying matching traces and final beliefs."*

39. **How hard is it to port VEsNA-ProC++ to Unreal Engine or Unity?** *(Backup 6)*
    - *"Because `CPP_LIB` and the transpiled plans contain zero Godot headers and only fire a generic `env_action_callback`, porting to Unreal Engine (native C++) or Unity (native DLL via P/Invoke) only requires rewriting the thin 2-class adapter."*

40. **If you had 6 more months, what would you improve first?**
    - *"First, a multi-core worker pool to parallelize `reasoningCycle()` across CPU cores; second, full end-to-end integration with Regia in a 3D Godot game; and third, optional timeouts on `BDIActionHandle` plus a `R = 100+` tail-latency benchmark suite."*
