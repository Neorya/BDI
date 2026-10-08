# 2APL: A Practical Agent Programming Language

**Autore:** Mehdi Dastani  
**Anno:** 2008  
**Rivista:** *Autonomous Agents and Multi-Agent Systems (JAAMAS)*, Vol. 16, Fascicolo 3, pp. 214–248  
**DOI / Link:** [10.1007/s10458-008-9036-y](https://doi.org/10.1007/s10458-008-9036-y)  
**File Associato:** `2APL_A_Practical_Agent_Programming_Language_Dastani.pdf`

---

## 1. Obiettivo e Tesi Principale
Il paper introduce **2APL** (*A Practical Agent Programming Language*), un linguaggio di programmazione per agenti logico-dichiarativi che mira a colmare il divario strutturale tra la teoria astratta dei modelli BDI (Belief-Desire-Intention) e le necessità concrete di sviluppo software. 2APL unifica in un unico paradigma coerente concetti dichiarativi (stati di credenza e goal) e costrutti imperativi (piani con sequenziamento, branching, iterazione, invocazione di azioni esterne e gestione dinamica degli errori).

---

## 2. Architettura e Concetti Chiave

### 2.1 Componenti dello Stato Mentale
In 2APL, lo stato mentale di un agente è formalizzato come una quintupla $\langle B, G, \Pi, \Theta, \Gamma \rangle$:
- **Belief Base ($B$):** Insieme di formule logiche di Horn/clausole che rappresentano le convinzioni dell'agente circa il mondo esterno e se stesso.
- **Goal Base ($G$):** Insieme di formule logiche congiuntive che descrivono stati futuri desiderati. Un goal $g \in G$ è valido se e solo se non è già creduto vero ($B \not\models g$).
- **Plan Base ($\Pi$):** Sequenze di piani imperativi correntemente in esecuzione.
- **Plan Repair Rules ($\Theta$ o *PG-rules* / *PR-rules*):** Regole di riparazione del piano e regole di generazione dei piani (*Planning Goals*).
- **Event Base ($\Gamma$):** Coda degli eventi interni ed esterni (inclusi messaggi e notifiche di fallimento).

### 2.2 Distinzione e Dinamica tra Beliefs e Goals
2APL garantisce una semantica operativa formale basata su sistemi di transizione di stato:
1. **Blind Commitment vs. Dropping Goals:** Un agente continua a perseguire un goal finché non viene soddisfatto dalle credenze ($B \models g$). Quando ciò accade, il goal viene rimosso automaticamente (*goal abandonment on achievement*).
2. **Procedural Actions:** Azioni di manipolazione dello stato mentale (`add`, `adopt`, `drop`), azioni di comunicazione e azioni sull'ambiente esterno.

### 2.3 Meccanismi di Plan Repair e Gestione dei Fallimenti
Uno dei contributi più rilevanti di 2APL è l'integrazione formale delle regole di riparazione dei piani (*Plan Repair Rules*, $PR$-rules):
- Se un'azione $a_i$ all'interno di un piano fallisce durante l'interazione con l'ambiente, l'interprete non abortisce l'intero agente, ma sospende l'intenzione e cerca una $PR$-rule del tipo:
  $$\text{failed}(a_i) \mid \beta \Rightarrow \pi_{\text{repair}}$$
- Se la guardia di credenza $\beta$ unifica con $B$, il piano guasto viene riscritto a runtime con $\pi_{\text{repair}}$, abilitando recovery transazionali e piani di contingenza.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Gestione del Fallimento dei Piani in Tempo Reale:** In AgentSpeak(L) standard, il fallimento di un piano genera un evento `-!g`. In *VESNAPRO C++*, il meccanismo di fallback e gestione degli errori è stato implementato in C++17 mediante trigger di recovery e rimozione deterministica dell'intenzione, traendo ispirazione dai principi di recovery formale di 2APL.
2. **Integrazione Dichiarativo/Imperativo:** La transizione tra la valutazione logica delle guardie (pattern matching di Horn) e l'esecuzione imperativa dei body dei piani in C++ (azioni fisiche, transizioni di nodi Godot) rispecchia fedelmente la dualità introdotta da 2APL, garantendo che le azioni fisiche durative mantengano coerenza con la base di credenze.
