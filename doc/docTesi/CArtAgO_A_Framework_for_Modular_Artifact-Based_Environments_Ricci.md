# CArtAgO: A Framework for Modular Artifact-Based Environments

**Autori:** Alessandro Ricci, Mirko Viroli, Andrea Omicini  
**Anno:** 2006 / 2009  
**Pubblicazione:** *Environment-Mediated Multi-Agent Systems (E4MAS)* / *Multi-Agent Programming: Languages, Tools and Applications*, pp. 101–136, Springer  
**File Associato:** `CArtAgO_A_Framework_for_Modular_Artifact-Based_Environments_Ricci.pdf`

---

## 1. Obiettivo e Tesi Principale
Il paper e capitolo introduce il framework **CArtAgO** (*Common Artifact Infrastructure for Agent Open Environments*) basato sul meta-modello **Agents & Artifacts (A&A)**. Gli autori affrontano il problema della modellazione dell'ambiente nei Sistemi Multi-Agente (MAS), tradizionalmente trascurato a favore dell'architettura dell'agente singolo. L'approccio A&A eleva l'ambiente a entità computazionale di prima classe (*first-class abstraction*), composto da strumenti e risorse manipolabili detti **artefatti** (*artifacts*).

---

## 2. Architettura e Concetti Chiave

### 2.1 Il Meta-Modello Agents & Artifacts (A&A)
L'ontologia dei sistemi multi-agente viene scissa in due entità ontologicamente distinte:
1. **Agenti:** Entità attive, autonome, proattive e goal-oriented che incarnano i processi decisionali e deliberativi (es. agenti BDI).
2. **Artefatti:** Entità passive, reattive e programmabili che fungono da risorse, strumenti, canali di comunicazione, regolatori di accesso e periferiche di mediazione per gli agenti.

### 2.2 Anatomia di un Artefatto
Un artefatto in CArtAgO è definito da:
- **Usage Interface (Operazioni):** Insieme di operazioni che gli agenti possono invocare atomicamente o in modo asincrono.
- **Observable Properties:** Variabili dinamiche esposte dall'artefatto che gli agenti possono osservare direttamente, traducendosi in eventi di percezione logica.
- **Link Interface:** Meccanismi di interconnessione diretta tra artefatti diversi.
- **Manual (Machine-Readable Contract):** Descrizione formale delle modalità di utilizzo dell'artefatto.

### 2.3 Workspaces e Integrazione con AgentSpeak/Jason (JaCaMo)
CArtAgO introduce i concetti di *Workspace* (ambienti logici distribuiti) e un'integrazione fluida con Jason all'interno del noto stack **JaCaMo** (Jason + CArtAgO + Moise). Gli agenti eseguono operazioni con `?focus(ArtId)` o `?makeArtifact(...)` e subiscono percezioni automatiche al variare delle proprietà osservabili.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **La Scena Godot come Rete di Artefatti:** In *VESNAPRO C++*, i nodi del motore grafico (es. `Area3D`, sensori `RayCast3D`, porte, veicoli) si comportano concettualmente come gli artefatti di CArtAgO.
2. **Percezione e Azione Diretta:** Invece di richiedere la complessa infrastruttura Java di CArtAgO, *VESNAPRO* implementa l'interfaccia ad artefatto attraverso il binding C++ nativo di Godot (GDExtension), esponendo metodi ed eventi fisici direttamente alla base di credenze dell'agente.
