# Meccanismi Logici Avanzati: Unificazione Union-Find, SLD Iterativa e Pivot da SWI-Prolog

Per supportare la semantica di First-Order Logic (FOL) di AgentSpeak(L) entro un frame budget di $1.0\text{--}2.5\,\text{ms}$, **VEsNA-ProC++** combina algoritmi di unificazione quasi-lineari e risoluzione SLD iterativa *stack-safe*.

---

## 1. Perché Abbiamo Scartato il Prototipo con SWI-Prolog (`libswipl`)
Prima di costruire `CPP_LIB`, è stato sviluppato un prototipo esplorativo (`prolog_api_prototype/`) che incorporava **SWI-Prolog (`libswipl`)** in C++ per delegare unificazione e risoluzione SLD alla sua **Warren Abstract Machine (WAM)**. Il prototipo è stato abbandonato per tre motivi strutturali:
1. **WAM esterna + Garbage Collector di Prolog:** reintroduceva pause non deterministiche simili a quelle della JVM.
2. **Overhead di marshaling C++ $\leftrightarrow$ Prolog:** la conversione continua di stringhe e termini attraverso il confine C degradava la latenza per frame.
3. **Dipendenza dinamica esterna (`libswipl.so` / `.dll`):** complicava il packaging multipiattaforma dentro una GDExtension di Godot 4.

La soluzione definitiva è stata re-ingegnerizzare l'intero motore inferenziale in **C++17 header-only puro** (`TRANSPILER/CPP_LIB/`), con zero dipendenze esterne.

---

## 2. Unificazione con `bdi::UnionFind` da 24 Byte ($\mathcal{O}(n\alpha(n))$)
* L'algoritmo classico di Robinson ha complessità $\mathcal{O}(n^2)$ nel caso peggiore; Martelli-Montanari con **Tarjan's Disjoint-Set (Union-Find)** e *path compression* raggiunge $\mathcal{O}(n\alpha(n))$ (dove $\alpha(n)$ è l'inversa della funzione di Ackermann, praticamente costante).
* **Ottimizzazione Data-Oriented in VEsNA-ProC++:** nel primo prototipo la mappatura dei nomi variabili usava `std::unordered_map<std::string, size_t>` ($>80$ byte + bucket sull'heap ad ogni copia di backtracking). Poiché un piano AgentSpeak(L) usa tipicamente **1–8 variabili**, la versione finale usa un singolo `std::vector<Node>` contiguo di soli **24 byte** che entra interamente in **una cache line L1 da 64 byte**:
  * una scansione lineare in L1 (`find_id()`) è più veloce dell'hashing;
  * `find_set()` esegue *two-pass iterative path compression* per indice intero;
  * salvare uno snapshot in un `ChoicePoint` costa una copia contigua minuscola senza allocazioni di bucket.

---

## 3. Risoluzione SLD Iterativa con Stack di `ChoicePoint` e NAF
In `bdi::ResolutionEngine`, la valutazione delle regole di Horn (`Head :- Body`) **non usa mai la ricorsione sullo stack C++** (evitando qualsiasi rischio di stack overflow su catene deduttive profonde):
* Usa uno stack esplicito `std::vector<ChoicePoint>`, dove ogni `ChoicePoint` conserva `next_clause_idx`, i `goals` residui e la copia da 24 byte di `Substitution` (`UnionFind`).
* **Standardize Apart:** ad ogni espansione di regola, le variabili della clausola vengono rinominate univocamente per evitare catture accidentali di variabili con lo stesso nome.
* **Negation as Failure (`not`):** valutata sotto **Closed-World Assumption (CWA)** eseguendo una sotto-query isolata: `not G` ha successo se e solo se `G` fallisce finitamente.
* **Risultato empirico (`WB3.2` — 6-Hop Deep SLD):** a $N = 5{,}000$ agenti, VEsNA-ProC++ impiega **$21.42\,\text{ms}$** contro **$138.59\,\text{ms}$** di Jason (**6.5×** più veloce).
