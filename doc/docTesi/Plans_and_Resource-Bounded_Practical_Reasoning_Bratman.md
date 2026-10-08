# Plans and Resource-Bounded Practical Reasoning

**Autore:** Michael E. Bratman  
**Anno:** 1987 / 1988  
**Pubblicazione:** *Computational Intelligence*, Vol. 4, Fascicolo 4, pp. 349–355 (sintesi fondativa dell'opera *Intention, Plans, and Practical Reasoning*, Harvard University Press, 1987)  
**File Associato:** `Plans_and_Resource-Bounded_Practical_Reasoning_Bratman.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Michael E. Bratman affronta il problema filosofico e computazionale della razionalità per agenti situati che operano sotto vincoli rigidi di tempo, memoria e capacità di elaborazione (*Resource-Bounded Agents*). La teoria filosofica dell'azione tradizionale (da Aristotele a Donald Davidson) riduceva la mente umana a due soli atteggiamenti: **Credenze** (informazione) e **Desideri** (motivazione), considerando l'intenzione come un mero derivato passivo. Bratman dimostra che questo modello bipolare è inadeguato per spiegare la coordinazione nel tempo e l'efficienza decisionale degli agenti finiti, proponendo le **Intenzioni** come stati mentali autonomi irriducibili.

---

## 2. Struttura e Analisi Dettagliata per Sezioni dell'Opera

### Sezione 1: The Problem of Resource-Bounded Practical Reasoning
- **Agenti Ideali vs. Agenti Finiti:** Un agente ideale con risorse computazionali illimitate potrebbe calcolare l'azione ottimale ricalcolando la massima utilità attesa ad ogni istante infinitesimo.
- **La Trappola della Deliberazione Continua:** Un agente reale dotato di risorse limitate che riconsiderasse costantemente tutte le alternative soccomberebbe alla paralisi computazionale: il tempo speso a decidere impedirebbe di agire tempestivamente.
- **I Piani come Soluzione:** Gli agenti finiti devono fare affidamento su piani parziali stabili nel tempo per strutturare la propria attività futura e ridurre lo spazio di ricerca decisionale.

### Sezione 2: Intentions as Distinct Mental States
Bratman stabilisce le proprietà uniche che distinguono le intenzioni dai semplici desideri:
1. **Condotta Controllante (Conduct-Controlling Force):** Avere un desiderio non implica agire; avere un'intenzione significa essersi impegnati ad agire quando il momento sarà giunto.
2. **Stabilità Razionale (Stability / Inertia):** Le intenzioni possiedono una naturale resistenza alla revisione continua. Non vengono ridiscusse ad ogni ciclo a meno che non intervengano informazioni rilevanti impreviste.
3. **Consistenza Forte (Strong Consistency):** Un agente può avere desideri mutuamente incompatibili (es. voler comprare una casa e voler viaggiare per il mondo), ma non può razionalmente formare intenzioni contemporanee che sa essere incompatibili tra loro o con le proprie credenze.

### Sezione 3: The Dual Role of Intentions in Practical Reasoning
Le intenzioni svolgono due compiti computazionali cardine:
- **1. Filtro di Ammissibilità (Screen of Admissibility):**
  L'adozione di un'intenzione $I$ crea un contesto restrittivo: qualsiasi nuova opzione decisionale $O$ che sia incompatibile con $I$ o con i piani di supporto ad essa associati viene scartata a priori senza alcun bisogno di calcolarne l'utilità, riducendo drasticamente lo spazio combinatorio delle decisioni future.
- **2. Guida per il Ragionamento Strumentale (Means-End Reasoning):**
  L'intenzione agisce come una promessa a se stessi che pone un problema computazionale: *"Come posso realizzare $I$?"*. Questo stimola la ricerca di sotto-piani operativi che riempiono i dettagli mancanti del piano parziale.

### Sezione 4: Reconsideration of Intentions (Razionalità della Riconsiderazione)
Bratman affronta il delicato dilemma tra stabilità e reattività:
- Quando è razionale riconsiderare un'intenzione?
- Se l'agente non riconsidera mai, diventa rigido, ottuso e suicida (*fanatical / stubborn agent*), continuando a perseguire piani falliti.
- Se riconsidera troppo spesso, diventa volubile, instabile e inefficiente (*indecisive agent*).
- La soluzione razionale consiste nell'utilizzare **meccanismi di filtro involontari / non-deliberativi** (guidati da percezioni e allarmi critici) che innescano la riconsiderazione solo al verificarsi di rotture contestuali evidenti.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Fondamento Filosofico del Progetto:**
   L'intero Capitolo 2 della tesi (*Background*) si appoggia sull'opera di Bratman per giustificare la scelta del paradigma BDI rispetto ad approcci puramente matematici (Utility AI) o procedurali rigidi (FSM).
2. **Implementazione del Filtro di Ammissibilità:**
   In *VESNAPRO C++*, quando un NPC adotta un piano per un obiettivo primario, le intenzioni attive vincolano l'esecuzione impedendo che stimoli secondari a bassa priorità interrompano l'azione, salvaguardando il budget temporale del frame loop.
3. **Reconsideration Triggered by Godot Signals:**
   I filtri non-deliberativi di Bratman sono implementati direttamente tramite i segnali fisici di Godot (`body_entered`, `area_entered`): solo eventi fisici critici generano interrupt nella coda eventi dell'agente, forzando la riconsiderazione del piano in microsecondi senza sprecare cicli CPU in polling continuo.
