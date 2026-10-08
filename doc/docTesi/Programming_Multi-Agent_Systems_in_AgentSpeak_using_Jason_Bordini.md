# Programming Multi-Agent Systems in AgentSpeak using Jason

**Autori:** Rafael H. Bordini, Jomi Fred Hübner, Michael Wooldridge  
**Anno:** 2007  
**Editore:** John Wiley & Sons, Ltd.  
**ISBN:** 978-0-470-02941-1  
**File Associato:** `Programming_Multi-Agent_Systems_in_AgentSpeak_using_Jason_Bordini.pdf`

---

## 1. Obiettivo e Tesi Principale
Questo libro è il manuale e trattato fondamentale di riferimento per lo sviluppo di Sistemi Multi-Agente in **AgentSpeak** mediante la piattaforma **Jason**. Gli autori guidano il lettore attraverso l'intero spettro della tecnologia: dalle basi filosofiche del modello BDI, alla sintassi e semantica formale di AgentSpeak esteso, alla gestione della comunicazione inter-agente (FIPA-ACL), fino all'integrazione con ambienti simulati Java, alla personalizzazione del ciclo di ragionamento e all'applicazione in scenari pratici complessi.

---

## 2. Architettura e Concetti Chiave

### 2.1 La Sintassi Formale di AgentSpeak Esteso in Jason
- **Beliefs con Annotazioni:** `pos(10, 20)[source(sensor), confidence(0.95)]`.
- **Goals:** Achievement goals (`!clean_room`), Test goals (`?battery_level(B)`).
- **Piani:** Trigger, Contesto e Sequenza di azioni:
  ```agentspeak
  +!clean_room : not dusty & room(R) <- !move_to(R); vacuum.
  ```
- **Piani di Contingenza e Recovery:** Piani con trigger negativi `-!clean_room` attivati quando il piano principale fallisce.

### 2.2 Il Motore di Esecuzione e Ciclo di Vita delle Intenzioni
- Ogni intenzione è modellata come uno stack di frame di piano;
- Un sotto-obiettivo `!sub_goal` sospende il piano corrente e spinge un nuovo frame sullo stack dell'intenzione;
- Quando il sotto-obiettivo ha successo, il frame viene rimosso (*popped*) e il piano sottostante riprende l'esecuzione;
- Gestione della concorrenza multi-intenzione tramite round-robin interleaving.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Guida Primaria per il Transpiler C++:** La specifica sintattica e semantica descritta nel libro di Bordini, Hübner e Wooldridge è stata la specifica formale utilizzata per progettare il nostro parser AgentSpeak in Python.
2. **Implementazione dello Stack delle Intenzioni:** Nel runtime C++ di *VESNAPRO*, ogni istanza di `Intention` riproduce fedelmente il modello di stack di frame descritto nel libro, consentendo sub-goal ricorsivi e ripristino di contesto con semantica conforme a Jason.
