# Plans and Resource-Bounded Practical Reasoning

**Autore:** Michael E. Bratman  
**Anno:** 1987 / 1999  
**Pubblicazione:** *Computational Intelligence*, Vol. 4, Fascicolo 4, pp. 349–355 (e fondamento del libro *Intention, Plans, and Practical Reasoning*, Harvard University Press)  
**File Associato:** `Plans_and_Resource-Bounded_Practical_Reasoning_Bratman.pdf`

---

## 1. Obiettivo e Tesi Principale
Questo è il capolavoro filosofico che ha dato origine all'intero paradigma **BDI**. Il filosofo Michael E. Bratman affronta il problema della razionalità pratica per agenti situati che operano sotto vincoli stringenti di tempo e capacità computazionale (*Resource-Bounded Agents*). Bratman dimostra che le intenzioni non sono meri desideri valutati probabilisticamente, ma stati mentali qualitativamente distinti dotati di una forza vincolante (*conduct-controlling commitment*) che consente all'agente di focalizzare l'azione e tagliare i costi computazionali della deliberazione continua.

---

## 2. Architettura e Concetti Chiave

### 2.1 I Due Ruoli Chiave delle Intenzioni
1. **Filtro di Ammissibilità (Filter of Admissibility):**
   - Una volta formata un'intenzione, tutte le opzioni future in conflitto con essa vengono automaticamente scartate a priori senza richiedere costose valutazioni comparative (*compatibility filter*).
2. **Guida per la Ragionamento Strumentale (Means-End Reasoning):**
   - L'intenzione agisce come una promessa a se stessi che guida la ricerca di sotto-piani operativi per soddisfare lo scopo prefissato.

### 2.2 Razionalità Pratica e Stabilità delle Intenzioni
- Un agente razionale perfetto dotato di risorse computazionali infinite potrebbe ricalcolare la decisione ottimale ad ogni istante temporale infinitesimo.
- Gli agenti reali (esseri umani e computer) possiedono risorse finite. Se riconsiderassero continuamente ogni decisione, cadrebbero nella paralisi deliberativa.
- Le intenzioni possiedono una necessaria **inerzia razionale**: devono persistere nel tempo e non devono essere riconsiderate a meno che non intervengano mutamenti ambientali significativi ed espliciti.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Giustificazione Filosofica e Matematica dell'Architettura:** La tesi dedica il Capitolo 2 all'analisi della teoria di Bratman. La scelta di adottare il modello BDI rispetto alla pura valutazione matematica di utilità (*Utility AI*) deriva dalla necessità di garantire la stabilità temporale delle decisioni degli NPC a 60 FPS.
2. **Esecuzione delle Intenzioni in C++:** In *VESNAPRO*, quando un agente adotta un piano, la struttura `Intention` incapsula il commitment di Bratman: l'agente prosegue l'avanzamento dei sotto-obiettivi finché il piano non giunge al termine naturale o un evento di interruzione esplicita non ne forza la riconsiderazione.
