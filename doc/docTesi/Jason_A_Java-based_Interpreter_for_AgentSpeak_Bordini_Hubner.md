# Jason: A Java-based Interpreter for an Extended Version of AgentSpeak

**Autori:** Rafael H. Bordini e Jomi Fred Hübner  
**Anno:** 2005 / 2007  
**Pubblicazione:** *Proceedings of the 4th International Joint Conference on Autonomous Agents and Multiagent Systems (AAMAS 2005)*, ACM / Springer  
**File Associato:** `Jason_A_Java-based_Interpreter_for_AgentSpeak_Bordini_Hubner.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Sebbene Rao avesse formalizzato AgentSpeak(L) nel 1996, il linguaggio era rimasto un modello teorico astratto privo di un'implementazione open-source di livello industriale. Rafael Bordini e Jomi Hübner creano **Jason**, un interprete completo ed estendibile sviluppato in Java che trasforma AgentSpeak da formalismo accademico a piattaforma software di riferimento mondiale per la programmazione multi-agente, arricchendolo di costrutti per la comunicazione, l'annotazione epistemica e la gestione degli errori.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction and Background
- **Stato dell'Arte dei Sistemi MAS:** L'esigenza di disporre di un ambiente pratico, portabile ed estensibile per testare modelli di cooperazione e ragionamento razionale.
- **Scelta di AgentSpeak(L):** Tra tutti i linguaggi logici per agenti, AgentSpeak(L) viene scelto come base per la sua pulizia concettuale, che unisce la semplicità della programmazione logica alla reattività deliberativa di PRS.

### Sezione 2: Key Extensions to AgentSpeak in Jason
Il paper descrive le innovazioni introdotte da Jason rispetto alla specifica originaria di Rao:
1. **Annotazioni sui Termini Logici:**
   Ogni letterale di credenza può essere arricchito con una lista di annotazioni racchiuse tra parentesi quadre:
   ```agentspeak
   enemy_position(12, 45)[source(scout), confidence(0.85), timestamp(1045)]
   ```
   Di default, il sistema gestisce l'annotazione speciale `source(...)`, che traccia se la credenza deriva da percezione diretta (`source(percept)`), dall'agente stesso (`source(self)`) o da un messaggio di un altro agente (`source(agent_name)`).
2. **Supporto Nativo alla Comunicazione FIPA-ACL:**
   Introduzione dell'azione interna `.send(receiver, performative, content)` che incapsula lo standard FIPA:
   - Performative supportate: `tell`, `untell`, `achieve`, `unachieve`, `askOne`, `askAll`, `tellHow`, `untellHow`.
   - Il runtime si occupa automaticamente del routing dei messaggi e dell'inserimento dei relativi eventi nella coda dell'agente bersaglio.
3. **Piani di Contingenza e Gestione Fallimenti (`-!g`):**
   In AgentSpeak originale, se un'azione fallisce l'intenzione si blocca. Jason introduce eventi di cancellazione di goal (`-!g`), consentendo al programmatore di scrivere piani di recovery specifici per ripristinare lo stato o tentare percorsi alternativi.
4. **Internal Actions (.action):**
   Jason permette l'invocazione di azioni interne con prefisso punto (`.`), implementate come classi Java estensibili dall'utente per eseguire operazioni che esulano dalla pura logica (calcoli matematici, manipolazione stringhe, I/O).

### Sezione 3: The Architecture of the Jason Interpreter
- **Architettura Modulare:**
  - *Transition System Engine:* Il cuore esecutivo che implementa il ciclo di ragionamento a 10 fasi.
  - *Belief Base Manager:* Struttura dati per la memorizzazione e unificazione delle credenze con annotazioni.
  - *Plan Library Manager:* Gestione dell'indicizzazione dei piani tramite chiavi hash sul funtore del trigger.
  - *Circumstance ($\mathcal{C}$):* Lo stato istantaneo dell'agente contenente gli eventi pendenti, le intenzioni attive, le intenzioni sospese e la mailbox dei messaggi.
- **Ciclo di Deliberazione (The 10-Step Reasoning Cycle):**
  Dettaglio operativo delle dieci fasi eseguite sequenzialmente ad ogni ciclo di clock dell'interprete, dalla percezione dell'ambiente fino al rilascio delle intenzioni terminate.

### Sezione 4: Customization and Extensibility
- Gli sviluppatori possono personalizzare il comportamento dell'agente tramite sottoclassi Java:
  - *AgArch (Agent Architecture):* Personalizzazione dell'interfaccia di I/O (percezioni e azioni fisiche);
  - *Agent Class:* Personalizzazione delle funzioni di selezione ($\mathcal{S}_E, \mathcal{S}_O, \mathcal{S}_I$);
  - *BeliefBase Class:* Sostituzione del motore di memorizzazione delle credenze (es. basi di dati relazionali o indicizzazioni custom).

### Sezione 5: Experimental Evaluation and Conclusions
- Presentazione di casi d'uso concreti (inclusi scenari di robotica e competizioni di agenti come il Multi-Agent Contest).
- Analisi delle prestazioni e discussione dei lavori futuri verso la scalabilità concorrente.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Benchmark di Riferimento della Tesi:**
   Jason è il sistema con cui *VESNAPRO C++* si confronta sistematicamente nel Capitolo 6 (*Empirical Evaluation*). Il nostro compilatore C++ replica fedelmente le estensioni di Jason (annotazioni `source()`, trigger negativi `-!g`, azioni interne `.print`, `.length`, ecc.).
2. **Superamento dei Colli di Bottiglia di Jason:**
   L'analisi del codice di Jason rivela che ogni termine logico genera molteplici allocazioni di oggetti Java (`Literal`, `Atom`, `Structure`, `ListTerm`), innescando un pesante lavoro per il Garbage Collector. In *VESNAPRO C++*, l'intera gerarchia è sostituita da struct C++ contigue e varianti statiche, eliminando del tutto le pause di GC e abbattendo i tempi di unificazione di oltre il 95%.
