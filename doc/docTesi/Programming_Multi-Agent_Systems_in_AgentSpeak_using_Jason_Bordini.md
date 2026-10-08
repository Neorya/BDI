# Programming Multi-Agent Systems in AgentSpeak using Jason

**Autori:** Rafael H. Bordini, Jomi Fred Hübner, Michael Wooldridge  
**Anno:** 2007  
**Editore:** John Wiley & Sons, Ltd., Chichester, UK  
**ISBN:** 978-0-470-02941-1  
**File Associato:** `Programming_Multi-Agent_Systems_in_AgentSpeak_using_Jason_Bordini.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Questo volume è il testo sacro e il manuale completo di ingegneria del software per i sistemi multi-agente basati sul paradigma BDI. Gli autori forniscono una trattazione esaustiva che spazia dalla filosofia della mente e della razionalità pratica, alla sintassi e semantica formale di AgentSpeak esteso, fino all'implementazione dettagliata di ogni singolo componente del framework Jason. Il testo costituisce la specifica formale di riferimento per qualsiasi ricercatore o sviluppatore che intenda comprendere o re-implementare il modello AgentSpeak.

---

## 2. Struttura e Analisi Dettagliata per Capitoli del Libro

### Capitolo 1: Introduction to Multi-Agent Systems and BDI
- **Fondamenti dei MAS:** Sistemi decentralizzati, aperti e composti da entità eterogenee.
- **La Razionalità Pratica BDI:** Richiamo formale alla teoria di Bratman; spiegazione della distinzione tra ragionamento deliberativo (cosa fare) e strumentale (come farlo).
- **Perché AgentSpeak:** Confronto tra linguaggi dichiarativi logici e linguaggi imperativi concorrenti (Java, C++), evidenziando la naturalezza con cui i pattern decisionali BDI sono espressi in AgentSpeak.

### Capitolo 2: The AgentSpeak Language
- **Sintassi Completa:**
  - Formule atomiche, termini, costanti numeriche e stringhe;
  - Credenze con annotazioni (`b[ann1, ann2]`);
  - Obiettivi di raggiungimento (`!g`) e di test (`?g`);
  - Piani: Triggering events, contesti logici con operatori booleani (`&`, `|`, `not`), e sequenze di body con azioni, sotto-obiettivi e annotazioni.
- **Regole di Esecuzione dei Piani:** Dettaglio sulle modalità di unificazione del contesto e binding delle variabili logiche.

### Capitolo 3: The Jason Agent Programming Platform
- **Componenti della Piattaforma:** L'interprete, l'architettura MAS2J per la configurazione dei progetti, l'ambiente simulato (`Environment`) e l'infrastruttura di comunicazione (Centralised, JADE).
- **Configurazione di Sistemi Multi-Agente:** Definizione di scenari con decine di agenti concorrenti operanti nello stesso ambiente virtuale.

### Capitolo 4: The Reasoning Cycle (Il Ciclo di Deliberazione Formale)
Trattazione approfondita e rigorosa delle dieci fasi del ciclo di ragionamento:
1. *Perceiving the environment:* Raccolta dei percepts e conversione in credenze annotate;
2. *Updating the belief base:* Allineamento della base di credenze (aggiunte e cancellazioni con gestione della consistenza);
3. *Receiving communication:* Smistamento dei messaggi in arrivo nella mailbox;
4. *Selecting an event:* Selezione deterministica o personalizzata dell'evento da processare;
5. *Retrieving relevant plans:* Filtraggio dei piani il cui trigger unifica con l'evento;
6. *Checking applicability:* Valutazione logica delle guardie contestuali contro le credenze;
7. *Selecting a plan:* Risoluzione delle ambiguità tra piani applicabili multipli;
8. *Updating intentions:* Inserimento del piano nello stack delle intenzioni;
9. *Selecting an intention:* Scheduling dell'intenzione da far avanzare;
10. *Executing one step:* Esecuzione atomica del passo corrente e gestione dei side effect fisici.

### Capitolo 5: Concurrency and Intention Execution
- **Modello di Concorrenza:** Come Jason gestisce le intenzioni concorrenti all'interno dello stesso agente.
- **Intention Stacks:** Quando un piano invoca `!sub_goal`, un nuovo frame di piano viene impilato (*pushed*) sopra il piano chiamante. Il piano chiamante rimane sospeso finché il sotto-obiettivo non è completato con successo.
- **Intention Suspension:** Meccanismi di sospensione temporanea delle intenzioni in attesa di eventi esterni o risposte asincrone (`.wait`).

### Capitolo 6: Communication and Multi-Agent Interaction
- **Primitivi FIPA-ACL:** Analisi formale di ogni performativa:
  - `.send(ag, tell, fact)`: Informa l'agente $ag$ di un fatto;
  - `.send(ag, achieve, goal)`: Richiede all'agente $ag$ di adottare un obiettivo;
  - `.send(ag, askOne, query, answer)`: Interroga sincronicamente o asincronicamente la base di credenze altrui.
- **Protocolli di Cooperazione:** Implementazione del Contract Net Protocol (CNP) e di aste distribuite in AgentSpeak.

### Capitolo 7: Environment Programming
- **La Classe Java `Environment`:** Come connettere gli agenti a simulazioni esterne tramite metodi `init()`, `executeAction()` e `updatePercepts()`.
- **Sincronizzazione Agente-Ambiente:** Problematiche di concorrenza tra il thread dell'ambiente fisico e i thread dei cicli di deliberazione degli agenti.

### Capitolo 8: Advanced Features: Meta-Programming and Customization
- **Meta-Eventi e Meta-Piani:** Piani speciali che intercettano il fallimento di altri piani o la selezione delle opzioni.
- **Personalizzazione del Ciclo:** Override delle funzioni di selezione ($\mathcal{S}_E, \mathcal{S}_O, \mathcal{S}_I$) in Java per implementare politiche a priorità o basate su scadenze temporali (*deadline-aware scheduling*).

### Capitolo 9: Formal Semantics of Extended AgentSpeak
- Formalizzazione matematica completa mediante sistemi di transizione operazionali strutturati (SOS - *Structured Operational Semantics* di Plotkin), stabilendo le regole esatte per ogni transizione di stato.

### Capitolo 10: Case Studies and Practical Applications
- Esempi completi e complessi di sviluppo: simulazioni di soccorso in calamità naturali (RoboCup Rescue), sistemi di trasporto intelligenti e automazione industriale.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La "Bibbia" delle Specifiche di Progetto:**
   L'intero progetto *VESNAPRO C++* è stato concepito avendo il testo di Bordini, Hübner e Wooldridge come specifica formale di riferimento assoluto. Ogni costrutto supportato dal nostro compilatore (clausole, annotazioni, trigger, semantica dello stack di intenzioni) è stato convalidato a fronte delle definizioni del Capitolo 2 e 4.
2. **Dal Modello a Oggetti Java al Modello C++ Data-Oriented:**
   Il libro descrive l'implementazione in termini di gerarchie di classi Java e thread concorrenti per agente. *VESNAPRO C++* reingegnerizza questa architettura:
   - Sostituisce i thread concorrenti della JVM con un modello cooperativo a tick singolo su thread principale;
   - Sostituisce la classe Java `Environment` con il binding C++ diretto ai nodi di Godot 4 via GDExtension, eliminando ogni intermediario.
