# An Introduction to MultiAgent Systems (Second Edition)

**Autore:** Michael Wooldridge  
**Anno:** 2009 (Seconda Edizione)  
**Editore:** John Wiley & Sons, Ltd., Chichester, UK  
**ISBN:** 978-0-470-51946-2  
**File Associato:** `An_Introduction_to_MultiAgent_Systems_Wooldridge.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
La seconda edizione del trattato di Michael Wooldridge (University of Liverpool / Oxford) è universalmente considerata la summa accademica e il libro di testo definitivo a livello mondiale sui Sistemi Multi-Agente (MAS). Con oltre 480 pagine di trattazione rigorosa, Wooldridge unisce in un unico quadro concettuale organico l'intelligenza artificiale distribuita, la teoria dei giochi, la teoria della scelta sociale, i protocolli di comunicazione formali e le metodologie di ingegneria del software, offrendo la guida più completa mai scritta per comprendere e progettare società di agenti autonomi.

---

## 2. Struttura e Analisi Dettagliata per Parti e Capitoli del Libro

### Part I: Agents (Architetture dell'Agente Singolo)
- **Chapter 1: Introduction:** Origine dei MAS nel calcolo distribuito e nell'IA; definizioni di complessità aperta e decentralizzata.
- **Chapter 2: Intelligent Agents:** Formalizzazione matematica dell'ambiente e della funzione di controllo dell'agente:
  $$action: \mathcal{R}^E \longrightarrow \mathcal{A}$$
  dove $\mathcal{R}^E$ è la storia delle sequenze di esecuzioni ambientali e $\mathcal{A}$ è l'insieme delle azioni fisiche. Analisi dettagliata delle proprietà di autonomia, reattività, proattività e socialità.
- **Chapter 3: Deductive Reasoning Agents:** Agenti basati su dimostrazione automatica di teoremi, clausole di Horn e logica temporale (*Concurrent METATEM*), con dimostrazione dei limiti di complessità intrattabili.
- **Chapter 4: Practical Reasoning Agents (Il Modello BDI):** Trattazione magistrale della razionalità pratica di Bratman: deliberazione, mezzi-fini, la struttura del ciclo PRS, la formalizzazione di Rao e Georgeff e la sintassi fondamentale di AgentSpeak(L).
- **Chapter 5: Reactive and Hybrid Agents:** Architettura di sussunzione di Brooks (livelli di soppressione e inibizione senza simboli) e architetture ibride verticali/orizzontali (TouringMachines, InterRRaP).

### Part II: Multiagent Interactions (Teoria dei Giochi e Decisioni Collettive)
- **Chapter 6: Multiagent Interactions:** Teoria dei giochi strategica: matrici di payoff, strategie dominanti, equilibrio di Nash e analisi formale del Dilemma del Prigioniero (*Prisoner's Dilemma*).
- **Chapter 7: Making Group Decisions:** Teoria della scelta sociale, sistemi di voto (Pluralità, Borda, Condorcet) e dimostrazione del celebre **Teorema di Impossibilità di Arrow**.
- **Chapter 8: Forming Coalitions:** Giochi cooperativi a utilità trasferibile (TU games), valore di Shapley e il Core della coalizione.
- **Chapter 9: Allocating Scarce Resources (Aste):** Meccanismi di allocazione e teoria delle aste: Aste inglesi (ascendenti), Aste olandesi (discendenti), Aste in busta chiusa al primo prezzo e Aste di Vickrey al secondo prezzo con strategie verità-rivelanti dominanti.
- **Chapter 10: Bargaining (Negoziazione):** Modelli di negoziazione strategica basati su offerte alternate (modello di Rubinstein) con sconti temporali.

### Part III: Communication and Agreement (Comunicazione e Coordinamento)
- **Chapter 11: Communication:** Teoria degli atti linguistici di Austin e Searle, formalizzazione dei linguaggi KQML e dello standard **FIPA ACL** (parametri dei messaggi, performative, semantica formale delle condizioni di fattibilità ed effetti razionali).
- **Chapter 12: Working Together (Cooperative Problem Solving):** Il celebre **Contract Net Protocol (CNP)** di Smith: le quattro fasi cooperative di Annuncio del Compito (*Task Announcement*), Offerta (*Bidding*), Assegnazione (*Awarding*) e Consegna del Risultato (*Result Delivery*).

### Part IV: Methodologies and Applications
- **Chapter 13: Methodologies:** Metodologie di ingegneria del software orientate agli agenti (Gaia, Prometheus).
- **Chapter 14: Applications of Multiagent Systems:** Casi di studio industriali nel commercio elettronico, nella gestione di reti elettriche intelligenti (*Smart Grids*), nel monitoraggio ambientale e nei videogiochi.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Riferimento Bibliografico Primario della Tesi:**
   Il trattato di Wooldridge è citato estesamente in ogni capitolo della tesi:
   - Capitolo 2 (*Background*): adotta le definizioni di agente e di razionalità pratica BDI (Capitoli 2 e 4 di Wooldridge);
   - Capitolo 3 (*Related Works*): adotta la tassonomia comparativa tra agenti simbolici, reattivi e ibridi (Capitoli 3, 4, 5);
   - Capitolo 4 e 5 (*Architettura e Implementazione*): implementa i protocolli FIPA-ACL descritti nel Capitolo 11.
2. **Coordinamento di NPC in Godot 4:**
   I concetti di negoziazione e coordinamento cooperativo (Capitolo 12) sono stati presi a modello nello scenario applicativo della nostra tesi per consentire a squadre di bot autonomi di coordinare la pulizia di stanze o manovre tattiche in tempo reale.
