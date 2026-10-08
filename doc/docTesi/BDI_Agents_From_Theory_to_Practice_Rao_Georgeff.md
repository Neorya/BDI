# BDI Agents: From Theory to Practice

**Autori:** Anand S. Rao e Michael P. Georgeff  
**Anno:** 1995  
**Atti di Conferenza:** *Proceedings of the First International Conference on Multiagent Systems (ICMAS-95)*, pp. 312–319, AAAI Press / MIT Press  
**File Associato:** `BDI_Agents_From_Theory_to_Practice_Rao_Georgeff.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Pubblicato alla prima conferenza internazionale sui sistemi multi-agente (ICMAS-95), questo articolo è il manifesto fondativo dell'ingegneria dei sistemi BDI. Gli autori sintetizzano oltre un lustro di ricerche teoriche condotte presso l'Australian Artificial Intelligence Institute (AAII), traducendo le logiche multi-modali ad albero ramificato ($BDI_{CTL^*}$) in un'architettura di controllo concreta e computazionalmente trattabile: il ciclo di interpretazione PRS (*Procedural Reasoning System*).

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction
- **La Duplice Natura dell'Agente Razionale:** L'agente deve bilanciare la capacità di perseguire obiettivi complessi a lungo termine (deliberazione proattiva) con la reattività immediata a perturbazioni ambientali improvvise (reattività situata).
- **Il Limite dei Pianificatori Classici:** I pianificatori tradizionali (STRIPS, non-lineari) generano piani completi prima di agire. In mondi dinamici, il mondo cambia prima che il piano sia calcolato o durante i primi passi di esecuzione, rendendo l'intero piano invalido e sprecando enormi risorse computazionali.
- **La Soluzione BDI:** Rappresentazione esplicita degli stati mentali di Credenza, Desiderio e Intenzione come strutture di controllo per governare il processo decisionale guidato da ricette pre-compilate (*plans*).

### Sezione 2: BDI Theoretical Framework
- **Semantica dei Mondi Possibili:** Credenze, desideri e intenzioni sono modellati formalmente attraverso relazioni di accessibilità temporali su strutture ad albero (*branching-time structures* $CTL^*$):
  - *Belief-Accessible Worlds:* Gli stati che l'agente ritiene possibili al momento attuale;
  - *Desire-Accessible Worlds:* Gli stati che l'agente desidera realizzare (obiettivi compatibili con le credenze);
  - *Intention-Accessible Worlds:* I corsi d'azione futuri a cui l'agente si è esplicitamente vincolato.
- **Assiomi di Razionalità e Consistenza:**
  - Le intenzioni devono essere consistenti con le credenze: un agente non può avere l'intenzione di realizzare qualcosa che crede impossibile.
  - Principio di asimmetria tra desideri e intenzioni: i desideri possono essere mutuamente incompatibili (es. voler riposare e voler lavorare), ma le intenzioni devono essere reciprocamente coerenti.

### Sezione 3: Pragmatics of BDI Architectures (L'Architettura Astratta)
Gli autori formalizzano i componenti fondamentali del sistema:
- **World State e Perceptions:** L'ambiente esterno genera eventi che aggiornano la base di credenze.
- **Belief Base:** Informazioni correnti sull'ambiente e sullo stato interno dell'agente.
- **Desires / Goals:** Stati desiderati da raggiungere.
- **Intentions:** Piani parzialmente eseguiti a cui l'agente è correntemente vincolato.
- **Plan Library:** Insieme di piani procedurali scritti dal programmatore, ciascuno con:
  - *Invocation Condition (Trigger);*
  - *Preconditions / Context;*
  - *Maintenance Conditions;*
  - *Body (sequenza di istruzioni).*

### Sezione 4: The BDI Deliberation Loop (L'Interprete di Riferimento)
La sezione presenta il famosissimo algoritmo formale del ciclo deliberativo:
```
initialize-state();
loop
    options := generate-options(event-queue, beliefs, intentions);
    selected-options := filter(options, beliefs, intentions);
    update-intentions(selected-options, intentions);
    execute-intention(intentions);
    get-new-external-events(event-queue);
    drop-successful-intentions(intentions, beliefs);
    drop-impossible-intentions(intentions, beliefs);
end loop
```
- **Fase `generate-options`:** Scansione della coda eventi per determinare i piani rilevanti.
- **Fase `filter`:** Valutazione delle precondizioni logiche e applicazione delle funzioni di priorità.
- **Fase `update-intentions`:** Integrazione dei piani selezionati nello stack delle intenzioni.
- **Fase `execute-intention`:** Avanzamento del prossimo passo esecutivo dell'intenzione attiva.
- **Fasi di Manutenzione (`drop-*`):** Pulizia dello stato mentale per rimuovere intenzioni completate con successo o divenute impossibili da soddisfare.

### Sezione 5: Commitment Strategies
Rao e Georgeff formalizzano matematicamente come un agente gestisce la persistenza delle proprie intenzioni:
1. **Blind Commitment:** L'agente mantiene l'intenzione finché non crede di averla soddisfatta, ignorando se le condizioni ambientali rendano l'azione inutile.
2. **Single-Minded Commitment:** L'agente mantiene l'intenzione finché non è soddisfatta, ma la abbandona se si accorge che è divenuta impossibile da realizzare.
3. **Open-Minded Commitment:** L'agente mantiene l'intenzione finché è possibile e finché essa rimane allineata con i suoi desideri primari.

### Sezione 6: Applications and Comparison with Systems
- Vengono esaminate le implementazioni concrete realizzate con PRS e dMARS in domini complessi: controllo del traffico aereo (OASIS all'aeroporto di Sydney), gestione di emergenze su piattaforme petrolifere e diagnostica dello Space Shuttle per la NASA.
- Dimostrazione che la combinazione di reattività guidata da eventi e pianificazione gerarchica consente tempi di reazione sub-secondo impensabili per i pianificatori deliberativi classici.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Ciclo `AgentInstance::tick()`:**
   L'architettura del ciclo di deliberazione di Rao e Georgeff è stata trasposta in C++ all'interno del metodo `AgentInstance::tick(double delta)` di *VESNAPRO*. Il ciclo esegue le medesime fasi concettuali ma sincronizzate con il render loop a frequenza fissa (`_physics_process`) di Godot 4.
2. **Politica di Single-Minded Commitment:**
   Il nostro runtime implementa la strategia *single-minded*: ogni intenzione attiva verifica al proprio tick che l'azione corrente sia valida; se un'azione fallisce (es. il pathfinding restituisce percorso bloccato), l'intenzione viene abortita o dirottata sul piano di recovery `-!g`.
