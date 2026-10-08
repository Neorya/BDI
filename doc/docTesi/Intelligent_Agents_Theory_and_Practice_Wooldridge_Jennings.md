# Intelligent Agents: Theory and Practice

**Autori:** Michael Wooldridge e Nicholas R. Jennings  
**Anno:** 1995  
**Rivista:** *The Knowledge Engineering Review*, Vol. 10, Fascicolo 2, pp. 115–152  
**DOI / Link:** [10.1017/S0269888900008122](https://doi.org/10.1017/S0269888900008122)  
**File Associato:** `Intelligent_Agents_Theory_and_Practice_Wooldridge_Jennings.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Pubblicato nel 1995 su *The Knowledge Engineering Review*, questo saggio monumentale è l'articolo di rassegna più citato e autorevole nella storia dell'Intelligenza Artificiale Distribuita. Michael Wooldridge e Nicholas R. Jennings compiono un'operazione di fondamentale chiarificazione concettuale in un'epoca in cui il termine "agente" veniva usato a sproposito per qualsiasi script software. Gli autori forniscono le definizioni tassonomiche universalmente accettate di agente, esaminano le teorie logiche degli stati mentali, classificano tutte le architetture storiche di controllo e passano in rassegna i primi linguaggi per agenti.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction and Context
- L'evoluzione del calcolo: dai sistemi monolitici centralizzati ai sistemi aperti, distribuiti e cooperativi.
- Perché l'approccio ad agenti: delegare compiti ad entità autonome capaci di prendere decisioni per conto dell'utente in ambienti dinamici.

### Sezione 2: What is an Agent? (La Duplice Nozione di Agente)
Gli autori formalizzano la celebre distinzione tra nozione debole e forte:
1. **La Nozione Debole di Agente (Weak Notion):**
   Un sistema hardware o software che rispetta quattro proprietà comportamentali minime:
   - *Autonomia:* Capacità di operare senza l'intervento diretto dell'uomo, controllando le proprie azioni e il proprio stato interno;
   - *Reattività:* Capacità di percepire l'ambiente circostante e rispondere tempestivamente ai mutamenti contestuali;
   - *Proattività:* Capacità di perseguire attivamente obiettivi a lungo termine, prendendo l'iniziativa invece di limitarsi a reagire passivamente agli stimoli;
   - *Abilità Sociale:* Capacità di interagire, negoziare e cooperare con altri agenti o esseri umani tramite linguaggi di alto livello.
2. **La Nozione Forte di Agente (Strong Notion):**
   Un agente che, oltre alle proprietà deboli, è esplicitamente modellato attraverso **metafore antropomorfiche ed epistemiche** mutuate dalla filosofia della mente: credenze, desideri, intenzioni, obblighi morali, conoscenza ed emozioni (in particolare il modello BDI).

### Sezione 3: Agent Theories (Formalizzazioni Logiche degli Stati Mentali)
- Rassegna delle logiche multi-modali per la razionalità:
  - Logica delle credenze e della conoscenza (sistemi modali $KD45$ ed $S5$ con assiomi di introspezione positiva e negativa);
  - Logiche dell'azione e del tempo (Branching-time logic $CTL$, Linear-time $LTL$);
  - Le teorie fondative di Cohen & Levesque (*Intention as choice with commitment*) e di Rao & Georgeff ($BDI_{CTL^*}$).

### Sezione 4: Agent Architectures (Tassonomia dei Sistemi di Controllo)
Wooldridge e Jennings classificano le architetture di controllo in quattro grandi famiglie:
1. **Logic-Based Architectures (Architetture Simboliche):** L'agente mantiene una teoria logica del mondo e decide tramite deduzione automatica formale (es. *Concurrent METATEM*). Limite: lentezza intrattabile del theorem-proving in tempo reale.
2. **Reactive Architectures (Architetture Reattive Pure):** Sistemi privi di rappresentazione simbolica interna, basati su accoppiamenti diretti stimolo-risposta (es. *Subsumption Architecture* di Rodney Brooks: *"Intelligence without representation"*). Limite: miopia decisionale a lungo termine.
3. **BDI Architectures (Belief-Desire-Intention):** Il punto di equilibrio ottimale: deliberazione razionale su librerie di piani procedurali reattivi (es. PRS di Georgeff e Lansky).
4. **Layered / Hybrid Architectures (Architetture a Livelli):** Gerarchie di livelli di controllo verticali o orizzontali che uniscono riflessi reattivi a basso livello con pianificazione deliberativa ad alto livello (es. *TouringMachines* di Ferguson, *InterRRaP* di Müller).

### Sezione 5: Agent Languages
- Analisi dei primi linguaggi di programmazione per agenti: *Agent0* di Shoham, *PLACA* di Thomas, e le prime implementazioni di PRS.

### Sezione 6: Applications and Conclusions
- Panorama applicativo nel controllo industriale, nel monitoraggio di telecomunicazioni, nell'interfaccia utente avanzata e nei sistemi informativi aperti.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Inquadramento Concettuale della Tesi:**
   Il Capitolo 1 e 2 della tesi adottano la definizione formale di Wooldridge e Jennings: *VESNAPRO C++* si posiziona come un'architettura **BDI (Nozione Forte)** ottimizzata per soddisfare simultaneamente i vincoli computazionali della **Nozione Debole** (reattività a 60 FPS in ambiente videoludico).
2. **Superamento dei Limiti Storici dell'IA Simbolica:**
   Wooldridge e Jennings denunciano la lentezza delle architetture basate sulla logica. Traspilando la logica simbolica di AgentSpeak in codice C++ nativo e strutture Data-Oriented, *VESNAPRO* risolve proprio la storica debolezza prestazionale evidenziata dagli autori.
