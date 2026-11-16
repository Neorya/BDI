# Regia: A Domain Specific Language to expand usability of VEsNA-ProC
**Autore:** Edoardo Vassallo  
**Relatori:** Prof. Viviana Mascardi, Dott. Fabio Casale  
**Anno:** Settembre 2026  
**Istituzione:** Università di Genova (DIBRIS), MSc Computer Science  
**Sorgente locale:** `doc/VASSALLO EDOARDO-4965918-COMPUTER SCIENC.pdf`  
**Sintesi Fedele ad Uso Tesi**

---

## Abstract e Problema Affrontato

Nei videogiochi narrativi gli NPC vengono solitamente specificati dai game designer in prosa e implementati dai programmatori in codice che i designer non riescono a verificare. Il modello BDI descrive gli agenti tramite concetti vicini al design narrativo (conoscenze, obiettivi, impegni), ma i linguaggi BDI (come AgentSpeak(L)) richiedono competenze di programmazione, mentre gli strumenti accessibili ai designer nei game engine offrono solo comportamenti reattivi.

**Regia** — sviluppato in collaborazione con *Untold Games* — introduce un **Domain-Specific Language (DSL)** che permette ai designer di scrivere agenti deliberativi direttamente come parte di una storia.

---

## 1. Costrutti Principali di Regia

Invece di descrivere il singolo agente isolato, Regia adotta lo **scenario narrativo** come unità di descrizione:
- **Plots:** suddividono una storia in fasi distinte e governano le transizioni narrative.
- **Roles:** rappresentano le parti che gli agenti interpretano all'interno della storia.
- **Playbooks:** incapsulano blocchi di comportamento reattivo/deliberativo che un *Plot* assegna a un *Role* e successivamente revoca quando la fase cambia.
- **Sintassi accessibile:** parole chiave sostituiscono gli operatori simbolici di AgentSpeak(L) e i programmi **non contengono variabili**.

---

## 2. Pipeline di Esecuzione e Integrazione con VEsNA / Godot

- I programmi **Regia** vengono **transpilati in AgentSpeak(L)**.
- Il codice AgentSpeak(L) risultante viene poi eseguito dall'**interprete Jason** collegato al motore **Godot** tramite il framework **VEsNA**.
- Un **editor web** visualizza le fasi e le transizioni di ciascuna storia come un grafo modificabile.

---

## 3. Valutazione Sperimentale (Vassallo 2026)

Il linguaggio è stato valutato attraverso:
1. un gioco completo sviluppato interamente in Regia;
2. benchmark sintetici (il tempo di compilazione scala in modo quasi proporzionale alla lunghezza del sorgente Regia, non al volume di codice generato);
3. un confronto con metodologie agent-oriented basato su metamodello condiviso (Regia copre meglio i concetti runtime rispetto a quelli design-time, coerentemente col focus narrativo);
4. un questionario con **26 partecipanti** (la lettura è risultata accurata; gli errori di scrittura erano soprattutto sviste sintattiche/dichiarative, mentre il costrutto `Role` è stato la principale fonte di incomprensione).

---

## 4. Complementarità con *VESNAPRO C++*

- **Regia** risolve il gap di *authoring* a monte: `Designer (Regia DSL) → AgentSpeak(L)`.
- **VESNAPRO C++** risolve il gap *prestazionale* a valle: `AgentSpeak(L) → C++17 nativo (GDExtension in Godot 4)` al posto di `Jason (JVM) + VEsNA WebSocket/JSON`.
- In prospettiva futura, i due sistemi sono naturalmente componibili in un'unica filiera senza JVM né bridge IPC.
