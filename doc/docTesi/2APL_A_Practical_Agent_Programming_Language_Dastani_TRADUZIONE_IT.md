# 2APL: A Practical Agent Programming Language
**Autore:** Mehdi Dastani  
**Anno:** 2008  
**Pubblicazione:** *Autonomous Agents and Multi-Agent Systems (AAMAS)*, Vol. 16, No. 2, pp. 214–248  
**Titolo Originale:** *2APL: A Practical Agent Programming Language*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Il linguaggio *2APL (A Practical Agent Programming Language)* introduce un paradigma computazionale ibrido che unisce in modo trasparente concetti dichiarativi (credenze logiche ed obiettivi dichiarativi) e concetti procedurali (piani imperativi con sequenza, scelta, iterazione e gestione delle eccezioni). Il testo presenta la sintassi formale, il sistema di transizione operazionale a regole di inferenza e i due meccanismi cardine di ragionamento pratico: le regole di generazione di piani (*Practical Reasoning Rules - PG-rules*) e le regole di riparazione di piani in caso di fallimento (*Plan Repair Rules - PR-rules*).

---

## 1. La Sintassi e gli Stati Mentali in 2APL

La configurazione mentale di un agente 2APL è formalizzata come una tupla:
$$A = \langle \iota, \sigma, \gamma, \Pi, \theta \rangle$$
- $\iota$: Identificatore univoco dell'agente.
- $\sigma$: **Base di Credenze (Belief Base)**, composta da clausole di Horn del primo ordine denotanti la conoscenza dell'agente.
- $\gamma$: **Base di Obiettivi (Goal Base)**, composta da una lista di formule logiche congiuntive che l'agente desidera rendere vere nel mondo. Gli obiettivi in 2APL sono puramente dichiarativi.
- $\Pi$: **Insieme di Piani Attivi**, contenente i piani procedurali correntemente in esecuzione.
- $\theta$: Sostituzione corrente dei binding di variabili logiche.

---

## 2. Piani Procedurali e Strutture di Controllo

A differenza dei piani sequenziali elementari di AgentSpeak classico, un piano $\pi$ in 2APL include costrutti di controllo strutturati convenzionali:
$$\pi ::= \alpha \mid \beta \mid \text{query} \mid \pi_1 ; \pi_2 \mid \text{if } \phi \text{ then } \pi_1 \text{ else } \pi_2 \mid \text{while } \phi \text{ do } \pi$$
dove:
- $\alpha$ è un'azione base (fisica o mentale);
- $\beta$ è un obiettivo dichiarativo da adottare;
- $\phi$ è una formula di guardia valutata sulla base di credenze $\sigma$.

---

## 3. Le Due Tipologie di Regole di Ragionamento

### 3.1 Planning Goal Rules (PG-rules)
Le regole PG-rules associano uno scopo dichiarativo e una condizione di credenza a un piano procedurale per raggiungerlo:
$$\kappa \leftarrow \beta \mid \pi$$
- $\kappa$: Obiettivo dichiarativo presente nella Goal Base $\gamma$.
- $\beta$: Precondizione di credenza che deve essere soddisfatta in $\sigma$.
- $\pi$: Piano procedurale generato per soddisfare $\kappa$.

### 3.2 Plan Repair Rules (PR-rules)
Le PR-rules costituiscono il meccanismo formale di gestione dei guasti a runtime:
$$\pi_f \leftarrow \beta \mid \pi_r$$
- Se un piano $\pi$ in esecuzione fallisce perché un'azione atomica all'indirizzo $\pi_f$ non può essere eseguita (precondizione violata o evento esterno invalidante);
- Se la credenza di guardia $\beta$ è vera;
- Il frammento fallito $\pi_f$ viene sostituito atomicamente con il piano di riparazione $\pi_r$, preservando il resto del flusso del piano senza abortire l'intenzione globale.

---

## 4. Semantica Operazionale e Regole di Transizione
La semantica di 2APL è definita formalmente mediante un sistema di deduzione naturale a transizioni di stato di Plotkin:
$$\frac{\text{Premesse sullo stato mentale}}{\langle \sigma, \gamma, \Pi \rangle \longrightarrow \langle \sigma', \gamma', \Pi' \rangle}$$
Le regole operazionali formalizzano:
- L'esecuzione di azioni con aggiornamento di stato;
- La rimozione automatica da $\gamma$ degli obiettivi che risultano già soddisfatti in $\sigma$ ($\sigma \models \kappa$);
- L'applicazione di PR-rules per il ripristino istantaneo dei piani interrotti.

---

## 5. Rilevanza Architetturale per il Transpiler BDI C++
Nel transpiler BDI:
1. **Control Flow Integrato**: Il supporto di 2APL per istruzioni strutturate (`if-then-else`, cicli `while`) riflette la potenza del target di transpilazione C++ nativo: un corpo di piano non è ristretto a una mera lista piatta di sub-goal, ma può contenere ramificazioni procedurali complesse compilate direttamente in assembly C++.
2. **Resilienza ai Guasti (Plan Repair)**: La nozione formale di sostituzione del prefisso fallito ispira la gestione dei blocchi di eccezione ed il fallback nei piani gerarchici del nostro motore C++.
