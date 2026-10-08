# Programming Rational Agents in GOAL

**Autore:** Koen V. Hindriks (Delft University of Technology)  
**Anno:** 2009  
**Capitolo in:** *Multi-Agent Programming: Languages, Tools and Applications*, pp. 119–157, Springer, Boston, MA  
**DOI / Link:** [10.1007/978-0-387-89299-3_4](https://doi.org/10.1007/978-0-387-89299-3_4)

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 2009, Koen V. Hindriks presenta la specifica e la metodologia di sviluppo di **GOAL** (*Goal Oriented Agent Language*), uno dei linguaggi per agenti logico-dichiarativi più rigorosi e influenti della scuola olandese. Hindriks affronta una debolezza epistemologica fondamentale di AgentSpeak(L) e Jason: in AgentSpeak, gli "obiettivi" (`!g`) non sono veri stati desiderati dichiarativi, ma semplici etichette procedurali utilizzate per innescare un piano sullo stack. In GOAL, il concetto di **Obiettivo Dichiarativo** (*Declarative Goal*) viene elevato a cittadino di prima classe assoluto: l'agente è guidato da descrizioni logiche esplicite di stati futuri desiderati, con garanzie formali automatiche di consistenza mentale e prevenzione del perseguimento cieco (*blind commitment*).

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Capitolo

### Sezione 1: Introduction: The Nature of Rational Agency
- **La Razionalità Basata su Obiettivi:** Perché un agente non deve essere una macchina procedurale cieca: un agente razionale sa *perché* sta compiendo un'azione (il goal dichiarativo che vuole realizzare).
- **La Differenza con i Piani Procedurali:** In un sistema a piani procedurali, se un evento esterno realizza casualmente l'obiettivo prima della fine del piano, l'agente continua stoltamente ad eseguire i passi rimanenti. In un'architettura a goal dichiarativi, l'agente riconosce istantaneamente che il goal è raggiunto e interrompe immediatamente le azioni futili.

### Sezione 2: The Mental State of a GOAL Agent
Hindriks formalizza lo stato mentale di un agente come una coppia $\langle \Sigma, \Gamma \rangle$:
1. **Belief Base ($\Sigma$):** Insieme di formule logiche di primo ordine / clausole Prolog che rappresentano ciò che l'agente crede vero sul mondo e su se stesso.
2. **Goal Base ($\Gamma$):** Insieme di formule congiuntive che rappresentano gli stati che l'agente desidera portare a compimento.
3. **I Due Assiomi di Consistenza Mentale:**
   - **Consistenza Individuale del Goal:** Per ogni goal $\phi \in \Gamma$, deve valere che $\phi$ è internamente consistente ($\phi \not\vdash \bot$);
   - **Assioma di Non-Soddisfazione Attuale:** Un agente non può desiderare ciò che crede già realizzato:
     $$\forall \phi \in \Gamma, \quad \Sigma \not\models \phi$$
     Se per effetto dell'ambiente o delle proprie azioni $\Sigma \models \phi$, il goal $\phi$ cessa ontologicamente di essere un obiettivo e viene **rimosso istantaneamente e automaticamente** dalla Goal Base (*Automatic Goal Abandonment*).

### Sezione 3: Mental State Conditions (Le Guardie di Deliberazione)
Hindriks introduce la logica delle condizioni dello stato mentale:
- Formule speciali che combinano l'operatore di credenza $\mathbf{bel}(\psi)$ e l'operatore di obiettivo $\mathbf{a-goal}(\phi)$:
  $$\mathbf{a-goal}(\phi) \land \mathbf{bel}(\psi)$$
- Un'espressione $\mathbf{a-goal}(\phi)$ è vera se e solo se $\phi$ è una conseguenza logica di almeno un goal in $\Gamma$ e non è creduta vera da $\Sigma$.

### Sezione 4: Action Rules and Decision-Making
- **La Struttura delle Regole di Azione:**
  I comportamenti dell'agente sono codificati come regole condizionali:
  $$\text{if } \mathbf{a-goal}(\phi) \land \mathbf{bel}(\psi) \text{ then } \text{Action}$$
- **Azioni Eseguibili:**
  - *Azioni Esterne:* Invio di comandi di movimento o interazione all'ambiente fisico;
  - *Azioni Mentali Native:* `adopt(phi)` (adozione di un nuovo goal), `drop(phi)` (abbandono volontario di un goal), `insert(fact)` e `delete(fact)` (aggiornamento credenze);
  - *Azioni Comunicative:* Scambio di messaggi informativi o direttivi tra agenti.

### Sezione 5: Execution Cycle and Operational Semantics
- Formalizzazione del ciclo di esecuzione discreto:
  1. *Percezione:* Ingestion dei percetti dall'ambiente ed aggiornamento di $\Sigma$;
  2. *Pulizia Automatica:* Rimozione automatica da $\Gamma$ di tutti i goal per cui $\Sigma \models \phi$;
  3. *Ricezione Messaggi:* Elaborazione delle comunicazioni in ingresso;
  4. *Selezione e Applicazione Regole:* Valutazione delle Mental State Conditions e selezione deterministica dell'azione da eseguire;
  5. *Azione Fisica:* Trasmissione del comando agli attuatori.

### Sezione 6: Practical Engineering and Evaluation
- Esempi di sviluppo: l'agente esploratore che mappa un labirinto dinamico (scenario *BlockWorld* e *BW4T - Blocks World for Teams*), dimostrando la pulizia concettuale del codice privo di eccezioni procedurali manuali.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **L'Integrazione del Principio di Goal Abandonment:**
   Nel Capitolo 3 della tesi (`TEXsi/related.tex:204`), GOAL è analizzato come punto di riferimento per la teoria dei goal dichiarativi. *VESNAPRO C++* mutua da GOAL il principio di eliminazione automatica degli obiettivi: prima di eseguire ogni passo di un'intenzione (`Intention::tick`), il runtime C++ verifica se l'obiettivo del piano sia già stato soddisfatto dalla base di credenze ($B \models \text{goal}$); in caso positivo, il piano viene marcato completato all'istante, evitando l'esecuzione ridondante di comandi motori inutili.
2. **Determinismo delle Mental State Conditions:**
   Il transpiler C++ traduce le guardie contestuali composte di AgentSpeak in verifiche booleane ad alta velocità ispirate alla semantica delle condizioni mentali di Hindriks.
