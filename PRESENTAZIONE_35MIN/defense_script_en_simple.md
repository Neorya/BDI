# Easy English Defense Script (30–35 Minutes)

**Title:** *VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler*  
**Candidate:** Francesco Matano  
**Slides:** `presentation_vesnapro_cpp_en.pdf` (**33 main slides + 2 backup slides**)

> **How to use this script:** The sentences are short, direct, and easy to say out loud. You don't need to memorize every word, just follow the flow of each slide!

---


## Slide 1 — Title Slide (`~0:30`)
*"Good morning everyone, and thank you for being here. Today I will present my Master's thesis: **VEsNA-ProC++: Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler**. My advisors are Professors Davide Ancona, Viviana Mascardi, and Fabio Casale, and my examiner is Professor Giovanni Lagorio."*

## Slide 2 — Agenda (`~0:40`)
*"Here is the plan for my talk. First, I will explain the problem of real-time AI in video games. Second, I will show how our transpiler works. Third, I will explain why we built our own C++17 runtime instead of using SWI-Prolog. Fourth, I will show the Godot 4 plugin and our 2D robot demo. Finally, I will present our benchmarks against Jason 3.3.0, and close with conclusions and future work."*

---

## Section 1 — Context & Motivation (`~4:30`)

### Slide 3 — Classical Game AI & The Frame Budget (`~1:15`)
*"In video games, NPC AI usually uses four classic models: **Finite State Machines (FSM)**, which are very fast but hard to scale; **Behavior Trees**, which are modular but have no real symbolic memory; and planners like **GOAP** and **HTN**."*

*"All these models exist because games have a very strict time limit. At **60 frames per second**, a full frame lasts only **16.66 milliseconds**, and **8.33 milliseconds** at 120 FPS. Graphics and physics take most of that time, so the entire AI system only gets **1.0 to 2.5 milliseconds per frame**, with no pauses allowed. On the other hand, **BDI agents** and **AgentSpeak(L)** are great for smart, story-driven NPCs. Our goal is to run BDI agents inside this 1.0–2.5 ms budget."*

### Slide 4 — The UniGe Research Ecosystem (`~1:00`)
*"This work continues a research line here at DIBRIS. Earlier projects, **VEsNA** and **VEsNA-Pro**, ran BDI agents in **Jason** on the Java Virtual Machine and connected them to Unity or Godot via WebSockets. More recently, **Regia** added a high-level language for game designers that compiles into **AgentSpeak(L)**."*

*"**VEsNA-ProC++** replaces the Java and network layer. We compile AgentSpeak(L) directly into native C++17 code that runs inside **Godot 4**."*

### Slide 5 — The JVM & IPC Bridge Bottleneck (`~1:15`)
*"Why is Jason too slow for real-time games? There are four main problems:*
1. ***Garbage Collection pauses:** Jason creates many temporary Java objects, causing sudden pauses;*
2. ***Runtime interpretation:** Jason reads and interprets syntax trees on every cycle;*
3. ***Thread conflicts:** Jason uses OS threads, which clash with Godot's single main loop; and*
4. ***Network IPC:** Sending JSON messages over sockets between Java and C++ adds extra delay on every perception and action."*

### Slide 6 — Research Questions (`~0:55`)
*"So my thesis answers three main questions:*
1. *Can we compile AgentSpeak(L) ahead-of-time into C++17 state machines with no runtime virtual machine?*
2. *Can a native C++17 engine remove GC pauses and stay inside the 1.0–2.5 ms AI frame budget?*
3. *How much faster and lighter is it compared to Jason 3.3.0 with up to 5,000 agents?"*

---

## Section 2 — AOT Transpiler Pipeline (`~3:30`)

### Slide 7 — Ahead-Of-Time Transpiler Pipeline (`~1:00`)
*"Let's look at our Python transpiler. All the heavy work happens **at build time**, in four steps:*
1. ***Parser:** Lark parses the `.asl` file in linear time;*
2. ***AST:** We convert the parse tree into clean Python objects;*
3. ***Normalizer:** We expand `include` files, rename wildcards, add `[source(self)]`, and flatten Horn rules; and*
4. ***Synthesis:** Jinja2 templates generate standard C++17 code for either a standalone app or a **Godot 4 GDExtension**."*

### Slide 8 — Coroutine-Like Plan Compilation (1/2) (`~1:25`)
*"Here is a real example. On the left is a normal AgentSpeak(L) plan: if a room is dirty and battery is above 30, move to the room, clean it, update beliefs, and inspect again. On the right is the generated C++17 code. The plan body becomes a **`switch(step)`** state machine inside `execute_step()`. Each instruction is one `case`. When an action like `move_to` takes multiple frames, the function returns `SUSPENDED` without blocking the game."*

### Slide 9 — Coroutine-Like Plan Compilation (2/2) (`~0:55`)
*"This gives us three big advantages:*
1. ***1 Step per Tick:** Each frame runs only one instruction, so the cost stays predictable;*
2. ***Non-Blocking `SUSPENDED`:** Long actions pause the plan without freezing the game loop; and*
3. ***Zero Runtime Interpreter:** There is no VM, just fast, compiled C++17 code."*

---

## Section 3 — Architectural Pivot & Native C++17 Runtime (`~8:15`)

### Slide 10 — Architectural Pivot: Why Not Embedded SWI-Prolog? (`~1:20`)
*"At the beginning of the project, we tried a shortcut: using **SWI-Prolog (`libswipl`)** in C++ to handle logic and unification."*

*"However, we dropped that prototype for three reasons: it still had an external VM and Prolog's own Garbage Collector; converting data between C++ and Prolog was slow; and shipping `libswipl` as an external library made Godot deployment harder. Basically, it just moved the problem from Java to Prolog. So we decided to build our own **header-only** C++17 engine with zero external dependencies: `CPP_LIB`."*

### Slide 11 — Engineering Challenges & Architectural Choices (`~1:15`)
*"While building `CPP_LIB`, we solved three key engineering problems:*
1. *Recursive SLD search could cause a **C++ stack overflow** on deep rules $\to$ so we used an **iterative `ChoicePoint` stack** with no recursion;*
2. *Long physical actions would **block the game loop** $\to$ so we used **`switch(step)` + `BDIActionHandle`**; and*
3. *Classic OOP objects caused **heap fragmentation and vtable overhead** $\to$ so we used **inline `std::variant` + RAII**."*

### Slide 12 — Native C++17 Runtime — Execution Layer (`~0:55`)
*"Here is the execution layer of `CPP_LIB`. `bdi::Agent` is the main class: it receives percepts and FIPA-KQML messages (automatically adding `[source(Sender)]`), manages the `Event` queue, checks the compiled `Plan` library, and steps the active `Intention` stack."*

### Slide 13 — Native C++17 Runtime — Logic & Inference Layer (`~1:10`)
*"Here is the logic layer. `bdi::BeliefBase` indexes facts by name and arity for fast lookup. `ResolutionEngine` runs **iterative SLD** over Horn rules and Negation as Failure. When there are multiple matching rules, it pushes a `ChoicePoint` onto an explicit stack, saving the clause index, the remaining goals, and a 24-byte `UnionFind` copy, so backtracking is fast and safe."*

### Slide 14 — Data-Oriented Memory Layout (`~1:05`)
*"For memory, classic OOP and Java scatter small objects all over the heap, which causes cache misses and GC pauses. In VEsNA-ProC++, `bdi::Term` uses `std::variant` to store numbers, short strings (with Small String Optimization), and variables **directly inline**. Only nested literals use immutable `shared_ptr`, and **RAII** frees memory automatically with zero GC."*

### Slide 15 — 24-Byte `bdi::UnionFind` Unification (`~1:05`)
*"Now, how do we match variables during reasoning? Normally, people use a hash map to store variable values. The problem is that a hash map is quite heavy, and every time the agent tries a different rule and has to backtrack, copying it is slow. Instead, we noticed that a normal plan only uses a handful of variables (usually between one and eight). So we replaced the hash map with a tiny, flat Union-Find vector of just **24 bytes**. Because it is so small, the CPU can keep the whole thing inside its fastest cache, which makes matching variables and backtracking super fast."*

### Slide 16 — Deterministic `Agent::reasoningCycle()` (`~1:00`)
*"On every game frame, `Agent::reasoningCycle()` runs three simple phases: **1. Ingestion** of percepts and mail, **2. Deliberation** to pick a matching plan, and **3. Stepping** one single instruction before giving control back to Godot."*

---

## Section 4 — Godot 4 Integration & Case Study (`~4:30`)

### Slide 17 — Godot 4 Bridge via GDExtension (`~0:55`)
*"To connect with Godot 4 without network sockets, we built a **GDExtension**. The `BDIAgentNative` node sits directly inside Godot's SceneTree and calls `reasoningCycle()` inside `_process(delta)`, in the same memory space, with **zero IPC**. Note that there is a clear split of responsibilities: our C++ runtime acts as the cognitive brain, while the game programmer on the Godot side is responsible for wiring world sensors to push perceptions and events into the brain, and for executing the physical actions in the scene."*

### Slide 18 — Non-Blocking Durative Actions (`BDIActionHandle`) (`~1:10`)
*"Here is how multi-frame actions work with `BDIActionHandle`. On **Frame $t$**, the brain sends the `environment_action` signal with a handle and returns **`SUSPENDED`**. During **Frames $t+1$ to $t+k$**, GDScript moves the character smoothly at 60 FPS while the brain just checks a boolean flag. Importantly, the BDI brain has no way of knowing when a physical animation or movement ends inside Godot, so the Godot programmer must explicitly call `handle.complete()` (or `handle.fail()`). Once they do, on the next frame the plan resumes from `step + 1`."*

### Slide 19 — Zero-Terminal Godot 4 Editor Plugin (`~0:45`)
*"To make it easy for game designers, we built a Godot 4 editor plugin. As you can see in these three screenshots: first, it adds a **`Transpile ASL`** button directly to the top toolbar; second, it registers **`BDIAgentNode`** in Godot's Create New Node window; and third, it shows `Agent Name`, `Cycles per Frame`, and `Active` right inside the Inspector, with no terminal needed."*

### Slide 20 — Godot Developer API: Mind–Body Interface (`~1:00`)
*"Here is the exact API the Godot programmer uses to connect the game world to VEsNA-ProC++. On the left, to send information from the world to the brain, `BDIAgentNode` exposes `add_belief`, `remove_belief`, `check_belief`, and `post_event`. On the right, when the brain wants to perform an action in the world, it emits the `environment_action` signal with a `BDIActionHandle`, and the game script must call `handle.complete()` or `handle.fail()` when the physical action ends."*

### Slide 21 — 2D Multi-Agent Case Study (`~1:50` — optional short video/demo)
*"We tested the full system in a 2D Godot 4 demo with two custom AgentSpeak(L) robots: `cleaner_robot.asl` and `smart_robot.asl`. They patrol rooms, clean dirt, and recharge their battery using durative actions, while a **White-Box BDI Inspector** shows their live beliefs and intentions at a steady **60 FPS**."*

---

## Section 5 — Empirical Evaluation (`~6:45`)

### Slide 22 — Experimental Setup & Conditions (1/2) (`~0:50`)
*"Now let's look at the benchmarks. We ran all tests on Linux with an Intel Core i7-12700H CPU. We compared **VEsNA-ProC++** compiled with `GCC -O3` against **Jason 3.3.0** on **OpenJDK 25**. We ran 17 tests across 10 swarm sizes from 1 to **5,000 agents**, with 10 runs each plus 5 warm-ups, for a total of **3,400 runs**."*

### Slide 23 — Experimental Setup & Conditions (2/2) (`~1:15`)
*"To make the comparison fair, we built two matching test programs (`multi_agent_bench.cpp` and `MultiAgentBench.java`) with three rules that actually **help Jason**:*
1. ***Sync Tick:** We removed Jason's OS thread pools and ran all agents in a simple single-thread loop;*
2. ***Zero Disk I/O:** We pre-parsed all `.asl` files once before the timers started and cloned them in memory; and*
3. ***Zero IPC:** We used an in-memory mock (`FastEnvAgArch`) with no sockets, no logs, and no Mind Inspector, plus JIT warm-up and `System.gc()` before every run.*

*So in a real game with sockets and threads, the advantage of VEsNA-ProC++ would be even bigger."*

### Slide 24 — WB1: Experiment Design & Key Results (`~0:55`)
*"In **WB1**, we test four isolated phases (`WB1.1–1.4`) plus a mixed game frame (`WB1.5`: 20% events, 30% plan steps, 50% idle). The key results: with **1,000 agents**, VEsNA-ProC++ takes **1.035 ms**, well inside the 1.50 ms AI slice, while Jason takes 1.748 ms. With **5,000 agents**, our **p95 tail latency is 4.992 ms**, which is **2.5× better** than Jason's 12.555 ms. Plan stepping (`WB1.3`) is **4.7× to 67× faster**, while `WB1.4` reaches ~1× parity at 5,000 agents thanks to Java's C2 JIT compiler."*

### Slide 25 — WB1.5: Real-Time Frame Budget Scaling (`~0:25`)
*"This `WB1.5` chart shows our clean linear scaling: VEsNA-ProC++ stays well below both the 60 FPS and 120 FPS limits all the way to 5,000 agents."*

### Slide 26 — WB2: Experiment Design & Key Results (`~0:40`)
*"In **WB2**, we measure live heap memory (`mallinfo2()` vs. post-GC Java heap) and startup time. VEsNA-ProC++ uses **3.6× less memory** for idle swarms and **3.1× less** for active swarms, and creates 5,000 agents **15.5× faster** with instant RAII cleanup."*

### Slide 27 — WB2: Heap Memory Footprint & RAII (`~0:20`)
*"The `WB2` chart shows this linear, predictable memory growth compared to the JVM heap."*

### Slide 28 — WB3–WB5: Experiment Design & Key Results (`~0:50`)
*"In **WB3 to WB5**, we stress-test the engines with 25,000 beliefs, 6-hop SLD rules, 50 plans, KQML flooding, nested unification, 10 percept updates per frame, and 5 active intentions. At 5,000 agents, VEsNA-ProC++ is **6.5× faster** on 6-hop SLD, **4.1× faster** on 50-plan scan, **6.6× faster** on percept churn, and **13.7× faster** (up to **147×** at small $N$) on multi-intention scheduling."*

### Slide 29 — WB3: Cognitive Stress Scaling (`~0:20`)
*"Here is the `WB3` cognitive stress chart, showing the clear gap on deep SLD and plan scanning."*

### Slide 30 — WB4 & WB5: Unification, Churn & Multi-Intention (`~0:20`)
*"And here are `WB4` and `WB5`, confirming the strong speedup on percept churn and multi-intention stepping."*

### Slide 31 — Global Speedup Overview (WB1--WB5) (`~0:30`)
*"Finally, this overview chart summarizes all speedups across all five workbenches: C++ wins most clearly wherever we remove JVM heap allocations and AST interpretation."*

---

## Section 6 — Conclusions & Future Work (`~2:10`)

### Slide 32 — Conclusions & Current Boundaries (`~1:10`)
*"To sum up, VEsNA-ProC++ answers all three research questions: full AOT compilation of AgentSpeak(L) into C++17 (RQ1), deterministic zero-GC execution inside real-time frame budgets (RQ2), and big speed and memory gains up to 5,000 agents (RQ3).*

*We also note three current limits: plans are fixed at build time (no `.add_plan` or `tellHow` at runtime), the Godot developer must call `handle.complete()` or `fail()` explicitly, and porting a full VEsNA-Pro / Regia game end-to-end is still future work."*

### Slide 33 — Current Gaps, Future Directions & Q&A (`~1:00`)
*"Finally, to be fully transparent about the current version, there are three open gaps we want to address next. First, we do not yet support 100% of AgentSpeak(L) and Jason: plans are fixed at build time, so dynamic meta-programming like `.add_plan` or `tellHow` and some Jason internal actions are not implemented. Second, the Godot side still needs explicit glue code for action completion and 3D line-of-sight checks. Third, our next milestones are porting a full VEsNA-Pro / Regia narrative game end-to-end, adding multi-core parallelism, and adopting C++20 coroutines.*

*Thank you very much for your attention. I am ready for your questions!"*

---

## Easy Q&A Cheat Sheet

1. **"Why is `p95` bigger than mean + standard deviation?"** *(Slide 34 — Backup 1)*
   - *"Mean + 1 standard deviation is around the 84th percentile, not the maximum. The 95th percentile is around mean + 1.645 standard deviations. Also, with 10 runs, `p95` sits between the two slowest runs, so it shows the near worst-case."*
2. **"Why does C# work well in Unity/Godot even though .NET has a Garbage Collector?"**
   - *"First, Unity and Godot's core engine (rendering, physics) is still native C++. Second, C# has `struct` value types, `stackalloc`, and `Span<T>` to avoid heap allocations in hot loops, while Java doesn't. Third, when C# GC still causes spikes, Unity uses Burst and DOTS/ECS to bypass the GC completely. Finally, C# runs inside the engine, while Jason runs on a separate JVM with IPC."*
3. **"Why is Java close to C++ (~1×) on `WB1.4` and `WB3.4` at 5,000 agents?"**
   - *"After warm-up, Java's C2 JIT compiles tight loops to native code, and string/map work has similar cost. Even there, C++ still wins on tail latency (`p95`), stability, 3× less memory, and zero GC pauses."*
4. **"Were `cleaner_robot.asl` and `smart_robot.asl` taken from Jason's examples?"**
   - *"No, we wrote them specifically for this thesis, inspired by the classic cleaning-robot idea, to test multi-frame actions (`move_to`, `clean_room`, `recharge`), NAF, and battery management in Godot 4."*
