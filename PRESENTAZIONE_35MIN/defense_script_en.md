# Master's Thesis Defense Script (English — 30–35 Minutes)

**Title:** *VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler*  
**Candidate:** Francesco Matano  
**Paired Slides:** `presentation_vesnapro_cpp_en.pdf` (**33 main slides + 2 backup slides = 35 slides**)

> **Pacing Tip:** Total target duration is **32–35 minutes** (including ~2 minutes for an optional Godot 4 clip/demo at Slide 20). In Section 5 (Slides 23–31), each experiment block introduces the **design and key numbers first**, so you can walk through the following charts quickly (~25–35 seconds per chart) just pointing out the visual trends.

---

## Slide 1 — Title Slide (`~0:30`)
*"Good morning everyone, and thank you to the committee for being here. Today I am presenting my Master's thesis, titled **VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler**, supervised by Professors Davide Ancona, Viviana Mascardi, and Fabio Casale, with Professor Giovanni Lagorio as examiner."*

## Slide 2 — Agenda (`~0:40`)
*"Here is the roadmap for the next 30 to 35 minutes. First, I will introduce the context of real-time game AI and why traditional BDI interpreters struggle to meet game-engine frame budgets. Second, I will walk through our Ahead-Of-Time transpiler pipeline. Third, I will discuss our architectural pivot away from embedded SWI-Prolog and the design of our native C++17 runtime, `CPP_LIB`. Fourth, we will see the Godot 4 integration via GDExtension and our 2D multi-agent case study. Finally, I will present our 3,400-run empirical evaluation against Jason 3.3.0, followed by conclusions and future work."*

---

## Section 1 — Context & Motivation (`~4:30`)

### Slide 3 — Classical Game AI & The Frame Budget (`~1:15`)
*"In the commercial video game industry, NPC intelligence relies almost exclusively on four reactive or propositional paradigms: **Finite State Machines**, which transition in $\mathcal{O}(1)$ but suffer from quadratic $\mathcal{O}(n^2)$ edge explosion; **Behavior Trees**, which are modular but lack persistent symbolic memory; and planners like **GOAP** and **HTN**."*

*"All of these architectures are shaped by one hard real-time constraint, shown in the bar at the bottom: at **60 frames per second**, an entire frame lasts only **16.66 milliseconds**—and **8.33 milliseconds** at 120 FPS. Once rendering, physics, and audio take their share, the entire AI subsystem is left with just **1.0 to 2.5 milliseconds per frame**, with zero tolerance for stalls. Yet, when we want NPCs capable of emergent storytelling and persistent beliefs, the **BDI (Belief–Desire–Intention)** paradigm and **AgentSpeak(L)** are far more expressive. Our mission is to bring cognitive BDI inside this 1.0–2.5 ms window."*

### Slide 4 — The UniGe Research Ecosystem (`~1:05`)
*"This thesis builds directly on an established research line here at DIBRIS. Previous works—**VEsNA** and **VEsNA-Pro**—executed BDI minds in **Jason** on the JVM and connected them to Unity or Godot over WebSockets and JSON. More recently, **Regia** introduced a high-level narrative DSL for game designers that compiles down to **AgentSpeak(L)**."*

*"**VEsNA-ProC++** closes the execution gap: it replaces the JVM and network bridge by compiling AgentSpeak(L) **Ahead-Of-Time** into native C++17 running directly inside **Godot 4**."*

### Slide 5 — The JVM & IPC Bridge Bottleneck (`~1:15`)
*"Why can't Jason meet real-time game-loop budgets? As shown here, there are four structural bottlenecks:*
The main jason problem is that is write in java. 
It'seems to be a very small and not very effective decision but inside the game industry 

1. ***Stop-The-World Garbage Collection pauses**, triggered by continuous heap allocation of transient unifiers, literals, and AST nodes;*
2. ***Runtime AST interpretation**, traversing object graphs on every reasoning cycle;*
3. ***OS thread contention**, because Jason's multi-threaded agent model conflicts with Godot's synchronous `_process(delta)` main loop; and*
4. ***Textual IPC serialization** over sockets (JSON/WebSocket), adding latency and copying overhead on every perception and action."*

### Slide 6 — Research Questions (`~0:55`)
*"This leads to three core research questions:*
1. ***Semantic Fidelity & AOT Compilation:** Can we compile AgentSpeak(L)'s operational semantics ahead-of-time into typed C++17 state machines with no runtime VM?*
2. ***Real-Time Determinism & Frame Budget:** Can a native C++17 runtime eliminate GC stalls and stay inside the 1.0–2.5 ms AI frame slice?*
3. ***Data-Oriented Scalability:** What throughput and memory gains do we achieve by combining contiguous memory layouts and Union-Find unification against Jason 3.3.0 up to 5,000 agents?"*

---

## Section 2 — AOT Transpiler Pipeline (`~3:30`)

### Slide 7 — Ahead-Of-Time Transpiler Pipeline (`~1:05`)
*"Let's look at the Python-to-C++17 transpiler. All parsing, analysis, and code generation happen **at build time** across four deterministic stages:*
1. *A **Lark LALR(1) parser**, running in linear $\mathcal{O}(n)$ time without backtracking;*
2. *A typed **AST** data model;*
3. *A **Normalizer** that expands `include` directives, renames anonymous wildcards, injects `[source(self)]` annotations, and flattens Horn rules; and*
4. *A **Jinja2 synthesis** stage that emits clean C++17 code for either a standalone binary or a **Godot 4 GDExtension**."*

### Slide 8 — Coroutine-Like Plan Compilation (1/2) (`~1:30`)
*"Here is the core compilation pattern. On the left, we have a standard AgentSpeak(L) plan with a trigger, context guard, and sequential body (`move_to`, `clean_room`, belief deletion, and a sub-goal). On the right is the synthesized C++17 `bdi::Plan` subclass: the plan body is lowered into a **`switch(step)`** state machine inside `execute_step()`. Each statement becomes a `case`. For durative external actions like `move_to(R)`, the generated code checks the asynchronous action state and yields cleanly without ever blocking the thread."*

### Slide 9 — Coroutine-Like Plan Compilation (2/2) (`~0:55`)
*"This compilation model gives us three key properties for real-time games:*
1. ***1 Step per Tick:** Every call advances the intention by at most one instruction, bounding per-frame cost;*
2. ***Non-Blocking `SUSPENDED`:** Multi-frame actions immediately yield control back to the game loop; and*
3. ***Zero Runtime Interpreter:** There is no VM and no AST traversal at runtime—only native compiled C++17."*

---

## Section 3 — Architectural Pivot & Native C++17 Runtime (`~8:30`)

### Slide 10 — Architectural Pivot: Why Not Embedded SWI-Prolog? (`~1:25`)
*"Before writing our own C++17 inference engine, we explored an appealing shortcut: embedding **SWI-Prolog (`libswipl`)** in C++ to handle unification and SLD resolution."*

*"We discarded that prototype for three concrete reasons: first, it still relied on an external WAM and Prolog's own garbage collector; second, crossing the C++/Prolog boundary required continuous term and string marshaling; and third, shipping `libswipl` as an external dynamic library complicated cross-platform Godot deployment. In short, embedding SWI-Prolog merely moved the bottleneck from the JVM to the Prolog WAM. That prompted a full redesign into a **header-only**, zero-dependency C++17 core: `CPP_LIB`."*

### Slide 11 — Engineering Challenges & Architectural Choices (`~1:25`)
*"Building `CPP_LIB` from scratch surfaced three concrete engineering challenges, each resolved by a targeted architectural choice:*
1. *Recursive SLD risked **C++ stack overflows** on deep graphs $\to$ we replaced it with an **iterative `ChoicePoint` stack**;*
2. *Multi-frame physical actions would **block the main game loop** $\to$ we solved this with **`switch(step)` + `BDIActionHandle`**; and*
3. *OOP virtual hierarchies caused **vtable and heap fragmentation** $\to$ we adopted **inline `std::variant` + deterministic RAII**."*

### Slide 12 — Native C++17 Runtime — Execution Layer (`~0:55`)
*"Here is the high-level execution layer of `CPP_LIB`. `bdi::Agent` is the central coordinator: it ingests perceptions and FIPA-KQML mail (automatically stamping `[source(Sender)]`), dispatches events from the `Event` queue, matches compiled plans in the `Plan` library, and steps active `Intention` fmi rames."*

### Slide 13 — Native C++17 Runtime — Logic & Inference Layer (`~1:15`)
*"On the inference side, `bdi::BeliefBase` indexes facts by functor and arity, reducing candidate lookup from $\mathcal{O}(B)$ to $\mathcal{O}(\log K + M)$. Context queries are evaluated by `ResolutionEngine`, which runs **iterative SLD** over Horn rules and Negation as Failure. Whenever multiple clauses match, it pushes a `ChoicePoint`—storing the next clause index, remaining goals, and a fast 24-byte `UnionFind` snapshot—enabling instant backtracking with zero C++ recursion."*

### Slide 14 — Data-Oriented Memory Layout (`~1:10`)
*"From a memory perspective, traditional OOP/JVM engines scatter boxed numbers and strings across the heap with vtable pointers and GC overhead. In VEsNA-ProC++, `bdi::Term` uses `std::variant` to store numbers, short strings (via Small String Optimization), and variables **inline by value**. Only nested compound literals use immutable `std::shared_ptr<const Literal>`, ensuring cheap copies and deterministic **RAII** deallocation."*

### Slide 15 — 24-Byte `bdi::UnionFind` Unification (`~1:10`)
*"To highlight the unifier optimization: while `std::unordered_map` spilled across multiple cache lines and allocated heap buckets on every choice point, our final `bdi::UnionFind` is a contiguous `std::vector<Node>` of just **24 bytes**. Since a typical plan has 1 to 8 variables, the entire structure fits inside a **single 64-byte L1 cache line**. A linear scan in L1 beats hashing, and iterative path compression achieves $\mathcal{O}(n\alpha(n))$ unification."*

### Slide 16 — Deterministic `Agent::reasoningCycle()` (`~1:10`)
*"Putting it all together, `Agent::reasoningCycle()` executes three bounded phases on every frame tick: **1. Ingestion** of percepts and KQML mail, **2. Deliberation** to select an applicable plan via `match()` and `check_context()`, and **3. Stepping** a single instruction via `execute_step()`, immediately yielding back to Godot."*

---

## Section 4 — Godot 4 Integration & Case Study (`~4:45`)

### Slide 17 — Godot 4 Bridge via GDExtension (`~0:55`)
*"To embed VEsNA-ProC++ inside Godot 4 with **zero IPC**, we expose `BDIAgentNative` through **GDExtension**. The node lives directly in Godot's SceneTree and invokes `reasoningCycle()` synchronously inside `_process(delta)`, sharing the exact same memory space as the engine."*

### Slide 18 — Non-Blocking Durative Actions (`BDIActionHandle`) (`~1:10`)
*"Multi-frame actions work asynchronously via `BDIActionHandle`. On **Frame $t$**, `execute_step()` emits the `environment_action` signal with an attached handle and returns **`SUSPENDED`**. During **Frames $t+1 \dots t+k$**, GDScript smoothly animates the NPC at 60 FPS while BDI polls a boolean flag in $\mathcal{O}(1)$. On **Frame $t+k+1$**, GDScript calls `handle.complete()` (or `handle.fail()`), and the plan resumes seamlessly at `step + 1`."*

### Slide 19 — Zero-Terminal Godot 4 Editor Plugin (`~0:40`)
*"To make this workflow accessible to game designers, we built a native Godot 4 editor plugin: a single **`Transpile ASL`** button in the toolbar triggers the entire transpilation and compilation pipeline with zero terminal commands."*

### Slide 20 — 2D Multi-Agent Case Study (`~2:00` — optional short video/demo)
*"We validated the full pipeline in a 2D multi-agent Godot 4 arena with two custom AgentSpeak(L) robots inspired by the classic cleaning-robot domain: `cleaner_robot.asl` and `smart_robot.asl`. They patrol rooms, react to dirt perceptions, manage battery recharge via durative actions, and are monitored live through a **White-Box BDI Inspector** at a steady **60 FPS**."*

---

## Section 5 — Empirical Evaluation (`~7:30`)

### Slide 21 — Experimental Setup & Conditions (1/2) (`~0:55`)
*"Now let's move to the empirical evaluation, run on an x86\_64 Linux machine with an Intel Core i7-12700H. We compare **VEsNA-ProC++** compiled with `GCC -O3 -DNDEBUG -std=c++17` against **Jason 3.3.0** on **OpenJDK 25 LTS** (HotSpot C2 JIT, G1GC). Our suite spans 17 sub-tests across 10 population sizes from $N = 1$ to $5{,}000$ agents, repeated over 10 independent runs plus 5 warm-ups—totaling **3,400 runs** of wall-clock latency and live heap delta."*

### Slide 22 — Experimental Setup & Conditions (2/2) (`~1:20`)
*"Crucially, how did we ensure a fair 1-to-1 comparison against Jason? Out of the box, Jason uses OS thread pools, disk parsing, sockets, and a GUI inspector. To avoid unfairly penalizing Jason, we built paired harnesses (`multi_agent_bench.cpp` and `MultiAgentBench.java`) with three equivalence controls that **deliberately favor Jason**:*
1. ***Sync Tick:** No OS thread pools—we invoke `ts.reasoningCycle()` directly in a single-threaded loop identical to `agent.step()`;*
2. ***Zero Disk I/O:** All `.asl` templates are pre-parsed once (`initTemplates()`) and cloned in memory before timers start; and*
3. ***Zero IPC:** We use an in-memory mock (`FastEnvAgArch`), disabling sockets, logging, and Mind Inspector, with JIT warm-up and `System.gc()` before every run.*

*Therefore, all reported speedups represent a conservative baseline favoring Jason: in a real networked game deployment, the gap in favor of VEsNA-ProC++ would be even larger."*

### Slide 23 — WB1: Experiment Design & Key Results (`~1:00`)
*"In **Workbench 1**, we test four isolated reasoning phases (`WB1.1–1.4`) plus a realistic mixed game frame (`WB1.5`: 20% new events, 30% plan steps, 50% idle). The headline results: at **1,000 agents**, VEsNA-ProC++ completes a mixed tick in **1.035 ms**—comfortably inside the 1.50 ms AI slice, whereas Jason takes 1.748 ms. At **5,000 agents**, our **p95 tail latency is 4.992 ms**, which is **2.5× tighter** than Jason's 12.555 ms. On plan stepping (`WB1.3`), C++ is **4.7× to 67× faster**, while on `WB1.4` (SLD+NAF) at $N=5{,}000$ Java reaches ~1× parity thanks to HotSpot C2 JIT warm-up."*

### Slide 24 — WB1.5: Real-Time Frame Budget Scaling (`~0:30`)
*"You can see this clearly in the `WB1.5` scaling plot: VEsNA-ProC++ stays well below both the 60 FPS and 120 FPS ceilings all the way to 5,000 agents, with clean linear $\mathcal{O}(N)$ scaling and very tight variance."*

### Slide 25 — WB1.1–WB1.4: Isolated Reasoning Phases (`~0:25`)
*"And here is the per-phase breakdown across `WB1.1` through `WB1.4`, showing both our strong gains on compiled plan stepping and our transparent parity on warmed-up deductive loops."*

### Slide 26 — WB2: Experiment Design & Key Results (`~0:45`)
*"In **Workbench 2**, we measure live heap memory deltas (`mallinfo2()` in C++ vs. post-GC live heap in Java) and swarm instantiation time. Thanks to contiguous `std::variant` layouts, VEsNA-ProC++ uses **3.6× less heap** for idle swarms and **3.1× less heap** for active swarms, while instantiating 5,000 agents **15.5× faster** with instant RAII cleanup."*

### Slide 27 — WB2: Heap Memory Footprint & RAII (`~0:25`)
*"The `WB2` plot confirms this predictable linear memory growth versus the steeper JVM object-graph footprint."*

### Slide 28 — WB3–WB5: Experiment Design & Key Results (`~0:55`)
*"Finally, **Workbenches 3 through 5** stress-test the engines with 25,000 beliefs, 6-hop recursive SLD, 50-plan scans, KQML flooding, nested unification, 10 sensory updates per frame, and 5-stack round-robin intentions. At $N = 5{,}000$, VEsNA-ProC++ achieves **6.5×** on 6-hop SLD (`WB3.2`), **4.1×** on 50-plan scan (`WB3.3`), **6.6×** on percept churn (`WB5.1`), and **13.7×**—up to **147×** at small $N$—on multi-intention scheduling (`WB5.2`)."*

### Slide 29 — WB3: Cognitive Stress Scaling (`~0:20`)
*"Here is the `WB3` cognitive stress scaling curve, highlighting the gap on deep iterative SLD and compiled plan scanning."*

### Slide 30 — WB4 & WB5: Unification, Churn & Multi-Intention (`~0:20`)
*"And here are `WB4` and `WB5`, showing the consistent advantage of flat belief storage and zero-copy intention stepping."*

### Slide 31 — Global Speedup Overview (WB1–WB5) (`~0:35`)
*"This summary chart aggregates speedups across all five workbenches: the largest gains occur precisely where native C++17 eliminates JVM heap allocation and AST interpretation."*

---

## Section 6 — Conclusions & Future Work (`~2:15`)

### Slide 32 — Conclusions & Current Boundaries (`~1:15`)
*"To conclude, VEsNA-ProC++ answers all three research questions: full AOT compilation of AgentSpeak(L) into C++17 with zero VM (RQ1), deterministic zero-GC execution within real-time frame budgets (RQ2), and major speedups and memory savings up to 5,000 agents (RQ3).*

*We also clearly acknowledge three current boundaries: the plan library is static at build time (no runtime `.add_plan` or `tellHow`), calling `handle.complete()` or `fail()` is the host developer's explicit responsibility in Godot, and an end-to-end port of a full pre-existing VEsNA-Pro / Regia narrative game remains to be completed."*

### Slide 33 — Future Work & Q&A (`~1:00`)
*"Looking ahead, the architecture naturally opens three future directions: scaling to tens of thousands of agents via multi-core parallelization on Godot's **`WorkerThreadPool`**, adopting **C++20 Coroutines (`co_await`)** directly over `BDIActionHandle`, and completing an end-to-end VEsNA-Pro / Regia game integration.*

*Thank you very much for your attention—I am happy to answer your questions."*

---

## Q&A Cheat Sheet (Quick Answers for Committee Questions)

1. **"Why is `p95` greater than $\mu + \sigma$ in Table 8.2?"** *(Jump to **Slide 34 — Backup 1**)*
   - $\mu \pm \sigma$ is one standard deviation (roughly p84 under normality), whereas p95 sits around $\mu + 1.645\sigma$. Moreover, with $R = 10$ runs, `np.percentile(..., 95)` interpolates between the two slowest runs, acting as a near-worst-case indicator.
2. **"How do theoretical complexities compare across Game AI paradigms?"** *(Jump to **Slide 35 — Backup 2**)*
   - Show the taxonomy table: VEsNA-ProC++ is the only framework combining FOL AgentSpeak(L), $\mathcal{O}(n\alpha(n))$ Union-Find unification, zero GC, and zero IPC.
3. **"Why does C# work well in Unity/Godot despite having a .NET GC similar to Java's?"**
   - Four reasons: (1) Unity/Godot's engine core (rendering, physics) is still native C++; (2) C# supports user-defined value types (`struct`), `ref`/`in`, `stackalloc`, and `Span<T>` for zero-allocation hot paths; (3) when managed C# GC *does* spike in heavy simulations, Unity bypasses it via Burst/DOTS/ECS (`NativeArray<T>`); and (4) C# runs in-process, whereas Jason combines an allocation-heavy symbolic interpreter with a separate JVM and IPC bridge.
4. **"Why did Java reach ~1× parity on `WB1.4` and `WB3.4` at $N=5{,}000$?"**
   - Once OpenJDK 25's HotSpot C2 JIT warms up on tight repetitive loops, it compiles hot loops to native code, and string/map operations have comparable asymptotic cost. Even there, C++ retains decisive advantages in tail latency (`p95`), variance, 3× smaller heap, and zero GC stalls.
5. **"Were `cleaner_robot.asl` and `smart_robot.asl` taken from Jason's examples?"**
   - No, they were authored ad hoc for this thesis—inspired by the classic cleaning-robot domain—specifically to test multi-frame durative actions (`move_to`, `clean_room`, `recharge`), NAF guards, and battery management over Godot's `BDIActionHandle`.
