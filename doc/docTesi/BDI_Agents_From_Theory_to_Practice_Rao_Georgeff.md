# BDI Agents: From Theory to Practice

**Autori:** Anand S. Rao e Michael P. Georgeff  
**Anno:** 1995  
**Atti di Conferenza:** *Proceedings of the First International Conference on Multiagent Systems (ICMAS-95)*, pp. 312–319, AAAI Press / MIT Press  
**File Associato:** `BDI_Agents_From_Theory_to_Practice_Rao_Georgeff.pdf`

---

## 1. Obiettivo e Tesi Principale
In questo celebre articolo seminale, Anand S. Rao e Michael P. Georgeff definiscono l'architettura classica e il ciclo di ragionamento fondamentale degli agenti BDI, collegando per la prima volta la complessa semantica formale delle logiche multi-modali per credenze, desideri e intenzioni con l'architettura ingegneristica pragmatica del *Procedural Reasoning System* (PRS) e di *dMARS*.

---

## 2. Architettura e Concetti Chiave

### 2.1 Il Ciclo di Ragionamento BDI Classico (BDI Interpreter Loop)
Rao e Georgeff formalizzano l'algoritmo operativo di riferimento dell'interprete BDI:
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

### 2.2 Gradi di Impegno (Commitment Strategies)
Il paper teorizza le strategie di persistenza delle intenzioni rispetto al variare dell'ambiente:
- **Blind Commitment:** L'agente mantiene l'intenzione finché non crede di averla realizzata, indipendentemente da mutamenti negativi delle condizioni di contorno.
- **Single-Minded Commitment:** L'agente mantiene l'intenzione finché non l'ha realizzata o finché non crede che sia divenuta impossibile da soddisfare.
- **Open-Minded Commitment:** L'agente mantiene l'intenzione finché è realizzabile e compatibile con i suoi desideri primari.

### 2.3 Struttura dei Piani
I piani procedurali sono definiti con:
- **Invocation Condition (Trigger):** Evento scatenante;
- **Context Condition (Precondizione logica):** Valutata sulla base di credenze al momento dell'attivazione;
- **Maintenance Condition:** Condizione che deve rimanere vera durante l'esecuzione del piano;
- **Body:** Sequenza di azioni atomiche primitive e sotto-obiettivi.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Pilastro Architetturale:** L'intero runtime loop di *VESNAPRO C++* (`AgentInstance::tick()`) implementa l'algoritmo di Rao e Georgeff, adattato all'architettura a tick costante di un game engine (Godot).
2. **Single-Minded Strategy:** La gestione delle intenzioni nel nostro engine adotta una strategia single-minded: se un'azione fisica fallisce o il contesto viene invalidato da una percezione push, l'intenzione viene abortita o riparata deterministicamente.
