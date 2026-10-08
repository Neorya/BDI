# Programming Rational Agents in GOAL

**Autore:** Koen V. Hindriks  
**Anno:** 2009  
**Capitolo in:** *Multi-Agent Programming: Languages, Tools and Applications*, pp. 119–157, Springer  
**DOI / Link:** [10.1007/978-0-387-89299-3_4](https://doi.org/10.1007/978-0-387-89299-3_4)

---

## 1. Obiettivo e Tesi Principale
Koen Hindriks presenta la specifica, l'architettura formale e i principi di programmazione di **GOAL** (*Goal Oriented Agent Language*). GOAL è un linguaggio logico per agenti razionali che mette al centro il concetto di **dichiarative goals** (obiettivi dichiarativi), garantendo forti proprietà logiche di consistenza: un agente non può desiderare ciò che crede già vero (*blind commitment prevention*), e persegue i propri obiettivi finché essi non risultano verificati nella propria base di credenze.

---

## 2. Architettura e Concetti Chiave

### 2.1 Mental State e Mental State Conditions
Lo stato mentale di un agente GOAL è una coppia $\langle \Sigma, \Gamma \rangle$:
- $\Sigma$ (Belief Base): Insieme di formule logiche che rappresentano le credenze;
- $\Gamma$ (Goal Base): Insieme di formule congiuntive che rappresentano gli obiettivi a lungo termine.
- **Mental State Condition:** Regole della forma:
  $$\mathbf{a-goal}(\phi) \land \mathbf{bel}(\psi)$$
  che consentono all'agente di selezionare azioni solo quando desidera raggiungere $\phi$ e contemporaneamente crede che il contesto attuale sia $\psi$.

### 2.2 Action Rules e Regole di Transizione
I comportamenti sono governati da regole di azione:
$$\text{if } \mathbf{a-goal}(\phi) \land \mathbf{bel}(\psi) \text{ then } \text{Action}$$
Le azioni possono essere esterne (interazione con l'ambiente) o interne di aggiornamento mentale (`adopt(goal)`, `drop(goal)`, `insert(belief)`, `delete(belief)`).

### 2.3 Blind Commitment vs. Achievement
In GOAL, un obiettivo viene abbandonato istantaneamente non appena $\Sigma \models \phi$. Non esiste la necessità di codificare esplicitamente piani di pulizia: il sistema di deliberazione ripulisce automaticamente i goal completati, prevenendo comportamenti ridondanti.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Confronto Dichiarativo nel Capitolo Related Works:** La tesi analizza GOAL nel Capitolo 3 per evidenziare la distinzione tra linguaggi orientati ai piani procedurali (come AgentSpeak) e linguaggi orientati puramente agli obiettivi dichiarativi (GOAL).
2. **Ispirazione per la Rimozione Automatica dei Goal:** Il ciclo di esecuzione di *VESNAPRO C++* incorpora il principio di GOAL di eliminare dallo stack delle intenzioni qualsiasi sotto-obiettivo non appena la credenza target risulti soddisfatta, evitando esecuzioni futili di sotto-piani.
