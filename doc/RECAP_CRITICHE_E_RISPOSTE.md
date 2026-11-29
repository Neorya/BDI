# Recap Completo: Critiche della Relatrice, Modifiche Applicate e Risposte Pronte

---

## 1. Regole Generali Trasversali (su tutta la tesi)

| # | Critica / Richiesta della Prof | Cosa è stato fatto nei `.tex` | Risposta pronta a voce |
|---|---|---|---|
| G1 | **Acronimi ridefiniti compulsivamente** (max 1–2 volte in tutta la tesi) | Rimosse le ridefinizioni ripetute (`MAS`, `GC`, `AST`, `AOT`, `NPC`, `NAF`, `CWA`, ecc.) in tutti i capitoli | *"Fatto: ogni acronimo viene definito solo alla prima occorrenza e poi usato direttamente."* |
| G2 | **Aggiungere una *List of Acronyms* dopo l'indice** | Aggiunto `\chapter*{List of Acronyms}` dopo `\tableofcontents` in `TEXsi/main.tex` | *"Fatto: aggiunta la List of Acronyms subito dopo la Table of Contents."* |
| G3 | **Non cancellare i commenti ma aggiungere `"fatto"` + 1 riga** | Nei `.tex` tutti i blocchi sono marcati `% === MODIFY: "<commento>" ===` ... `% === END MODIFY ===` | *"Nei sorgenti ho lasciato i marcatori `MODIFY` con il riferimento al commento; su Overleaf rispondiamo `"fatto"` sotto ai suoi commenti."* |
| G4 | **Complessità: esplicitare sempre i parametri** ($N, n, \dots$) | Ogni `\mathcal{O}(\dots)` non costante ora esplicita cosa indicano $N, n, B, K, M, \|P\|, b, d, m, \text{depth}$ | *"Fatto su tutta la tesi: $N$ indica sempre gli agenti nel MAS, e ogni altro simbolo ($n, B, K, \|P\|$, ecc.) è definito accanto alla formula."* |
| G5 | **Usare `AgentSpeak(L)` e non `AgentSpeak`** | Uniformato `AgentSpeak(L)` in tutti i file `.tex` | *"Fatto: sostituito `AgentSpeak` con `AgentSpeak(L)` in tutta la tesi."* |
| G6 | **Incisi con `—` / `---` sostituiti da virgole** | Sostituiti tutti gli incisi lunghi con virgole in tutti i file `.tex` | *"Fatto: tutti gli incisi con trattini lunghi sono stati convertiti in virgole."* |

---

## 2. Abstract & Capitolo 1 — Introduction (`main.tex`, `introduction.tex`)

| # | Critica / Richiesta | Cosa è stato fatto | Risposta pronta |
|---|---|---|---|
| 1.1 | `eliminate non-deterministic Garbage Collection pauses` → introdurre `(GC)` e poi usare `GC` | Modificato in `Garbage Collection (GC)` alla prima occorrenza e `GC` nel seguito | *"Fatto in `introduction.tex`."* |
| 1.2 | Allineamento al contesto `VEsNA` / `VEsNA-Pro` / `Regia` | Aggiornati Abstract, Introduzione e `bib.bib` con `ferrando2026vesnafast`, `gatti2026vesnapro`, `vassallo2026regia` | *"Fatto: inquadrata la tesi come backend nativo C++17 per la linea VEsNA/VEsNA-Pro/Regia."* |

---

### 3. Capitolo 2 — Background (`background.tex`)

| # | Critica / Richiesta | Cosa è stato fatto | Risposta pronta |
|---|---|---|---|
| 2.1 | **p.16:** Togliere frase su REST/RPC e introdurre prima *Speech Act Theory* + *illocutionary act* | Rimossa la frase superflua; introdotta la *Speech Act Theory* (Searle) spiegando l'atto illocutorio prima di FIPA-ACL | *"Fatto: ho introdotto Speech Act Theory e il concetto di illocutionary act prima delle performative FIPA."* |
| 2.2 | **p.17:** Espandere la frase su NPC modellati come agenti BDI | Aggiunto più contesto sul ruolo degli NPC nei mondi virtuali | *"Fatto: espansa la motivazione sull'uso di agenti BDI per gli NPC."* |
| 2.3 | **p.20 & sez. 2.3.3.4:** Motivare prima la relazione tra Logic Programming e BDI | Aggiunta motivazione preliminare e spostata la sez. 2.3.3.4 prima delle sezioni su LP | *"Fatto: collegato prima il modello BDI alla programmazione logica e riordinata la sezione."* |
| 2.4 | **p.21–25:** `interrogate` → `query`; `pattern matching` → `matching`; spiegare $\theta$; convenzione Prolog maiuscole | Corretta terminologia, espansa la notazione di sostituzione $\theta$, usate maiuscole solo per le variabili (`a(X, b)`) | *"Fatto: uniformata la terminologia Prolog/LP ed eliminato `pattern-matching`."* |
| 2.5 | **NAF, CWA e `~`:** accennarle nel Background (richiesta da p.57) | Introdotte *Negation as Failure* (`not`), *Closed-World Assumption* (CWA) e negazione forte esplicita (`~`) nel `context` | *"Fatto: introdotte NAF, CWA e `~` nella sezione sulla sintassi dei piani."* |
| 2.6 | **Figura 2.1:** troppi dettagli implementativi nel Background | Spostata verso la parte implementativa | *"Fatto."* |
| 2.7 | **2.6 Compiler:** titolo *Compiler Principles*; parsing generale senza `LL/LR/LALR`; riferimento esterno sintassi | Rinominata la sezione, generalizzato il parsing senza dettagli `LL/LR/LALR`, aggiunto riferimento alla sintassi AgentSpeak(L) | *"Fatto: nel Background il parsing è rimasto generale (manuale vs generatori), tenendo `LALR(1)` solo nell'Implementazione."* |
| 2.8 | **2.7–2.8:** equazione etichettata solo se referenziata; no formula 120 FPS ripetuta; `1.0–2.5 ms` per 60 FPS; mitigazioni JIT; esempio OOP→DOD; `RAII` | Applicate tutte le correzioni, aggiunto esempio OOP→DOD equilibrando i pregi di OOP e citando le mitigazioni JIT in Java | *"Fatto."* |
| 2.9 | **Compattazione:** $CTL^*$ e *The JASON Architecture* troppo pesanti | Compattata la formalizzazione $CTL^*$ e snellita la sezione Jason rimuovendo i 5 listati Java | *"Fatto: ho reso più fluide e sintetiche $CTL^*$ e la parte su Jason togliendo i 5 listati Java."* |

---

## 4. Capitolo 3 — Related Work (`related.tex`)

| # | Critica / Richiesta | Cosa è stato fatto | Risposta pronta |
|---|---|---|---|
| 3.1 | **p.45–47:** `NPC` già definito; accorciare frame budget; spiegare Fig. 3.1; `combinatorially` → `quadratically` + $n$; espressività FSM | Rimossa ridefinizione `NPC`, accorciato il budget rimandando al Background, spiegate etichette e azioni interne di Fig. 3.1, corretto $\mathcal{O}(n^2)$ | *"Fatto: chiariti etichette/stati di Fig. 3.1 e corretto `quadratically` con $n$ = numero di stati."* |
| 3.2 | **p.49–51:** Quando Action Nodes restituiscono `SUCCESS`/`FAILURE`; spiegare `A*` | Esplicitati `SUCCESS` e `FAILURE`; aggiunta definizione sintetica di `A*` | *"Fatto."* |
| 3.3 | **p.56–60:** Accorciare prima pagina di 3.2; perché text serialization invece di binary Java; frase finale su Jason | Accorciata l'apertura di 3.2 rimandando al Cap. 2; spiegato che `ObjectOutputStream` è proprietario JVM e non leggibile da C++/C#; corretta la frase finale su Jason | *"Fatto: spiegato perché servono formati testuali (JSON/XML) per parlare con C++/C# e ristretta la critica all'implementazione di Jason."* |
| 3.4 | **p.65–66:** Tab. 3.1 (`None` vs `Zero`); *full syntactic unification*; $\mathcal{O}(\|P\| \cdot \text{Cost}(U))$ per tutti | Uniformato `None (RAII)`; spiegata l'unificazione di Robinson ($\mathcal{O}(n^2)$); chiarito che $\mathcal{O}(\|P\| \cdot \text{Cost}(U))$ vale per tutti e 3 i sistemi BDI | *"Fatto: tutti e 3 i sistemi hanno $\mathcal{O}(\|P\| \cdot \text{Cost}(U))$, e VESNAPRO C++ istanzia $\text{Cost}(U) = \mathcal{O}(n\alpha(n))$."* |

---

## 5. Capitolo 4 — Architecture (`architecture.tex`)

| # | Critica / Richiesta | Cosa è stato fatto | Risposta pronta |
|---|---|---|---|
| 4.1 | Applicare le 5 regole generali (acronimi, List of Acronyms, complessità, `AgentSpeak(L)`, commenti) | Verificati e sistemati tutti gli acronimi, `AgentSpeak(L)` e i parametri di tutte le complessità ($n, B, K, M$) | *"Fatto su tutto il capitolo."* |

---

## 6. Capitolo 5 — Implementation & Appendici (`implementation.tex`, `appendices.tex`)

| # | Critica / Richiesta | Cosa è stato fatto | Stato |
|---|---|---|---|
| 5.1 | *"La leggerò volentieri quando sarà compattata in una ventina di pagine, e tutto il resto finisce in Appendix"* | Capitolo 5 compattato a **~13 pagine** (architettura transpiler Python/Lark/Jinja2, `CPP_LIB`, GDExtension); tutti i **32 listati** spostati in Appendice A; tutte le figure con `[H]` | **Pronto da far leggere/discutere oggi alle 14** |

---

## 7. Capitolo 6 — Case Study (`howtouse.tex`)

| # | Critica / Richiesta | Cosa è stato fatto / da fare | Stato |
|---|---|---|---|
| 6.1 | *"Mettere qualche screenshot del case study in Godot + almeno un log commentato"* | Progetto demo e 4 minigiochi standalone pronti da eseguire in Godot 4 | **Da completare inserendo screenshot 2D + log reale in Sez. 6.3** |

---

## 8. Capitolo 7 — Evaluation (`evaluation.tex`)

| # | Critica / Richiesta | Cosa è stato fatto | Risposta pronta |
|---|---|---|---|
| 7.1 | **Tab. 7.2:** Cos'è `p95`, perché supera $\mu + \sigma$ e perché 95° percentile | Spiegato nella caption: `p95` è il 95° percentile su tutti i 200 run (coda destra della distribuzione), standard nei giochi per catturare i picchi *tail-latency* | *"$\mu + \sigma$ non è il massimo: in distribuzioni asimmetriche il 5% dei run più lenti porta il `p95` sopra $\mu + \sigma$; è lo standard real-time per il frame budget."* |
| 7.2 | **Tab. 7.3, 7.4, 7.10, 7.13, 7.14:** Colonne 1 poco leggibili | Compattate le prime colonne con sigle (`AISS`, `120FPS-B`, `60FPS-B`, `(N1/N2)`) spiegate nelle caption | *"Fatto: prime colonne compatte e sigle spiegate in caption."* |
| 7.3 | **Tab. 7.7, 7.8, 7.9 & `17×10×2×10`:** Chiarire motore e fattori | Esplicitato `\emph{VESNAPRO C++17}` nelle caption e intestazioni di 7.7–7.9; esplicitati i 4 fattori di `3,400` | *"Fatto: 7.7–7.9 sono micro-benchmark isolati di VESNAPRO C++17."* |

---

## 9. Capitolo 8 — Conclusions and Future Work (`conclusion.tex`)

| # | Critica / Richiesta | Cosa è stato fatto | Risposta pronta |
|---|---|---|---|
| 8.1 | **8.3.1 (BVH / Octree):** Cos'è BVH, riferimento bibliografico, esempio concreto | Spiegati BVH e octree, aggiunti `kay1986ray`, `meagher1982geometric`, `ericson2004realtime`, esempio guardia + `Area3D` + pilastro ($\mathcal{O}(\log K)$ vs $\mathcal{O}(K)$), precisando che riguarda il lato sensoriale dell'engine e non il transpiler | *"Aggiunti esempi e citazioni, precisando che è un aspetto del layer sensoriale di Godot e non un limite del transpiler."* |
| 8.2 | **8.3.2 (Fine azioni in Godot):** Chi deve implementare il completamento dell'azione? | Distinto esplicitamente che, oltre al meccanismo `BDIActionHandle`, **lo sviluppatore lato Godot deve implementare manualmente** il rilevamento di fine azione e chiamare `complete()`/`fail()` | *"Chiarito: `BDIActionHandle` fornisce il canale asincrono, ma spetta allo sviluppatore Godot rilevare la fine azione e chiamare `complete()`/`fail()`."* |
| 8.3 | **8.3.3:** Evidenziare che la limitazione vale anche per Jason | Esplicitato che anche Jason condivide lo stesso compromesso | *"Fatto."* |
| 8.4 | **Valutazione & Future Work:** Manca esperimento su un MAS grosso VEsNA-Pro in Godot | Aggiunto tra le limitazioni e nei Future Work il porting end-to-end di un intero scenario VEsNA-Pro | *"Aggiunto esplicitamente tra limiti e Future Work."* |
| 8.5 | **Concluding Remarks:** Prima motivare AgentSpeak(L) nei giochi, poi come si ottimizza | Ristrutturato il paragrafo finale in quell'ordine | *"Fatto."* |
