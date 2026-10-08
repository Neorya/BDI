# Jadex: A BDI Reasoning Engine

**Autori:** Alexander Pokahr, Lars Braubach, Daniel Moldt  
**Anno:** 2005  
**Capitolo in:** *Multi-Agent Programming: Languages, Tools and Applications*, pp. 143–177, Springer  
**DOI / Link:** [10.1007/0-387-26350-0_6](https://doi.org/10.1007/0-387-26350-0_6)  
**File Associato:** `Jadex_A_BDI_Reasoning_Engine_Pokahr_Braubach.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
All'inizio degli anni 2000, la maggior parte dei framework per agenti industriali (come JADE - *Java Agent Development Framework*) si concentrava sulla conformità agli standard di comunicazione FIPA e sulla gestione dell'infrastruttura di rete distribuita, ma lasciava l'architettura decisionale interna dell'agente delegata a semplici macchine a stati finiti (FSM) o comportamenti imperativi primitivi. Viceversa, i sistemi BDI accademici costringevano gli sviluppatori ad utilizzare linguaggi logici dedicati (Prolog o AgentSpeak) difficili da integrare nei processi aziendali. Alexander Pokahr, Lars Braubach e Daniel Moldt (Università di Amburgo) introducono **Jadex**: un motore di ragionamento BDI a componenti attivi che permette di programmare agenti intelligenti utilizzando tecnologie software mainstream: **Java puro, XML e Object-Oriented Programming (OOP)**.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Capitolo

### Sezione 1: Introduction and Motivation
- Il problema dell'adozione dell'AOP (Agent-Oriented Programming) nell'industria del software: la curva di apprendimento ripida dei linguaggi logici dedicati.
- L'obiettivo di Jadex: abilitare la razionalità pratica BDI all'interno di architetture a componenti orientate agli oggetti, permettendo la coesistenza di stati mentali espliciti con librerie e framework Java standard.

### Sezione 2: Jadex Concepts and Architecture
Il capitolo formalizza i quattro pilastri dello stato mentale in Jadex:
1. **Belief Base Object-Oriented:**
   - Le credenze non sono predicati logici di primo ordine, ma veri e propri oggetti Java tipizzati;
   - Memorizzate come *Beliefs* (campi a valore singolo) o *Belief Sets* (collezioni dinamiche di oggetti Java);
   - Possibilità di definire *Dynamically Evaluated Beliefs* tramite espressioni logiche valutate su campi getter degli oggetti.
2. **Goal Base e Goal Lifecycle:**
   - Uno dei massimi contributi di Jadex: il goal come entità di prima classe dotata di un ciclo di vita a stati finiti:
     $$\text{Option} \longrightarrow \text{Active} \longrightarrow \text{Suspended} \longrightarrow \text{Completed / Failed}$$
   - Supporto a quattro tipi fondamentali di goal:
     - *PerformGoal:* Eseguire un'azione a prescindere dal risultato finale;
     - *AchieveGoal:* Raggiungere uno stato desiderato specificato da una condizione booleana;
     - *MaintainGoal:* Monitorare l'ambiente e riattivare contromisure non appena una condizione desiderata viene violata;
     - *QueryGoal:* Interrogare la conoscenza interna o esterna per estrarre informazioni.
3. **Plan Base:**
   - I piani sono classi Java ordinarie che estendono la classe base `Plan` e implementano il metodo `body()`;
   - Il corpo del piano può eseguire chiamate sincrone, operazioni di I/O, invocare metodi Java e attendere eventi con chiamate bloccanti (`waitFor()`).
4. **Agent Definition File (ADF):**
   - File XML strutturato che dichiara la configurazione statica dell'agente: credenze iniziali, tipi di goal ammessi, piani registrati, trigger di attivazione ed eventi gestiti.

### Sezione 3: The Reasoning Engine (Il Motore di Deliberazione)
- **Deliberazione sui Goal e Inibizione:**
  Jadex introduce gli **Archi di Inibizione** (*Inhibition Arcs*) dichiarati nell'ADF:
  - Permettono di definire relazioni di precedenza esplicite tra goal attivi (es. un goal di sopravvivenza inibisce automaticamente un goal di pulizia o pattugliamento senza dover complicare il codice dei piani).
- **Gestione delle Intenzioni e Concorrenza:**
  - Ogni intenzione attiva è un thread logico che avanza cooperativamente;
  - Supporto nativo al *Plan Failure Handling*: se un piano lancia un'eccezione Java, il motore intercetta il fallimento e tenta automaticamente piani alternativi associati allo stesso goal.

### Sezione 4: Integration with Middleware (JADE)
- Spiega come Jadex si innesta sopra la piattaforma JADE, ereditandone l'infrastruttura di comunicazione conforme agli standard FIPA-ACL (Directory Facilitator, Agent Management System, trasporto messaggi via RMI/IIOP/HTTP).

### Sezione 5: Practical Applications and Evaluation
- Presentazione di applicazioni nel commercio elettronico, nella simulazione di processi ospedalieri e nella gestione di reti logistiche.
- Discussione sui limiti di scalabilità: l'approccio basato su riflessione Java a runtime e parsing continuo di file XML introduce un overhead non trascurabile in memoria e tempo CPU.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Ciclo di Vita delle Intenzioni:**
   L'eleganza con cui Jadex formalizza gli stati dei goal (*Active, Suspended, Failed*) ha ispirato direttamente l'architettura della classe `Intention` nel runtime di *VESNAPRO C++*, consentendo la sospensione ordinata di azioni fisiche durative in attesa dei callback del motore Godot 4.
2. **Superamento dei Limiti di Jadex:**
   La tesi evidenzia i difetti di Jadex per il gaming real-time: l'uso pervasivo di XML a runtime e l'allocazione pesante di oggetti Java generano latenze inaccettabili per frame time di 16.6 ms. *VESNAPRO C++* sostituisce l'ADF XML con la traspilazione statica Ahead-of-Time in codice C++ nativo, eliminando ogni overhead di parsing a runtime.
