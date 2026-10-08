# 2APL: A Practical Agent Programming Language

**Autore:** Mehdi Dastani  
**Anno:** 2008  
**Rivista:** *Autonomous Agents and Multi-Agent Systems (JAAMAS)*, Vol. 16, Fascicolo 3, pp. 214–248  
**DOI / Link:** [10.1007/s10458-008-9036-y](https://doi.org/10.1007/s10458-008-9036-y)  
**File Associato:** `2APL_A_Practical_Agent_Programming_Language_Dastani.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 2008, Mehdi Dastani (Utrecht University) introduce **2APL** (*A Practical Agent Programming Language*), una pietra miliare nello sviluppo dei linguaggi BDI orientati agli agenti. Dastani affronta una delle criticità strutturali più sentite della prima generazione di linguaggi ad agenti (come AgentSpeak puro o 3APL): la rigida separazione o il cattivo bilanciamento tra costrutti logico-dichiarativi (stati mentali, credenze, formule del primo ordine) e costrutti imperativi (sequenze di azioni, cicli, condizioni di branching, manipolazione dello stato esterno). 2APL offre una sintassi unificata, elegante ed altamente espressiva, accompagnata da una semantica operazionale formale a sistemi di transizione, introducendo meccanismi di prima classe per la riparazione dei piani (*Plan Repair*) e la gestione dei fallimenti a runtime.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction
- **Il Contesto della Programmazione Orientata agli Agenti (AOP):** Necessità di un linguaggio che tratti l'autonomia, la proattività e l'interazione sociale come primitive native di programmazione anziché come pattern imperativi ad-hoc.
- **La Filosofia di 2APL:** Integrare formalmente in un unico runtime la logica dichiarativa delle credenze e degli obiettivi con costrutti imperativi adatti all'ingegneria del software moderna (gestione eccezioni, azioni bloccanti, invocazione di servizi esterni).

### Sezione 2: Individual Agent Concepts and Syntax
Dastani formalizza la configurazione mentale dell'agente individuale come una quintupla $\langle B, G, \Pi, \Theta, \Gamma \rangle$:
1. **Belief Base ($B$):** Insieme di clausole di Horn e formule di primo ordine che rappresentano le convinzioni attuali sul mondo e sullo stato interno.
2. **Goal Base ($G$):** Insieme di formule congiuntive che rappresentano gli stati desiderati dall'agente. 2APL impone un principio di consistenza essenziale: un goal $g \in G$ non può essere creduto vero ($B \not\models g$).
3. **Plan Base ($\Pi$):** Sequenze di piani imperativi in esecuzione, composti da:
   - *Basic Actions:* Azioni di aggiornamento mentale (`add`, `adopt`, `drop`), azioni di interazione con l'ambiente esterno (*Environment Actions*), e azioni di comunicazione;
   - *Control Structures:* Sequenziamento (`;`), branching condizionale (`if-then-else`), e iterazione (`while-do`).
4. **Rule Base ($\Theta$):** Tre categorie distinte di regole di ragionamento pratico:
   - **Planning Goal Rules (PG-rules):** Regole della forma $g \mid \beta \Rightarrow \pi$, che generano un piano $\pi$ quando l'agente desidera il goal $g$ e crede nel contesto $\beta$;
   - **Procedural Rules (PC-rules):** Regole guidate da eventi o messaggi in arrivo per risposte reattive immediate;
   - **Plan Repair Rules (PR-rules):** Regole specializzate per gestire il fallimento dei piani.
5. **Event Base ($\Gamma$):** Coda degli eventi pendenti (notifiche ambientali, messaggi FIPA ricevuti ed errori di esecuzione).

### Sezione 3: Operational Semantics of Individual Agents
- Dastani definisce la semantica operazionale attraverso un sistema di transizione strutturato basato su configurazioni e regole formali:
  $$\langle B, G, \Pi, \Theta, \Gamma \rangle \longrightarrow \langle B', G', \Pi', \Theta, \Gamma' \rangle$$
- **Regole di Esecuzione delle Azioni:**
  - Aggiornamento atomico delle credenze e rimozione automatica dei goal soddisfatti (*Goal Abandonment on Achievement*);
  - Se un'azione fisica fallisce (es. precondizione violata nell'ambiente), l'intenzione viene sospesa e l'evento di fallimento viene accodato in $\Gamma$.
- **La Semantica delle PR-rules (Plan Repair):**
  Quando un piano $\pi$ si arresta a causa del fallimento di un'azione $a$, l'interprete cerca una PR-rule della forma:
  $$\text{failed}(a) \mid \beta \Rightarrow \pi_{\text{repair}}$$
  Se il contesto $\beta$ unifica con $B$, il piano fallito viene riscritto a runtime con $\pi_{\text{repair}}$, consentendo strategie transazionali di compensazione, rollback o itinerari alternativi.

### Sezione 4: Multi-Agent System Concepts and Syntax
- Definizione dell'architettura multi-agente: specifica degli ambienti condivisi (`Environment`), dei nomi degli agenti e delle classi di credenze iniziali.
- **Comunicazione Inter-Agente:** Azione primitiva `send(receiver, performative, content)` conforme a FIPA-ACL.

### Sezione 5: Executing Multi-Agent Systems
- Ciclo di deliberazione dell'agente 2APL:
  1. *Percezione e Ingestion Eventi:* Aggiornamento di $B$ ed accodamento in $\Gamma$;
  2. *Applicazione PG-rules:* Adozione di piani per obiettivi insoddisfatti;
  3. *Applicazione PR-rules:* Riparazione dei piani guasti;
  4. *Avanzamento dei Piani:* Esecuzione di un passo atomico per ciascun piano attivo nella plan base $\Pi$.

### Sezione 6: Practical Example and Programming Patterns
- Esempio di implementazione complessa (scenario dei robot magazzinieri che caricano colli, gestiscono batterie in esaurimento e negoziano corsie bloccate), illustrando l'uso congiunto di PG-rules e PR-rules.

### Sezione 7: Related Work and Comparisons
- Confronto analitico con Jason, Jadex, 3APL e Agent0. Dastani evidenzia che mentre Jason delega il fallimento a piani negativi (`-!g`) ricominciando l'intero sub-goal da capo, 2APL permette la riparazione chirurgica locale del piano interrotto senza invalidare i passi già compiuti con successo.

### Sezione 8: Conclusion and Future Works
- Sintesi dei risultati e linee evolutive verso la verifica formale mediante model checking.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Gestione Chirurgica dei Fallimenti nei Piani C++:**
   In *VESNAPRO C++*, la gestione degli errori delle azioni fisiche (es. `ctx.execute_action("move_to", ...)` che fallisce per collisione imprevista) si ispira alla semantica di 2APL: invece di causare un crash o l'abort indiscriminato dell'NPC, il runtime permette l'intercettazione dell'errore e l'attivazione di sequenze di compensazione.
2. **Ciclo di Vita dei Goal Dichiarativi:**
   La regola di 2APL che rimuove automaticamente i goal non appena soddisfatti dalla base di credenze ($B \models g$) è implementata direttamente nel loop di `AgentInstance::tick()` di *VESNAPRO*, prevenendo la prosecuzione inutile di piani per obiettivi già raggiunti.
