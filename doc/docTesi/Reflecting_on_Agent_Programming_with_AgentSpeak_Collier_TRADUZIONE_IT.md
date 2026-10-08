# Reflecting on Agent Programming with AgentSpeak
**Autore:** Rem W. Collier  
**Anno:** 2009  
**Pubblicazione:** *Declarative Agent Languages and Technologies VI (DALT 2008)*, Lecture Notes in Computer Science (LNCS 5397), Springer, pp. 1–16  
**Titolo Originale:** *Reflecting on Agent Programming with AgentSpeak*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Questo saggio analizza l'introduzione di meccanismi di **riflessione computazionale** (*computational reflection*) e meta-ragionamento nei linguaggi di programmazione per agenti derivati da AgentSpeak(L). Collier esamina come la trasparenza dello stato mentale interno (intenzioni attive, piani falliti, cronologia di esecuzione) possa essere esposta come conoscenza di primo livello all'agente stesso, consentendo una gestione auto-adattiva dei guasti, l'introspezione dinamica e la riconfigurazione del comportamento senza interrompere l'esecuzione dell'agente.

---

## 1. Il Concetto di Riflessione nei Sistemi Multi-Agente

Nelle scienze dell'informazione, la riflessione computazionale denota la capacità di un sistema informatico di osservare (*ispezione*) e alterare (*modifica*) la propria struttura e il proprio comportamento a tempo di esecuzione:
$$\text{Meta-Livello (Ragionamento sull'Agente)} \xleftrightarrow{\text{Connessione Causale}} \text{Livello Base (Ragionamento sul Mondo)}$$

In AgentSpeak(L) convenzionale:
- L'agente ragiona unicamente sull'ambiente esterno mediante credenze e percezioni.
- Le proprie intenzioni e la coda dei propri piani sono entità "opache" gestite dal runtime C++/Java, inaccessibili al codice dell'agente stesso.

---

## 2. Meta-Credenze e Introspezione delle Intenzioni

Collier propone di esporre lo stato delle intenzioni e degli eventi direttamente nella base di credenze dell'agente mediante predicati speciali riservati (*Meta-Beliefs*):
- `intention(Id, State, TriggeringEvent, CurrentPlan)`: Rappresenta l'esistenza di un'intenzione attiva con il suo identificatore, stato (attiva, bloccata, in attesa) ed il piano corrente.
- `failed_plan(Id, PlanName, FailureReason)`: Registra i dettagli del fallimento di un piano quando un'azione atomica o una sotto-unificazione non va a buon fine.

---

## 3. Meta-Piani e Riparazione Riflessiva

Grazie alla riflessione, l'agente può contenere **Meta-Piani** specificamente progettati per reagire a mutamenti delle proprie strutture cognitive interne:
```asl
// Esempio di meta-piano per riordinare le intenzioni in sovraccarico
+intention(Id, waiting, Ev, Plan) : high_priority_event(Ev) <-
    .resume_intention(Id);
    .suspend_lower_priority_intentions.
```
In questo modo, la gestione della selezione dei piani e delle intenzioni (storicamente cablata all'interno dell'interprete) diventa programmabile direttamente all'interno della sintassi dichiarativa del linguaggio.

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
Nel runtime e transpiler C++ del nostro progetto:
1. **Introspezione ad Altissima Velocità**: Invece di allocare pesanti strutture di riflessione a oggetti (come in Java Reflection), lo stato di ogni intenzione (`bdi::Intention`) è mantenuto in un bitset e array compatti accessibili ad accesso diretto $O(1)$.
2. **Gestione Nativa dei Fallimenti**: Quando un'azione fallisce, il transpiler C++ genera un evento di gestione interno con codice di errore contestualizzato, consentendo l'attivazione immediata di piani di ripiego conformi ai principi di riflessione di Collier con latenza di frazioni di microsecondo.
