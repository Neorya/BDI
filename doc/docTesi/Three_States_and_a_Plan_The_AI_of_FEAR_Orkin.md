# Three States and a Plan: The AI of F.E.A.R.

**Autore:** Jeff Orkin (Lead AI Engineer presso Monolith Productions)  
**Anno:** 2006  
**Atti di Conferenza:** *Proceedings of the Game Developers Conference (GDC 2006)*  
**File Associato:** `Three_States_and_a_Plan_The_AI_of_FEAR_Orkin.pdf`

---

## 1. Obiettivo e Tesi Principale
In questa leggendaria presentazione a GDC 2006, Jeff Orkin svela l'architettura dell'Intelligenza Artificiale dello sparatutto tattico *F.E.A.R.* (2005), universalmente acclamata come uno dei vertici storici dell'AI nei videogiochi per la sua capacità di generare comportamenti tattici cooperativi e dinamici emergenti. Orkin dimostra che integrando una macchina a soli 3 stati (FSM) con un pianificatore automatico ad azioni guidate da obiettivi (**Goal-Oriented Action Planning**, GOAP basato su A* e STRIPS), è possibile eliminare completamente la complessità delle FSM tradizionali generando comportamenti infinitamente più sofisticati.

---

## 2. Architettura e Concetti Chiave

### 2.1 La Macchina a Stati Minima: I 3 Stati
Invece di creare FSM giganti con decine di stati (`Patrol`, `Attack`, `TakeCover`, `Flank`, `Reload`, `Flee`), l'intero sistema AI di *F.E.A.R.* è governato da soli **3 stati di alto livello**:
1. **`Goto` (Movimento):** Raggiungere la posizione di destinazione calcolata dal piano;
2. **`Animate` (Esecuzione Azione):** Eseguire l'animazione e l'azione fisica corrente (sparare, ribaltare un tavolo, lanciare una granata);
3. **`UseSmartObject` (Interazione Contesto):** Manipolare un oggetto speciale nella scena.

### 2.2 Goal-Oriented Action Planning (GOAP)
- **World State (Stato del Mondo):** Vettore compatto di bit/proprietà simboliche (es. `TargetIsDead = false`, `InCover = false`, `WeaponLoaded = true`).
- **Azioni (Action Pool):** Ogni azione possiede una lista di **Precondizioni** necessarie per attivarla, una lista di **Effetti** sullo stato del mondo e un **Costo**.
- **A* Planning:** Quando un agente seleziona un obiettivo prioritario (es. `KillEnemy`), il pianificatore esegue una ricerca A* a ritroso dallo stato di obiettivo desiderato fino allo stato corrente, trovando la sequenza di azioni a costo minimo.

### 2.3 Comportamenti Emergenti e Comunicazione Dinamica
I soldati nemici in *F.E.A.R.* comunicano verbalmente via radio non tramite copioni rigidi, ma annunciando a parole le azioni scelte a runtime dal piano (es. *"Flanking!"* o *"Cover me, reloading!"*), creando nel giocatore l'illusione realistica di un'intelligenza di squadra coordinata.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Parallelo Diretto tra GOAP e BDI:** La tesi analizza approfonditamente l'opera di Orkin nel Capitolo 3 (*Related Works*): sia GOAP che BDI decoupling la deliberazione dalle azioni imperative. Tuttavia, mentre GOAP calcola la sequenza di azioni tramite ricerca A* sull'intero spazio degli stati (operazione costosa nel caso pessimo), il BDI seleziona piani gerarchici pre-compilati tramite unificazione logica, risultando computazionalmente molto più veloce e deterministico.
2. **Smart Objects e Comunicazione Tattica:** I concetti di Smart Objects e vocalizzazione contestualizzata introdotti da Orkin sono stati direttamente presi a modello nello scenario applicativo di *VESNAPRO C++* in Godot 4 per gli agenti tattici che interagiscono con nodi della scena e coordinano le manovre via messaggi FIPA.
