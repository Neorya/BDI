# Easy English Defense Script (30–35 Minutes)

**Title:** *VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler*  
**Candidate:** Francesco Matano  
**Slides:** `presentation_vesnapro_cpp_en.pdf` (**37 main slides + 4 backup slides**)

> **How to use this script:** The sentences are short, direct, and easy to say out loud. You don't need to memorize every word, just follow the flow of each slide!

---

## Slide 1 — Title Slide (`~0:30`)
*"Good morning everyone, and thank you for being here. Today I will present my Master's thesis: **VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler**. My advisors are Professors Davide Ancona, Viviana Mascardi, and Fabio Casale, and my examiner is Professor Giovanni Lagorio."*

## Slide 2 — Agenda (`~0:40`)
*"Here is the roadmap for my talk, structured like a BDI agent lifecycle. First, in **Perceive**, I will explain the limits of classic game AI and why BDI is not yet used in real-time games. Second, in **Compile**, I will show how our ahead-of-time transpiler works. Third, in **Reason**, I will explain why we built our own C++17 runtime instead of using SWI-Prolog. Fourth, in **Act**, I will show the Godot 4 integration and our 2D robot demo. Fifth, in **Verify**, I will present our benchmarks against Jason 3.3.0. Finally, in **Evolve**, I will close with conclusions and future work."*

---

## Section 1 — Context & Motivation (`+!perceive`, `~5:00`)

### Slide 3 — Classical Game AI (1/2): Finite State Machines (`~0:40`) *(2 clicks)*
*"In video games, NPC AI usually relies on two classic paradigms. First, **Finite State Machines (FSM)**, shown on the left.*
- *(Click 1)* *Their strength is that they are simple, fast, predictable, and easy to implement on small NPCs.*
- *(Click 2)* *However, as behaviors grow, the number of states and transitions explodes into brittle spaghetti logic, with no explicit goals or memory."*

### Slide 4 — Classical Game AI (2/2): Behavior Trees (`~0:40`) *(2 clicks)*
*"The second paradigm is **Behavior Trees (BT)**, shown on the left.*
- *(Click 1)* *They are modular, visual, reusable, and the industry standard for reactive game AI.*
- *(Click 2)* *Still, the tree has to be re-traversed from the root on every tick, and it is hard to express long-term goals, clean interrupts, or structured world memory."*

### Slide 5 — Why BDI NPCs — And Why Not Yet? (`~0:30`) *(2 clicks)*
- *(Click 1 — read the 3 boxes one by one)*
  - **Beliefs:** *"So why use **BDI** for game NPCs? First, **Beliefs**: the NPC has a clear memory of the world, like knowing its battery is at 80%."*
  - **Desires & Intentions:** *"Second, **Desires and Intentions**: the NPC has goals, and if an emergency happens, it can pause its plan and resume it later."*
  - **Plans & FIPA-KQML:** *"Third, **Plans and messages**: to add a new behavior, you just add a new rule, and NPCs can talk to each other."*
- *(Click 2 — red box)* *"Then why don't games use BDI yet? Because tools like Jason run on Java, with Garbage Collection pauses, a runtime interpreter, and slow external bridges."*

### Slide 6 — The Real-Time Constraint: Game Frame Budgets (`~0:35`) *(2 clicks)*
- *(Click 1)* *"Why is that a deal-breaker for games? Because at **60 FPS**, an entire frame lasts only **16.66 ms** (and **8.33 ms** at 120 FPS). Rendering and physics take most of that time, leaving only **1.0 to 2.5 ms** for the entire AI."*
- *(Click 2)* *"So our mission is clear: run **Cognitive BDI** inside this **1.0–2.5 ms** window with **zero GC pauses**."*

### Slide 5 — The UniGe Research Ecosystem (`~0:55`)
*"This work continues a research line here at DIBRIS. Earlier projects, **VEsNA** and **VEsNA-Pro**, ran BDI agents in **Jason** on the Java Virtual Machine and connected them to Unity or Godot via WebSockets. More recently, **Regia** added a high-level language for game designers that compiles into **AgentSpeak(L)**.*

***VEsNA-ProC++** replaces the Java and network layer. We compile AgentSpeak(L) directly into native C++17 code that runs inside **Godot 4**."*

### Slide 6 — The JVM & IPC Bridge Bottleneck (`~1:05`)
*"To summarize why Jason cannot meet hard real-time game constraints, there are four main bottlenecks:*
1. ***Garbage Collection pauses:** Jason creates many temporary Java objects, causing sudden Stop-The-World pauses;*
2. ***Runtime interpretation:** Jason traverses syntax trees on every cycle;*
3. ***Thread conflicts:** Jason uses OS threads, which clash with Godot's single main loop; and*
4. ***Network IPC:** Sending JSON messages over sockets between Java and C++ adds extra delay on every perception and action."*

### Slide 7 — Research Questions (`~0:50`)
*"So my thesis answers three main questions:*
1. *Can we compile AgentSpeak(L) ahead-of-time into C++17 state machines with no runtime virtual machine?*
2. *Can a native C++17 engine remove GC pauses and stay inside the 1.0–2.5 ms AI frame budget?*
3. *How much faster and lighter is it compared to Jason 3.3.0 with up to 5,000 agents?"*

---

## Section 2 — AOT Transpiler Pipeline (`+!compile`, `~3:30`)

### Slide 8 — Ahead-Of-Time Transpiler Pipeline (`~1:00`) *(3 clicks)*
*"Let's look at our Python transpiler. All the heavy work happens **at build time**, in four steps:*
- *(Click 1)* *First, **Lark** parses the `.asl` file in linear time and builds a typed Python **AST**.*
- *(Click 2)* *Next, the **Normalizer** expands `include` files, renames wildcards, adds `[source(self)]`, and flattens Horn rules, and **Jinja2** synthesizes standard C++17 code.*
- *(Click 3)* *Finally, we can compile that output either as a **standalone C++17 binary** or directly as a **Godot 4 GDExtension**."*

### Slide 9 — Coroutine-Like Plan Compilation (1/2) (`~1:25`)
*"Here is a real example. On the left is a normal AgentSpeak(L) plan: if a room is dirty and battery is above 30, move to the room, clean it, update beliefs, and inspect again. On the right is the generated C++17 code. The plan body becomes a **`switch(step)`** state machine inside `execute_step()`. Each instruction is one `case`. When an action like `move_to` takes multiple frames, the function returns `SUSPENDED` without blocking the game."*

### Slide 10 — Coroutine-Like Plan Compilation (2/2) (`~0:55`)
*"This gives us three big advantages:*
1. ***1 Step per Tick:** Each frame runs only one instruction, so the cost stays predictable;*
2. ***Non-Blocking `SUSPENDED`:** Long actions pause the plan without freezing the game loop; and*
3. ***Zero Runtime Interpreter:** There is no VM, just fast, compiled C++17 code."*

---

## Section 3 — Architectural Pivot & Native C++17 Runtime (`+!reason`, `~8:15`)

### Slide 11 — Architectural Pivot: Why Not Embedded SWI-Prolog? (`~1:20`)
*"At the beginning of the project, we tried a shortcut: embedding **SWI-Prolog (`libswipl`)** in C++ to handle logic and unification.*

*However, we dropped that prototype for three reasons: it still had an external VM and Prolog's own Garbage Collector; converting data between C++ and Prolog was slow; and shipping `libswipl` as an external library made Godot deployment harder. Basically, it just moved the problem from Java to Prolog. So we decided to build our own **header-only** C++17 engine with zero external dependencies: `CPP_LIB`. Let's see how `CPP_LIB` is structured inside."*

### Slide 12 — Native C++17 Runtime — Execution Layer (`~0:55`) *(3 clicks)*
*"First, here is the execution layer of `CPP_LIB`:*
- *(Click 1)* *`bdi::Agent` receives percepts and FIPA-KQML messages (automatically adding `[source(Sender)]`) inside `reasoningCycle()`.*
- *(Click 2)* *It processes the `Event` queue and checks the compiled `Plan` library.*
- *(Click 3)* *Finally, it steps the active `Intention` stack one `switch(step)` frame at a time. Now, when a plan needs to check its context against the agent's beliefs, it calls our second layer: the logic engine."*

### Slide 13 — Native C++17 Runtime — Logic & Inference Layer (`~1:10`)
*"Here is the logic layer. `bdi::BeliefBase` indexes facts by name and arity for fast lookup. `ResolutionEngine` runs **iterative SLD** over Horn rules and Negation as Failure. When there are multiple matching rules, it pushes a `ChoicePoint` onto an explicit stack, saving the clause index, the remaining goals, and a 24-byte `UnionFind` copy, so backtracking is fast and safe. Next, let's see how we store all these terms in memory without a Garbage Collector."*

### Slide 14 — Data-Oriented Memory Layout (`~1:05`)
*"For memory, classic OOP and Java scatter small objects all over the heap, which causes cache misses and GC pauses. In VEsNA-ProC++, `bdi::Term` uses `std::variant` to store numbers, short strings (with Small String Optimization), and variables **directly inline**. Only nested literals use immutable `shared_ptr`, and **RAII** frees memory automatically with zero GC."*

### Slide 15 — 24-Byte `bdi::UnionFind` Unification (`~1:05`)
*"And what about variable matching during backtracking? Normally, people use a hash map to store variable values. The problem is that a hash map is heavy, and copying it on every `ChoicePoint` is slow. Instead, we noticed that a normal plan only uses a handful of variables, usually between one and eight. So we replaced the hash map with a tiny, flat Union-Find vector of just **24 bytes**. Because it is so small, the CPU keeps the whole thing inside its fastest L1 cache, making unification and backtracking super fast."*

### Slide 16 — Deterministic `Agent::reasoningCycle()` (`~1:00`)
*"Putting both layers together, on every game frame `Agent::reasoningCycle()` runs three bounded phases: **1. Ingestion** of percepts and mail, **2. Deliberation** to pick a matching plan, and **3. Stepping** one single instruction before giving control back to Godot."*

### Slide 17 — Runtime Recap: Engineering Challenges Solved (`~0:55`)
*"To sum up this section, our `CPP_LIB` design solves three core real-time BDI bottlenecks:*
1. *Deep SLD recursion could overflow the stack, solved by our **iterative `ChoicePoint` stack**;*
2. *OOP heap churn and vtable overhead, solved by **inline `std::variant`, 24-byte `UnionFind`, and RAII**; and*
3. *Multi-frame physical actions blocking the game loop, solved by **`switch(step)` and `BDIActionHandle`** — which brings us directly to how we integrate this brain into Godot 4."*

---

## Section 4 — Godot 4 Integration & Case Study (`+!act`, `~5:15`)

### Slide 18 — Godot 4 Bridge via GDExtension (`~0:55`)
*"To connect with Godot 4 without network sockets, we built a **GDExtension**. The `BDIAgentNative` node sits directly inside Godot's SceneTree and calls `reasoningCycle()` inside `_process(delta)`, in the same memory space, with **zero IPC**. There is a clear split of responsibilities: our C++ runtime acts as the cognitive brain, while the game programmer on the Godot side wires world sensors to push perceptions into the brain and executes physical actions in the scene."*

### Slide 19 — Non-Blocking Durative Actions (`BDIActionHandle`) (`~1:05`) *(3 clicks)*
*"Here is how multi-frame actions work with `BDIActionHandle`:*
- *(Click 1)* *On **Frame $t$**, the brain emits the `environment_action` signal with a handle and returns **`SUSPENDED`**.*
- *(Click 2)* *During **Frames $t+1$ to $t+k$**, GDScript moves the character smoothly at 60 FPS while the brain just checks a boolean flag in constant time.*
- *(Click 3)* *On **Frame $t+k+1$**, the Godot script calls **`handle.complete()`**, and the BDI plan automatically resumes at **`step + 1`**."*

### Slide 20 — Host-Side Action Implementation in Godot (`main.gd`) (`~0:50`)
*"Here is the exact GDScript code the game developer writes in Godot to make this work. In `_ready()`, we connect the agent's `environment_action` signal to a handler function. When the brain requests `move_to` or `clean_room`, Godot runs the tween or visual effect, and inside its completion callback it calls `handle.call("complete")`. If the script forgets to call `complete()` or `fail()`, the intention stays safely `SUSPENDED`."*

### Slide 21 — Godot Developer API: Mind–Body Interface (`~0:55`)
*"More broadly, here is the complete API the Godot programmer uses to connect the game world to VEsNA-ProC++. On the left, to send information from the world to the brain, `BDIAgentNode` exposes `add_belief`, `remove_belief`, `check_belief`, and `post_event`. On the right, when the brain wants to act in the world, it emits `environment_action` with a `BDIActionHandle`, and the script resolves it with `complete()` or `fail()`."*

### Slide 22 — Zero-Terminal Godot 4 Editor Plugin (`~0:45`)
*"To make all of this easy for game designers inside the editor, we also built a Godot 4 plugin. As you can see in these three screenshots: first, it adds a **`Transpile ASL`** button directly to the top toolbar; second, it registers **`BDIAgentNode`** in Godot's Create New Node window; and third, it shows `Agent Name`, `Cycles per Frame`, and `Active` right inside the Inspector, with no terminal needed."*

### Slide 23 — 2D Multi-Agent Case Study (`~1:30` — optional short video/demo)
*"We tested the full system in a 2D Godot 4 demo with two custom AgentSpeak(L) robots: `cleaner_robot.asl` and `smart_robot.asl`. They patrol rooms, clean dirt, and recharge their battery using durative actions, while a **White-Box BDI Inspector** shows their live beliefs and intentions at a steady **60 FPS**."*

---

## Section 5 — Empirical Evaluation (`+!verify`, `~6:30`)

### Slide 24 — Experimental Setup & Conditions (1/2) (`~0:50`)
*"Now let's look at the benchmarks. We ran all tests on Linux with an Intel Core i7-12700H CPU. We compared **VEsNA-ProC++** compiled with `GCC -O3` against **Jason 3.3.0** on **OpenJDK 25**. We ran 17 tests across 10 swarm sizes from 1 to **5,000 agents**, with 10 runs each plus 5 warm-ups, for a total of **3,400 runs**."*

### Slide 25 — Experimental Setup & Conditions (2/2) (`~1:15`)
*"To make the comparison fair, we built two matching test programs (`multi_agent_bench.cpp` and `MultiAgentBench.java`) with three rules that actually **help Jason**:*
1. ***Sync Tick:** We removed Jason's OS thread pools and ran all agents in a simple single-thread loop;*
2. ***Zero Disk I/O:** We pre-parsed all `.asl` files once before the timers started and cloned them in memory; and*
3. ***Zero IPC:** We used an in-memory mock (`FastEnvAgArch`) with no sockets, no logs, and no Mind Inspector, plus JIT warm-up and `System.gc()` before every run.*

*So in a real game with sockets and threads, the advantage of VEsNA-ProC++ would be even bigger."*

### Slide 26 — Time Workbench — What We Measure (`~0:25`)
*"Let's start with the **Time Workbench**, which tests real-time frame budgets. We measure four isolated reasoning phases plus a realistic mixed game frame (20% events, 30% plan steps, 50% idle) against 60 and 120 FPS limits."*

### Slide 27 — Time Workbench — Key Results (`~0:30`)
*"Here are the three key Time Workbench numbers: with **1,000 agents**, VEsNA-ProC++ takes **about 1 millisecond**, staying inside the 1.5 ms AI budget while Jason takes 1.7 ms. With **5,000 agents**, our worst-case `p95` is **about 5 ms**, which is **2.5× tighter** than Jason's 12.6 ms. And compiled plan stepping is up to **67× faster**."*

### Slide 28 — Time Workbench — Frame Budget Scaling (`~0:25`)
*"Here we see the same frame-time data in two views: log-log on the left to inspect small swarms, and linear on the right to show how latency diverges up to 5,000 agents. Notice that our blue C++ line stays flat and well below the 60 and 120 FPS limits, while Jason's orange band widens sharply with high variance."*

### Slide 29 — Memory Workbench — What We Measure (`~0:20`)
*"Next, the **Memory Workbench** measures live heap delta (`mallinfo2()` in C++ vs. post-GC JVM heap), swarm startup time up to 5,000 agents, and cleanup determinism."*

### Slide 30 — Memory Workbench — Key Results (`~0:20`)
*"VEsNA-ProC++ uses **more than 3× less RAM** (3.6× idle, 3.1× active) and spawns 5,000 agents **15.5× faster** with instant RAII cleanup and zero GC pauses."*

### Slide 31 — Memory Workbench — Heap Footprint & RAII (`~0:20`)
*"The memory chart shows this clean, predictable linear growth compared to the much heavier JVM object graph."*

### Slide 32 — Cognitive Stress & Dynamic Load — Summary (`~0:40`)
*"We also stress-tested large belief bases, recursive logic rules, continuous sensor updates, and concurrent plans. At 5,000 agents, VEsNA-ProC++ is **6.5× faster** on recursive SLD, **6.6× faster** on continuous sensory updates, and **13.7× faster** on concurrent multi-intention plans. All 17 sub-tests are detailed in Chapter 8 of the thesis (and available in my backup slides)."*

### Slide 33 — Global Speedup Overview (`~0:30`)
*"To wrap up the evaluation, this global chart summarizes all speedups across all workbenches: C++ wins most clearly wherever we remove JVM heap allocations and AST interpretation."*

---

## Section 6 — Conclusions & Future Work (`+!evolve`, `~2:10`)

### Slide 34 — Conclusions & Current Boundaries (`~1:10`)
*"To sum up, VEsNA-ProC++ answers all three research questions: full AOT compilation of AgentSpeak(L) into C++17 (RQ1), deterministic zero-GC execution inside real-time frame budgets (RQ2), and big speed and memory gains up to 5,000 agents (RQ3).*

*We also note three current limits: plans are fixed at build time (no `.add_plan` or `tellHow` at runtime), the Godot developer must call `handle.complete()` or `fail()` explicitly, and porting a full VEsNA-Pro / Regia game end-to-end is still future work."*

### Slide 35 — Current Gaps & Future Directions (`~1:00`)
*"Finally, to be fully transparent about the current version, there are three open gaps we want to address next. First, we do not yet support 100% of AgentSpeak(L) and Jason: plans are fixed at build time, so dynamic meta-programming like `.add_plan` or `tellHow` and some Jason internal actions are not implemented. Second, the Godot side still needs explicit glue code for action completion and 3D line-of-sight checks. Third, our next milestones are porting a full VEsNA-Pro / Regia narrative game end-to-end, adding multi-core parallelism, and adopting C++20 coroutines.*

*Thank you very much for your attention. I am ready for your questions!"*

---

## Complete Technical Q&A Cheat Sheet

### A. Benchmarks, Statistics & Methodology

1. **"Why is `p95` bigger than mean + standard deviation?"** *(Slide 36 — Backup 1)*
   - *"Mean + 1 standard deviation is around the 84th percentile, not the maximum. The 95th percentile is around mean + 1.645 standard deviations. Also, with 10 runs, `p95` interpolates between the two slowest runs, so it shows the near worst-case."*
2. **"How did you get the number 3,400 runs?"**
   - *"It is 17 benchmark sub-tests × 10 swarm sizes (from 1 to 5,000 agents) × 2 engines (VEsNA-ProC++ and Jason 3.3.0) × 10 measured runs per configuration. Each configuration also has 5 discarded warm-up runs before the 10 measured ones."*
3. **"Is the comparison against Jason fair? Did you handicap Jason?"**
   - *"Actually, we gave Jason the best possible conditions: we removed its OS thread pools, pre-parsed and cloned all `.asl` files in memory before timing, removed sockets/IPC/logs/Mind Inspector using `FastEnvAgArch`, and ran 5 JIT warm-ups plus `System.gc()` before every run. In a real game with sockets and threads, our advantage would be even larger."*
4. **"Why is Java close to C++ (~1×) on deductive SLD guard (`WB1.4`) and KQML flooding (`WB3.4`) at 5,000 agents?"**
   - *"After warm-up, Java's C2 JIT compiles tight loops to native machine code, and string/map operations have similar cost in both languages. Even there, C++ still wins on tail latency (`p95`), predictability, 3× lower memory, and zero GC pauses."*
5. **"Why did you show only these charts in the slides and not all 17 sub-tests?"**
   - *"To fit cleanly in 30–35 minutes without repeating identical linear curves. We focused on the two most critical metrics for a game engine (frame time and memory) plus the global speedup overview. All 17 sub-tests are reported in full in Chapter 8 of the thesis, and I also have the Cognitive Stress and Dynamic Load charts ready in Backup Slides 37–38."*
6. **"How reproducible are the benchmark numbers across different executions?"**
   - *"Memory ratios are identical to the first decimal across runs. Timings vary by roughly ±20% on large swarms (and up to 2× on tiny $N \le 10$ where a run lasts only a few microseconds), which is why we treat speedups near 1× as parity rather than a win."*

### B. Languages, Compilers & Architecture (C++ / JVM / C#)

7. **"Why does C# work well in Unity/Godot even though .NET has a Garbage Collector?"**
   - *"Four reasons: first, Unity and Godot's core engine (rendering, physics) is still native C++. Second, C# has `struct` value types, `stackalloc`, and `Span<T>` to avoid heap allocations in hot loops, while Java does not. Third, when C# GC still causes spikes, Unity uses Burst and DOTS/ECS to bypass the GC completely. Fourth, C# runs in-process inside the engine, whereas Jason runs on a separate JVM over IPC."*
8. **"Why did you drop embedded SWI-Prolog (`libswipl`)?"**
   - *"Because it just moved the problem from Java to Prolog: we still had an external VM with its own Garbage Collector, marshaling overhead between C++ and Prolog terms, and an external shared library to ship with Godot. Writing `CPP_LIB` natively in C++17 gave us zero external dependencies and full memory control."*
9. **"Why did you use C++17 `switch(step)` instead of C++20 coroutines?"**
   - *"First, C++17 has wider compiler and `godot-cpp` compatibility across platforms. Second, C++20 coroutines normally allocate their coroutine frame on the heap unless the compiler can prove HALO optimization, whereas our `switch(step)` state machine has zero heap allocation and deterministic step-by-step control. Supporting C++20 coroutines is a clear next step."*
10. **"Why is the transpiler written in Python instead of C++?"**
    - *"Because transpilation happens completely ahead-of-time at build time, never while the game is running. Python with Lark (`LALR(1)`) and Jinja2 made the grammar, AST normalization, and code generation clean, readable, and easy to maintain, while the generated runtime is 100% pure C++17."*
11. **"What does 'header-only' (`CPP_LIB`) mean, and why is it useful here?"**
    - *"All runtime classes live in `.hpp` files with no separate pre-compiled library to link. That makes embedding the generated agents into a standalone binary or a Godot 4 GDExtension trivial, and lets the C++ compiler inline hot functions aggressively under `-O3`."*

### C. AgentSpeak(L) Semantics, Logic & Runtime Internals

12. **"How do you avoid stack overflow during deep recursive SLD resolution?"**
    - *"Instead of recursive C++ function calls, `ResolutionEngine` uses an explicit iterative `std::vector<ChoicePoint>` stack. Each `ChoicePoint` saves the clause index, remaining goals, and a 24-byte `UnionFind` snapshot, with Standardize Apart renaming variables at each step."*
13. **"Why a 24-byte `UnionFind` instead of a standard hash map for variable bindings?"**
    - *"A `std::unordered_map` takes over 80 bytes plus heap buckets, so copying it on every backtracking `ChoicePoint` is expensive. Since a typical AgentSpeak(L) plan only uses 1 to 8 variables, a flat `std::vector<Node>` takes just 24 bytes and fits inside a single 64-byte L1 CPU cache line."*
14. **"How do you handle Negation as Failure (`not`)?"**
    - *"Under the Closed-World Assumption, just like Prolog and Jason: to prove `not G`, we run the iterative SLD solver on `G` on a cloned substitution; if no proof is found, `not G` succeeds without binding new variables."*
15. **"What features of AgentSpeak(L) / Jason are still missing?"**
    - *"Plans are compiled statically at build time, so dynamic meta-programming like `.add_plan` or `tellHow` is not supported yet, and we currently implement a focused subset of Jason's internal actions rather than the entire standard library."*
16. **"How do FIPA-KQML messages work between C++ agents?"**
    - *"Agents exchange `bdi::Message` objects directly in memory through an in-process router, with zero serialization or sockets. When a `tell` message is processed, the belief is added to the receiver's `BeliefBase` with an automatic `[source(Sender)]` annotation."*

### D. Godot 4 Integration, Concurrency & Game AI

17. **"Why BDI instead of FSM, Behavior Trees, GOAP, or HTN?"** *(Slide 39 — Backup 4)*
    - *"FSMs suffer from state explosion, and Behavior Trees re-tick from the root every frame without native long-term goals or symbolic memory. GOAP pays costly runtime A\* search spikes, and HTN uses static hierarchies with no belief revision. BDI gives structured beliefs, declarative goals, clean interrupts, and native multi-agent messaging — and VEsNA-ProC++ finally makes it fast enough for 60 FPS."*
18. **"What happens if the Godot programmer forgets to call `handle.complete()` or `handle.fail()`?"**
    - *"The suspended intention simply stays `SUSPENDED` safely without freezing the game loop or crashing. Other agents and even other intentions on the same agent keep running normally; the developer can also inspect suspended intentions live via the White-Box Inspector."*
19. **"Is the runtime multi-threaded right now? How would you parallelize it?"**
    - *"Currently, agents tick synchronously on Godot's main thread inside `_process(delta)`, which avoids race conditions with Godot's SceneTree and already handles 1,000 agents in 1.035 ms. Because each `bdi::Agent` owns its own memory, adding a thread pool to run independent reasoning cycles in parallel (and flushing actions/messages at a frame barrier) is a natural future extension."*
20. **"Were `cleaner_robot.asl` and `smart_robot.asl` taken from Jason's examples, and how does this connect to Regia?"**
    - *"We wrote `cleaner_robot.asl` and `smart_robot.asl` specifically for this thesis to test multi-frame actions (`move_to`, `clean_room`, `recharge`), NAF, and different battery thresholds in Godot 4. For Regia, since Regia already compiles high-level narrative specs into AgentSpeak(L) `.asl` files, VEsNA-ProC++ plugs right underneath it as a drop-in native C++ backend."*
