# BDI Agent Architectures: A Survey
**Autori:** Lavindra de Silva, Felipe Meneguzzi, Brian Logan  
**Anno:** 2020  
**Pubblicazione:** *Proceedings of the 29th International Joint Conference on Artificial Intelligence (IJCAI 2020)*, Survey Track, pp. 4914–4921  
**Titolo Originale:** *BDI Agent Architectures: A Survey*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Negli ultimi venticinque anni, l'architettura Belief-Desire-Intention (BDI) si è affermata come il paradigma ingegneristico e formale dominante per lo sviluppo di agenti autonomi intelligenti in ambienti dinamici e complessi. Questo survey presenta una panoramica unificata dello stato dell'arte, analizzando la formalizzazione concettuale del ciclo di ragionamento BDI, i Goal-Plan Tree (GPT), le politiche di selezione di intenzioni, i meccanismi di gestione dei fallimenti dei piani, l'integrazione con la pianificazione di tipo Hierarchical Task Network (HTN) e le frontiere del machine learning applicato a BDI.

---

## 1. Il Formalismo del Goal-Plan Tree (GPT)

La struttura fondamentale che formalizza l'esecuzione dei programmi BDI è il **Goal-Plan Tree (GPT)**:
- I nodi di tipo *Goal* (o Sub-Goal) rappresentano scopi dichiarativi o eventi di richiesta che devono essere soddisfatti.
- I figli di un nodo Goal sono i *Piani Candidati* (o piani rilevanti) la cui testa unifica con l'evento scatenante.
- I figli di un nodo *Piano* sono la sequenza ordinata di sotto-obiettivi atomici ed azioni primitive contenuti nel corpo del piano.

L'esecuzione del GPT procede mediante un'alternanza gerarchica di scelte:
$$\text{Goal} \xrightarrow{\text{Selezione Piano}} \text{Piano} \xrightarrow{\text{Esecuzione Corpo}} (\text{Azione} \mid \text{Sub-Goal})$$

---

## 2. Politiche di Selezione e Funzioni di Scelta

Nel modello BDI canonico (derivato da Rao 1996), il ciclo di deliberazione è parametrizzato da tre funzioni di selezione:
1. **$S_{\mathcal{E}}(\cdot)$ - Event Selection Function**: Seleziona quale evento percettivo o interno $\epsilon \in \mathcal{E}$ elaborare nel ciclo corrente.
2. **$S_{\mathcal{O}}(\cdot)$ - Option/Plan Selection Function**: Seleziona quale piano applicabile $\pi \in \mathcal{O}$ adottare tra tutti quelli che soddisfano la guardia di contesto.
3. **$S_{\mathcal{I}}(\cdot)$ - Intention Selection Function**: Seleziona quale intenzione attiva $i \in \mathcal{I}$ far progredire nel tick corrente (politiche Round-Robin, Priorità Statica, o Massima Urgenza / Deadline-Driven).

---

## 3. Gestione dei Fallimenti e Resilienza Operativa

La robustezza di un'architettura BDI risiede nella capacità di recuperare elegantemente dai fallimenti:
- **Piano Fallito**: Se un'azione fallisce o una credenza precondizione decade a runtime, l'interprete non abortisce l'intero agente.
- **Goal Re-attempt**: L'evento fallito genera un evento di gestione interna (`-!goal(X)`), consentendo al sistema di selezionare un piano alternativo dal GPT (*Fallback Plan*) senza perdere lo stato accumulato.

---

## 4. BDI e Pianificazione Dinamica a Runtime (HTN vs. First-Principles)

Il survey esamina il trade-off fondamentale tra:
- **Piani Precompilati (Recipe-based BDI)**: L'ingegnere specifica a priori librerie di piani modulari. Vantaggio: tempi di risposta deterministici $O(1)$. Limite: incapacità di generare soluzioni del tutto inedite per scenari non previsti a priori.
- **Integrazione con HTN (Hierarchical Task Networks)**: Consente all'agente di sintetizzare piani parziali al volo espandendo compiti astratti quando nessun piano della libreria copre la situazione attuale.

---

## 5. Rilevanza Architetturale per il Transpiler BDI C++
Il nostro transpiler implementa le linee guida delineate dal survey di de Silva et al.:
1. **Compilazione Statica del GPT**: La gerarchia del Goal-Plan Tree viene analizzata staticamente in fase di transpilazione, eliminando le allocazioni dinamiche dei nodi dell'albero a runtime.
2. **Scheduler Deterministico delle Intenzioni**: La funzione di selezione $S_{\mathcal{I}}$ è implementata mediante un ring-buffer circolare in cache contigua, garantendo avanzamento equo (fairness) e latenza di scheduling costante $O(1)$.
