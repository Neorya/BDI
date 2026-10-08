# BDI Agent Architectures: A Survey

**Autori:** Lavindra de Silva, Felipe Meneguzzi, Brian Logan  
**Anno:** 2020  
**Atti di Conferenza:** *Proceedings of the Twenty-Ninth International Joint Conference on Artificial Intelligence (IJCAI-20)*, pp. 4847–4854, International Joint Conferences on Artificial Intelligence Organization  
**DOI / Link:** [10.24963/ijcai.2020/675](https://doi.org/10.24963/ijcai.2020/675)  
**File Associato:** `BDI_Agent_Architectures_A_Survey_deSilva_Meneguzzi_Logan.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Presentato a IJCAI 2020, questo survey sistematico e rigoroso offre una retrospettiva critica su oltre trent'anni di evoluzione delle architetture BDI (Belief-Desire-Intention). Gli autori (esperti internazionali di Cambridge, PUCRS e Nottingham) analizzano la complessa costellazione di piattaforme BDI sviluppate dalla comunità scientifica (PRS, dMARS, JACK, Jason, Jadex, 2APL, GOAL, Astra, CAN) per identificare i modelli concettuali comuni, le discrepanze implementative e, soprattutto, i **limiti strutturali non risolti** che hanno impedito alle architetture BDI di imporsi nell'industria del software convenzionale e nei motori di simulazione real-time.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Survey

### Sezione 1: Introduction and Scope
- Ripercorre l'origine delle architetture BDI dalla filosofia della razionalità pratica di Bratman fino alle prime realizzazioni industriali (PRS di Georgeff e Lansky).
- Obiettivo del survey: fornire una classificazione analitica comparativa lungo le quattro dimensioni cardinali dell'agente razionale: Credenze, Obiettivi, Piani e Ciclo di Deliberazione.

### Sezione 2: Background: The BDI Abstraction
- L'astrazione fondamentale: l'agente è situato in un ambiente dinamico e opera selezionando dinamicamente librerie di piani pre-programmati in risposta a eventi ambientali.
- Contrasto fondamentale con la pianificazione classica automatica (*first-principles planning*): il BDI non genera piani cercando nello spazio di tutti gli stati possibili, ma effettua una selezione guidata dal contesto di ricette procedurali gerarchiche, riducendo drasticamente il costo computazionale a runtime.

### Sezione 3: Approaches to Beliefs
Gli autori classificano le modalità di gestione della conoscenza:
- **Rappresentazione:** Clausole del primo ordine (Jason, 2APL, GOAL), oggetti tipizzati Java (Jadex), o ontologie Description Logic (OWL-DL).
- **Inference & Consistency:** La maggior parte delle piattaforme adotta un'assunzione di mondo chiuso locale (*Negation as Failure*), limitando l'inferenza a clausole di Horn per salvaguardare la trattabilità asintotica.
- **Belief Update & Revision:** Transizione tra aggiornamenti immediati e modelli formali di Belief Revision (AGM); evidenziano come la revisione di credenze formale sia quasi sempre omessa nelle implementazioni reali per motivi di efficienza.

### Sezione 4: Approaches to Goals (Il Ciclo di Vita del Desiderio)
La sezione analizza la transizione storica dai goal puramente procedurali ai goal dichiarativi:
- **Obiettivi Procedurali (AgentSpeak classico):** Semplici etichette che innescano l'adozione di un piano sullo stack.
- **Obiettivi Dichiarativi Moderni (Jadex, 2APL, GOAL):** Entità di prima classe con stati espliciti (*Inactive, Active, Suspended, Succeeded, Failed*).
- **Tipologie di Goal:**
  - *Perform:* Eseguire una sequenza di azioni;
  - *Achieve:* Portare il mondo in uno stato soddisfacente;
  - *Maintain:* Mantenere una condizione vera nel tempo intervenendo solo quando violata;
  - *Query:* Interrogare lo stato epistemico.
- **Gestione dei Conflitti:** Rassegna dei meccanismi di inibizione e deliberazione tra obiettivi mutualmente esclusivi.

### Sezione 5: Approaches to Plans
- **Struttura dei Piani:** Trigger, Contesto e Corpo.
- **Plan Selection:** Come le piattaforme scelgono tra molteplici piani applicabili (funzioni di preferenza, utilità locale, euristica deterministica di ordine nel file).
- **Failure Handling:** Meccanismi di intercettazione dei fallimenti:
  - Piani negativi (`-!g` in Jason);
  - Plan Repair Rules (2APL);
  - Retry automatico con piani alternativi (CAN, dMARS).

### Sezione 6: Approaches to the Deliberation Cycle
- Analisi comparativa dei motori di esecuzione:
  - Modelli single-threaded a interleaving cooperativo;
  - Modelli multi-threaded a thread per agente o per intenzione;
- **Il Collo di Bottiglia del Tempo Reale:** Gli autori evidenziano che la quasi totalità delle piattaforme esistenti (Jason, Jadex, 2APL, GOAL) gira su **Java Virtual Machine (JVM)**, soffrendo di:
  - Garbage collection non predicibile;
  - Latenze di unificazione su grafi di oggetti;
  - Difficoltà di integrazione in-process con motori grafici 3D e fisici scritti in C++ o C#.

### Sezione 7: Open Challenges and Future Directions
Gli autori identificano le frontiere aperte:
1. *Integrazione con il Machine Learning e Reinforcement Learning;*
2. *Formal Verification e Model Checking per agenti complessi;*
3. *Scalabilità Massiva e Runtime Nativi ad Alte Prestazioni per simulazioni complesse.*

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Giustificazione Accademica della Nostra Ricerca:**
   La Sezione 6 di de Silva, Meneguzzi e Logan formula con precisione scientifica il gap tecnologico che la tesi *VESNAPRO C++* si propone di colmare: superare l'era dei runtime BDI confinati su JVM, creando un'architettura compilata nativa in C++ adatta all'esecuzione deterministica a 60 FPS in engine commerciali (Godot 4).
2. **Schema Tassonomico del Capitolo Related Works:**
   La classificazione comparativa delle piattaforme BDI presentata nel Capitolo 3 della tesi (`TEXsi/related.tex`) adotta fedelmente le categorie analitiche definite da questo survey.
