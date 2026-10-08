# Artificial Intelligence for Games (Third Edition)

**Autore:** Ian Millington  
**Anno:** 2019 (Terza Edizione)  
**Editore:** CRC Press (Taylor & Francis Group)  
**ISBN:** 978-1-138-48397-2  
**File Associato:** `Artificial_Intelligence_for_Games_Millington.pdf`

---

## 1. Obiettivo e Tesi Principale
Il testo enciclopedico di Ian Millington è la bibbia ingegneristica dell'Intelligenza Artificiale per l'industria dei videogiochi commerciale (AAA e indie). L'opera affronta le architetture decisionali a basso e alto livello con un focus ferreo sui vincoli computazionali: limiti di tempo per frame (16.6ms a 60 FPS), determinismo, assenza di pause di garbage collection e integrazione fluida con i motori di simulazione fisica e animazione.

---

## 2. Architettura e Concetti Chiave

### 2.1 Architetture Decisionali Tradizionali nei Giochi
1. **Finite State Machines (FSM & Hierarchical FSM):**
   - Transizioni rigide basate su eventi/condizioni;
   - Problema dell'esplosione combinatoria degli archi (*state transition spaghetti*) nei contesti dinamici complessi.
2. **Behavior Trees (BT):**
   - Alberi diretti aciclici composti da Composite (`Sequence`, `Selector`), Decorator e Action Nodes;
   - Ottima reattività via tick, ma forte tendenza al rigonfiamento (*tree bloat*) quando si devono gestire interruzioni e cambi di priorità.
3. **Utility AI:**
   - Decision-making continuo basato su curve di utilità matematiche pesate;
   - Valutazione elastica ma priva di pianificazione strategica multi-step.
4. **Hierarchical Task Networks (HTN) & GOAP:**
   - Pianificazione automatica di azioni con precondizioni ed effetti (es. *F.E.A.R.*, *Horizon Zero Dawn*).

### 2.2 Il Budget Computazionale e la Gestione dei Millisecondi
- Una frazione ridotta del frame time totale (tipicamente **1.0 - 2.5 ms per frame**) è allocata per l'intero sottosistema di AI logica di tutti gli NPC presenti nella scena.
- Qualsiasi allocazione dinamica di memoria sull'heap durante il render loop provoca frammentazione della memoria e cache thrashing.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Benchmark e Motivazione Architetturale:** Millington definisce i requisiti non funzionali che hanno guidato la progettazione di *VESNAPRO C++*: zero allocazioni dinamiche non controllate nel ciclo principale, tempo di decisione logica < 0.1 ms per agente e footprint di memoria compatto.
2. **Confronto Sperimentale:** I capitoli della tesi confrontano il modello deliberativo BDI di *VESNAPRO* con FSM, BT e Utility AI esattamente lungo le metriche di complessità e scalabilità definite da Millington.
