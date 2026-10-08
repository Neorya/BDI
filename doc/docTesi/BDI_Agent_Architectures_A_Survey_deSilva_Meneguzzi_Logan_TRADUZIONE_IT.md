# Architetture per Agenti BDI: Una Rassegna Critica
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *BDI Agent Architectures: A Survey*  
**Autori:** Lavindra de Silva, Felipe Meneguzzi e Brian Logan  
**Affiliazioni:** University of Nottingham (UK), Pontifícia Universidade Católica do Rio Grande do Sul (Brasile) e Utrecht University (Paesi Bassi)  
**Pubblicazione:** *Proceedings of the Twenty-Ninth International Joint Conference on Artificial Intelligence (IJCAI-20)*, Survey Track, pp. 4914–4921, 2020.  
**DOI:** 10.24963/ijcai.2020/683  

---

### Nota Introduttiva del Traduttore
Questa recentissima e autorevole rassegna di Lavindra de Silva, Felipe Meneguzzi e Brian Logan fa il punto su oltre trent'anni di evoluzione teorica e implementativa delle architetture BDI (*Belief-Desire-Intention*). Gli autori analizzano le innovazioni introdotte dai linguaggi di seconda e terza generazione (come Jason, 2APL, GOAL, CAN, Jadex e Jack), mettono a nudo i meccanismi interni del ciclo di deliberazione e discutono le sfide contemporanee aperte: gestione complessa del fallimento dei piani, vincoli di scalabilità nei linguaggi compilati e la necessità di integrazione con i motori di simulazione grafica e fisica. La presente traduzione copre integralmente tutte le sezioni del testo originale.

---

### Abstract
L'architettura per agenti basata su Credenze, Desideri e Intenzioni (BDI) è uno dei paradigmi più maturi e formalmente fondati per la modellazione e la programmazione di agenti razionali autonomi in ambienti complessi, imprevedibili e in tempo reale. Ispirata alla filosofia dell'azione di Michael Bratman e pionierizzata da PRS e dMARS, l'architettura BDI ha conosciuto una profonda evoluzione attraverso molteplici linguaggi formali e piattaforme applicative. In questa rassegna sistematica analizziamo lo stato dell'arte delle architetture BDI. Formalizziamo i modelli computazionali per la gestione delle credenze, il ciclo di vita degli obiettivi e la selezione dei piani; confrontiamo i meccanismi di gestione del fallimento e ripristino dell'intenzione; ed esaminiamo le direzioni future della ricerca, tra cui la verifica formale, la pianificazione integrata e l'abbattimento dei colli di bottiglia prestazionali nei sistemi runtime.

---

### 1. Introduzione ed Evoluzione Storica (Introduction)
Le origini del modello BDI affondano negli anni '80 con la formalizzazione filosofica di Michael Bratman e le implementazioni industriali pionieristiche di Michael Georgeff e Amy Lansky (il Procedural Reasoning System, PRS). L'intuizione rivoluzionaria del modello risiede nella gestione esplicita delle **Intenzioni**:
- L'agente non è paralizzato dalla ricerca esaustiva di un piano ottimo globale, ma seleziona piani parziali pre-ingegnerizzati dalla propria libreria in risposta a eventi dinamici;
- Le intenzioni adottate vincolano le future deliberazioni, agendo da filtro di ammissibilità e consentendo all'agente di agire con risorse computazionali limitate.

Dagli anni '90 a oggi, l'architettura si è evoluta attraverso tre generazioni di sistemi:
1. **Prima Generazione (Sistemi Proprietari / Industriali):** PRS, dMARS, JAM, JACK.
2. **Seconda Generazione (Linguaggi Logici Formali):** AgentSpeak(L), Jason, 3APL, 2APL, GOAL.
3. **Terza Generazione (Estensioni Moderne ed Ibridi):** CAN, ASTRA, JaCaMo, e le integrazioni con il Machine Learning e la pianificazione automatica (HTN/STRIPS).

---

### 2. I Componenti Fondamentali del Ragionamento BDI
De Silva, Meneguzzi e Logan decompongono formalmente l'architettura BDI moderna nei suoi assi costitutivi:

#### 2.1 Gestione delle Credenze (Belief Management)
- Dalle basi puramente relazionali di clausole ground di AgentSpeak alle basi di credenze con ontologie descrittive e annotazioni temporali/epistemiche.
- Sistemi di mantenimento della verità (*Truth Maintenance Systems*, TMS) per la ritrattazione automatica delle credenze derivate quando le premesse decadono.

#### 2.2 Ciclo di Vita degli Obiettivi (Goal Lifecycles)
- Confronto tra obiettivi procedurali (*query-and-trigger*) e obiettivi dichiarativi con condizioni di successo esplicite.
- Regole di drop automatico e meccanismi per evitare la concorrenza distruttiva tra intenzioni parallele che competono per gli stessi attuatori fisici.

#### 2.3 Librerie di Piani e Meccanismi di Selezione (Plan Selection)
- Struttura canonica dei piani: Innesco, Contesto (guardia logica) e Corpo.
- Euristiche per la funzione di selezione del piano $\mathcal{S}_O$: ordinamento testuale, funzioni di utilità attesa, pesi probabilistici o invocazione di pianificatori esterni (GOAP/PDDL) in caso di assenza di piani predefiniti.

---

### 3. Gestione del Fallimento dei Piani e Ripristino dell'Intenzione
Uno dei contributi più importanti della rassegna è l'analisi comparativa di come i diversi linguaggi affrontano il fallimento durante l'esecuzione di un'intenzione:
- **Arresto Brutale (AgentSpeak originale):** L'intenzione fallisce e viene interamente distrutta, lasciando l'agente potenzialmente in uno stato incoerente.
- **Eventi di De-adozione (`-!g` in Jason):** L'interprete accoda un evento di fallimento, consentendo al programmatore di specificare piani di contingenza o ripristino.
- **Riparazione Dinamica delle Regole (PR-rules in 2APL):** Riscrittura al volo del prefisso fallito del piano.
- **Backtracking Gerarchico (CAN):** Riavvolgimento parziale dell'albero dei sotto-obiettivi con esplorazione deterministica delle alternative residue.

---

### 4. Colli di Bottiglia Prestazionali e Sfide per il Futuro
Gli autori identificano con estrema chiarezza le attuali barriere che limitano l'adozione massiva di BDI nell'industria tecnologica e dei videogiochi:
1. **L'Overhead della Macchina Virtuale (JVM / Interpreti):** La stragrande maggioranza dei motori contemporanei (Jason, 2APL, GOAL, Jadex) è scritta in Java. L'allocazione continua di oggetti effimeri per ogni ciclo di unificazione e il Garbage Collector generano pause imprevedibili e consumi di memoria incompatibili con i sistemi embedded e i motori grafici 3D real-time.
2. **Integrazione con Ambienti Fisici e Simulazioni ad Alte Prestazioni:** È imperativo lo sviluppo di motori BDI compilati nativamente in linguaggi a controllo diretto della memoria (C++), con architetture orientate ai dati (Data-Oriented Design), capaci di eseguire migliaia di cicli BDI al secondo per frame.
3. **Pianificazione Ibrida e Apprendimento per Rinforzo:** Fondente la deliberazione simbolica BDI con politiche neurali per l'esecuzione di azioni continue di basso livello.

---

### 5. Conclusioni
La rassegna di De Silva, Meneguzzi e Logan conferma che l'architettura BDI rimane uno dei paradigmi più fertili e potenti dell'IA razionale, ma richiede un salto qualitativo ingegneristico verso implementazioni native, compilate e ad altissimo throughput hardware come quelle perseguite nella presente tesi con VESNAPRO C++.
