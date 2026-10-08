# Multiagent Systems

**Autrice:** Katia P. Sycara (Carnegie Mellon University)  
**Anno:** 1998  
**Rivista:** *AI Magazine*, Vol. 19, Fascicolo 2, pp. 79–92, American Association for Artificial Intelligence (AAAI)  
**DOI / Link:** [10.1609/aimag.v19i2.679](https://doi.org/10.1609/aimag.v19i2.679)  
**File Associato:** `Multiagent_Systems_Sycara.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Pubblicato nell'estate del 1998 su *AI Magazine*, questo articolo panoramico di Katia Sycara (The Robotics Institute, CMU) è uno dei manifesti concettuali più influenti dell'Intelligenza Artificiale Distribuita. Sycara delinea con lucidità e ampiezza di visione il passaggio storico dall'intelligenza artificiale monolitica e centralizzata (l'agente cartesiano isolato) alla nozione di **Intelligenza Distribuita Collettiva**: una società di agenti autonomi, eterogenei e cooperanti o in competizione, capace di risolvere problemi complessi che eccedono le capacità di qualsiasi singolo elaboratore individuale.

---

## 2. Struttura e Analisi Dettagliata per Sezioni dell'Articolo

### Sezione 1: Introduction: The Vision and Emergence of MAS
- **Il Cambiamento di Paradigma:** L'evoluzione di Internet e delle reti globali rende i problemi computazionali intrinsecamente distribuiti, aperti ed eterogenei.
- **Che cos'è un Sistema Multi-Agente:** Una rete di nodi decisionali autonomi (agenti) che interagiscono per risolvere problemi comuni, coordinandosi attraverso la comunicazione esplicita.

### Sezione 2: Characteristics and Motivations of Multiagent Systems
Sycara formalizza le sei caratteristiche strutturali e le motivazioni per adottare architetture MAS:
1. **Parallelismo Computazionale e Asincronia:** Distribuzione del carico di calcolo su nodi multipli;
2. **Modularità e Riuso del Software:** Aggiunta o sostituzione di agenti a runtime senza necessità di ricompilare o riavviare l'intero sistema monolitico;
3. **Robustezza e Tolleranza ai Guasti (*Fault Tolerance*):** La caduta di un singolo agente non blocca l'infrastruttura; le responsabilità possono essere riassegnate dinamicamente;
4. **Dominio Naturalmente Distribuito:** Molti problemi reali (logistica, reti di trasporto, sensori territoriali, mercati finanziari) sono spazialmente dislocati e non possiedono una vista globale dello stato;
5. **Integrazione di Sistemi Legacy:** Incapsulamento di software preesistenti e database storici all'interno di *Wrapper Agents* capaci di dialogare con la società di agenti;
6. **Gestione dell'Incertezza e delle Viste Parziali:** Gli agenti aggregano frammenti incompleti di informazione per formare un quadro situazionale coerente.

### Sezione 3: Key Technical Challenges in MAS Engineering
Sycara analizza le cinque sfide teoriche e ingegneristiche fondamentali:
- *Decomposizione e Allocazione dei Compiti:* Come partizionare un problema globale e assegnare i sotto-compiti agli agenti più adatti;
- *Coordinamento del Comportamento:* Evitare che le azioni degli agenti interferiscano distruttivamente tra loro (es. collisioni fisiche o contese su risorse scarse);
- *Comunicazione e Linguaggi di Interazione:* La necessità di protocolli formali e ontologie condivise;
- *Riconoscimento e Risoluzione dei Conflitti:* Gestione di agenti con obiettivi divergenti o credenze contraddittorie;
- *Rappresentazione degli Altri Agenti:* La capacità di ogni agente di mantenere un modello epistemico delle capacità, intenzioni e affidabilità dei partner (*Acquaintance Models*).

### Sezione 4: Coordination Strategies and Paradigms
- **Organizzazioni Gerarchiche e a Rete:** Strutture piramidali rigide vs. mercati decentralizzati orizzontali.
- **Contract Net Protocol (CNP):** Formalizzazione del modello ad annunci, offerte (*bids*) e assegnazioni.
- **Piani Condivisi (SharedPlans di Grosz e Kraus):** La nozione di intenzione congiunta (*Joint Intentions*): impegnarsi a cooperare per un obiettivo comune fino al suo completamento o alla notifica condivisa del suo fallimento.

### Sezione 5: Negotiation and Conflict Resolution
- Analisi delle tecniche di negoziazione automatica: protocolli ad offerte alternate, rilassamento dei vincoli, mediazione e argomentazione razionale.

### Sezione 6: Applications and Future Trajectories
- Applicazioni industriali storiche sviluppate al CMU: gestione della catena di fornitura (*Supply Chain Management*), agenti finanziari autonomi, pianificazione logistica militare e assistenti personali intelligenti.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Visione Architetturale della Tesi:**
   L'articolo di Sycara fornisce il quadro motivazionale di riferimento del Capitolo 1 e 2 della tesi: nei moderni videogiochi o mondi virtuali, la simulazione di folle o di squadre di NPC non deve essere un gigante monolitico centralizzato, ma una società di agenti decentralizzati e autonomi.
2. **Coordinamento di Squadra in Godot 4:**
   Le strategie di coordinamento e di *Joint Intention* descritte da Sycara sono implementate nello scenario applicativo di *VESNAPRO C++*: squadre di droni ed NPC collaborano per circoscrivere minacce o esplorare stanze comunicando tramite messaggi FIPA-ACL diretti.
