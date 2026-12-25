# VEsNA-ProC++ — 10-Minute Graduation Presentation Script (18 Slides · ~8:20 min)

> **Target time:** `~8:00 – 8:20` minutes (comfortably inside the 10-minute slot for the 2023/2024 cohort).
> **Tip:** Speak calmly, smile on Slide 2 & Slide 12 (the Magic card!), and pause 1 second on Slide 13 ("LÖVE...") before clicking to Slide 14.

---

### Slide 1 — Title Slide (`~20s` · `00:20`)
*"Good morning everyone. I am Francesco Matano, and today I present my Master's thesis: **VEsNA-ProC++ — Making AgentSpeak(L) Available to C++ Game Developers via an Ahead-Of-Time Transpiler**, supervised by Davide Ancona, Viviana Mascardi, and Fabio Casale, with Giovanni Lagorio as examiner."*

---

### Slide 2 — The NPC Problem (`~15s` · `00:35`)
*"Every gamer has seen a classic moment like this: an NPC ends up in a completely absurd situation and still calmly asks: 'You need something?'."*

---

### Slide 3 — Classical Game AI Models (`~20s` · `00:55`)
*"Today, most video games rely on two classical AI architectures: **Finite State Machines**, which switch between explicit states like Patrol, Chase, and Attack, and **Behavior Trees**, which organize actions hierarchically with selectors and sequences."*

---

### Slide 4 — Classical Models: Pros & Cons (`~20s` · `01:15`)
*"They are fast, deterministic, and easy to debug for simple combat loops. However, as soon as we want rich social or narrative characters, states explode, scripts become rigid, and NPCs lack real awareness of the world or other characters."*

---

### Slide 5 — Why the BDI Model? (`~25s` · `01:40`)
*"The **BDI model** — written in **AgentSpeak(L)** — solves this by giving NPCs explicit **Beliefs** about the world, modular **Plans** that adapt dynamically, and built-in **FIPA-KQML** communication so characters can genuinely interact and coordinate.*
*So the natural question is: why don't video games use BDI yet?"*

---

### Slide 6 — The 16-Millisecond Wall (`~40s` · `02:20`)
*"The answer is a brutal real-time constraint: at **60 FPS**, an entire frame lasts only **16.66 milliseconds**.*
*Graphics rendering and physics take most of that time, leaving just **1.0 to 2.5 milliseconds** for the entire AI.*
*Existing BDI platforms like **Jason** run on the JVM: Garbage Collector pauses stall frames unpredictably, external network bridges add serialization overhead, and plans are interpreted at runtime instead of running as compiled C++."*

---

### Slide 7 — Our Solution: VEsNA-ProC++ (`~35s` · `02:55`)
*"This thesis builds on UniGe's **VEsNA** and **Regia** research line.*
*While Regia lets game designers write narrative behaviors that compile to AgentSpeak(L), **VEsNA-ProC++** replaces the Java and WebSocket backend with **native, zero-GC C++17** running directly inside **Godot 4**."*

---

### Slide 8 — How It Works: The 3-Step Recipe (`~50s` · `03:45`)
*"Under the hood, VEsNA-ProC++ works in three clean stages:*
1. ***First, the AOT Transpiler:** a Python pipeline using Lark and Jinja2 compiles `.asl` plans ahead-of-time into non-blocking **C++17 `switch` state machines** — executing one step per frame with zero runtime interpreter.*
2. ***Second, the Zero-GC Runtime (`CPP_LIB`):** we built a custom C++17 core from scratch featuring iterative SLD backtracking with `ChoicePoint` checkpoints, a **24-byte `UnionFind`** fitting in one L1 CPU cache line, and inline **`std::variant` Terms** freed deterministically by **RAII**.*
3. ***Third, the In-Process Bridge:** a thin C ABI wrapper loads the exact same engine-agnostic core directly into the game engine with zero sockets."*

---

### Slide 9 — Brain Meets Body in Godot 4 (`~50s` · `04:35`)
*"In **Godot 4**, our GDExtension splits Mind and Body inside the exact same memory space.*
*On the left, **Godot** is the Body: it renders 60 FPS visuals, reads sensors, and pushes beliefs and events into C++.*
*On the right, **`BDIAgentNative`** is the Brain: it steps `reasoningCycle()` every frame and emits `environment_action` signals back to Godot with a **`BDIActionHandle`**.*
*Whenever an action like walking takes multiple frames, the plan yields smoothly at 60 FPS until Godot finishes the animation and calls `handle.complete()`."*

---

### Slide 10 — Zero-Terminal Plugin & 2D Robot Case Study (`~45s` · `05:20`)
*"To make this practical for game developers, we built a **Godot 4 Editor Plugin** with a 1-click **Transpile ASL** toolbar button, a custom `BDIAgentNode`, and live Inspector properties — no terminal required.*
*We validated the full pipeline in a 2D multi-agent demo running steadily at **60 FPS** with two distinct BDI robots: a prudent **Cleaner Robot** (recharging below 30%) and an aggressive **Smart Robot** (working down to 20% using Horn rules and `not`), coordinating via **FIPA-KQML**."*

---

### Slide 11 — Showdown vs. Jason 3.3.0: Speed (`~50s` · `06:10`)
*"To measure real performance, we ran **3,400 fair 1-to-1 benchmark runs** comparing VEsNA-ProC++ (`GCC -O3`) against **Jason 3.3.0** on OpenJDK 25 from 1 up to 5,000 agents.*
*Crucially, we gave Jason its best possible conditions: no OS thread pools, zero sockets, and 5 warm-ups so Java's **C2 JIT compiler** compiled hot loops to native code before timing.*
*On a realistic mixed game frame, VEsNA-ProC++ runs **1,000 agents in ~1.0 millisecond** — staying inside the 1.5 ms AI slice — achieves up to **67× faster plan stepping**, and keeps tail latency (`p95`) **2.5× tighter** than Jason at 5,000 agents."*

---

### Slide 12 — Showdown vs. Jason 3.3.0: Memory & Scale (`~45s` · `06:55`)
*"And here is what scaling to **5,000 BDI agents in one frame** looks like for memory.*
*Comparing live heap delta (`mallinfo2()` in C++ vs. post-GC JVM heap), VEsNA-ProC++ uses **over 3× less RAM** (3.6× idle, 3.1× active) and spawns 5,000 agents **15.5× faster**, with instant **RAII cleanup** and zero GC pauses.*
*Across our stress workbenches at 5,000 agents, we also reach **6.5×** on recursive logic and **13.7×** on multi-intention scheduling."*

---

### Slide 13 — Future Work Preview: VEsNA-ProC++ meets LÖVE… (`~4s` · `06:59`)
*"In the thesis, we designed `CPP_LIB` to be 100% engine-agnostic and listed other engines as future work. As a quick post-thesis proof of concept, we even brought VEsNA-ProC++ to… **LÖVE**!"* *(pause 1 second, click!)*

---

### Slide 14 — Not That LÖVE — LÖVE2D! (`~4s` · `07:03`)
*"…not that love — **LÖVE2D**, the Lua 2D game engine!"* *(click!)*

---

### Slide 15 — How Lua Calls VEsNA-ProC++ (`~12s` · `07:15`)
*"We compiled the exact same C++17 runtime and transpiled plans into a standard `.so` library behind a thin `extern "C"` interface and loaded it in-process inside **LÖVE2D** via **LuaJIT FFI** — zero Godot, zero JVM."*

---

### Slide 16 — Proof of Concept: BDI Café in LÖVE2D (`~12s` · `07:27`)
*"Here you see our 6-agent **BDI Café** proof of concept — 1 Chef, 2 Waiters, and 3 Customers coordinating via **FIPA-KQML** at 144 FPS with just 3 microseconds per C++ step, proving our core works in any engine with a C ABI."*

---

### Slide 17 — Conclusions & Future Work (`~30s` · `07:57`)
*"To conclude: VEsNA-ProC++ brings declarative AgentSpeak(L) natively into C++ game engines — delivering ~1 ms latency at 1,000 agents, over 3× lower RAM, and zero GC, proven in both Godot 4 and Lua.*
*Current limitations are static build-time plans (no runtime `.add_plan`) and explicit `handle.complete()` wiring on the host side.*
*Our next milestones are a full **Regia / VEsNA-Pro** game port, full AOT coverage from ASL to C++, and **C++20 coroutines**."*

---

### Slide 18 — Thank You & Questions (`~5s` · `08:05 – 08:20`)
*"Thank you for your attention — I am happy to answer any questions!"*
