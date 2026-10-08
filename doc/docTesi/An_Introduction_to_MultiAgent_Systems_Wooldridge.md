# An Introduction to MultiAgent Systems (Second Edition)

**Autore:** Michael Wooldridge  
**Anno:** 2009 (Seconda Edizione)  
**Editore:** John Wiley & Sons, Ltd.  
**ISBN:** 978-0-470-51946-2  
**File Associato:** `An_Introduction_to_MultiAgent_Systems_Wooldridge.pdf`

---

## 1. Obiettivo e Tesi Principale
Questo testo è il trattato accademico di riferimento a livello mondiale sui Sistemi Multi-Agente (MAS). Michael Wooldridge fornisce un inquadramento formale e rigoroso di tutti gli aspetti fondamentali: dalla definizione di agente autonomo e razionalità pratica, alle architetture deliberative BDI, ai protocolli di cooperazione, negoziazione, comunicazione inter-agente (FIPA-ACL, Speech Acts) e teoria dei giochi applicata a sistemi decentralizzati.

---

## 2. Architettura e Concetti Chiave

### 2.1 Proprietà Fondamentali dell'Agente Intelligente
Wooldridge formalizza i quattro attributi cardinali dell'agente:
1. **Autonomia:** Capacità di operare senza l'intervento diretto dell'uomo, controllando il proprio stato interno.
2. **Reattività:** Percezione dell'ambiente e risposta tempestiva ai mutamenti contestuali.
3. **Proattività:** Capacità di prendere l'iniziativa per perseguire obiettivi a lungo termine (*goal-directed behavior*).
4. **Abilità Sociale:** Capacità di interagire, negoziare e cooperare con altri agenti computazionali o umani.

### 2.2 Tassonomia delle Architetture di Controllo
- **Architetture Reattive Pure (Subsumption Architecture di Brooks):** Basate su regole stimolo-risposta prive di rappresentazione simbolica interna.
- **Architetture Deliberative / Simboliche (BDI):** Modelli espliciti di credenze, desideri e intenzioni che implementano la razionalità pratica limitata (*Resource-Bounded Practical Reasoning*).
- **Architetture Ibride (InterRRaP, TouringMachines):** Organizzate in livelli verticali o orizzontali (reattivo, deliberativo, cooperativo).

### 2.3 Teoria degli Atti Linguistici e Comunicazione FIPA
- Formalizzazione dei messaggi come azioni comunicative (*performatives*: `inform`, `request`, `cfp`, `propose`, `refuse`, ecc.) con condizioni preparatorie e precondizioni epistemiche.
- Protocolli di interazione multi-agente (Contract Net Protocol, Aste, Negoziazione argomentativa).

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Formalizzazione di Base della Tesi:** L'intero inquadramento teorico del Capitolo 2 (*Background*) e del Capitolo 3 (*Related Works*) poggia sulle definizioni tassonomiche di Wooldridge.
2. **Ciclo SENSE-DELIBERATE-ACT:** La tesi analizza criticamente il modello ciclico classico illustrato da Wooldridge, confrontandolo con la transizione a un modello *push-based* reattivo ottimizzato per ambienti grafici 3D e motori fisici (Godot 4).
