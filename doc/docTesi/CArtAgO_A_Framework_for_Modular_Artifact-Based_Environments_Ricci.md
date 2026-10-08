# CArtAgO: A Framework for Modular Artifact-Based Environments

**Autori:** Alessandro Ricci, Mirko Viroli, Andrea Omicini  
**Anno:** 2006 / 2009  
**Pubblicazione:** *Environment-Mediated Multi-Agent Systems (E4MAS)* / *Multi-Agent Programming: Languages, Tools and Applications*, pp. 101–136, Springer  
**File Associato:** `CArtAgO_A_Framework_for_Modular_Artifact-Based_Environments_Ricci.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Alessandro Ricci, Mirko Viroli e Andrea Omicini (Università di Bologna) introducono **CArtAgO** (*Common Artifact Infrastructure for Agent Open Environments*) fondando il paradigma **Agents & Artifacts (A&A)**. Gli autori denunciano un grave limite concettuale che ha caratterizzato la ricerca sui sistemi multi-agente per decenni: la tendenza a "iper-antropomorfizzare" qualsiasi elemento del software trasformando tutto in agente. In un sistema multi-agente autentico, l'ambiente non deve essere una scatola nera opaca o una collezione di altri agenti, ma un'entità computazionale di prima classe programmabile, strutturata come un insieme di **artefatti** (strumenti, risorse, canali, display) che gli agenti possono manipolare per raggiungere i propri scopi.

---

## 2. Struttura e Analisi Dettagliata per Sezioni dell'Opera

### Sezione 1: Introduction and the A&A Meta-Model
- **La Metafora Umana e Sociale:** Nella società umana esistono gli individui autonomi (agenti) e gli strumenti/infrastrutture che essi costruiscono e usano (artefatti: un martello, una lavagna, una bacheca, un orologio, una porta).
- **La Scissione Ontologica A&A:**
  - *Agenti:* Entità attive, autonome, proattive, goal-oriented, che incarnano i processi decisionali razionali (es. BDI);
  - *Artefatti:* Entità passive, reattive, deterministiche, prive di obiettivi propri, che incapsulano funzionalità, memorizzano stato osservabile e fungono da mediazione tra agenti e ambiente fisico.

### Sezione 2: Anatomy of an Artifact in CArtAgO
Ricci et al. formalizzano la struttura interna di un artefatto CArtAgO:
1. **Usage Interface (Operazioni):** L'insieme delle operazioni che gli agenti possono invocare atomicamente o in modo asincrono sull'artefatto (es. `press_button()`, `write_blackboard()`);
2. **Observable Properties (Proprietà Osservabili):** Variabili di stato esposte pubblicamente dall'artefatto (es. `temperature(21.5)`, `door_state(open)`). Quando una proprietà cambia, il framework genera automaticamente eventi di percezione nella base di credenze di tutti gli agenti che stanno osservando l'artefatto;
3. **Link Interface:** Meccanismi di interconnessione diretta che permettono a più artefatti di comporsi tra loro;
4. **Manual (Contratto Operativo):** Descrizione formale leggibile a runtime che specifica le precondizioni e le modalità d'uso dell'artefatto.

### Sezione 3: The CArtAgO Computational Infrastructure
- **Workspaces:** Ambienti logici distribuiti che raggruppano insiemi di artefatti e forniscono policy di controllo accessi (RBAC - Role-Based Access Control) per gli agenti.
- **Operazioni degli Agenti su Workspaces:** Primitivi universali per:
  - Creare artefatti (`makeArtifact`);
  - Focalizzare l'attenzione su un artefatto per riceverne le proprietà osservabili (`focus`);
  - Eseguire operazioni fisiche sull'artefatto (`use`).

### Sezione 4: Integration with BDI Platforms (The JaCaMo Stack)
- Dimostrazione di come CArtAgO si integri in modo trasparente con il linguaggio AgentSpeak all'interno dell'interprete Jason:
  ```agentspeak
  +!use_display(Text) : true <-
      ?lookupArtifact("main_display", DispId);
      use(DispId, print(Text)).
  ```
- L'integrazione è stata successivamente canonizzata nello stack unificato **JaCaMo** (Jason per gli agenti + CArtAgO per l'ambiente + Moise per l'organizzazione sociale).

### Sezione 5: Evaluation and Applications
- Casi di studio applicativi: sistemi di coordinamento per fabbriche automatizzate, lavagne di cooperazione multi-utente e simulazioni urbane.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Scena di Godot 4 come Ecosistema di Artefatti:**
   In *VESNAPRO C++*, il modello concettuale di CArtAgO è stato mappato direttamente sull'architettura della scena a nodi di Godot 4:
   - I nodi della scena (`Area3D`, sensori, interruttori, porte scorrevoli) agiscono ontologicamente come gli artefatti di Ricci et al.;
   - Gli agenti NPC non interagiscono con il mondo tramite polling continuo, ma "focalizzano" i nodi pertinenti ricevendo segnali fisici di Godot non appena lo stato cambia.
2. **Zero-Overhead Artifact Invocation:**
   Mentre in CArtAgO/JaCaMo l'invocazione di un'operazione su un artefatto richiede il passaggio attraverso il runtime Java e chiamate a metodi riflessivi, in *VESNAPRO C++* l'esecuzione di un'azione sull'ambiente avviene tramite chiamate dirette C++ alle API di Godot via GDExtension, azzerando i costi di mediazione.
