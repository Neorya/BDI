# Jadex: A BDI Reasoning Engine

**Autori:** Alexander Pokahr, Lars Braubach, Daniel Moldt  
**Anno:** 2005  
**Capitolo in:** *Multi-Agent Programming*, pp. 143–177, Springer  
**DOI / Link:** [10.1007/0-387-26350-0_6](https://doi.org/10.1007/0-387-26350-0_6)  
**File Associato:** `Jadex_A_BDI_Reasoning_Engine_Pokahr_Braubach.pdf`

---

## 1. Obiettivo e Tesi Principale
Il lavoro introduce **Jadex**, un motore di ragionamento BDI che estende le piattaforme middleware orientate agli oggetti (in particolare JADE - *Java Agent Development Framework*) permettendo la definizione e l'esecuzione di stati mentali BDI mediante tecnologie software standard (Java e XML/Active Components). Jadex mira a rendere il modello BDI accessibile agli ingegneri del software convenzionali senza forzarli ad apprendere complessi linguaggi logici dedicati.

---

## 2. Architettura e Concetti Chiave

### 2.1 ADF (Agent Definition File) e Modello BDI a Oggetti
In Jadex, la struttura mentale dell'agente è dichiarata in un file XML (*Agent Definition File*, ADF) e implementata tramite classi Java pure:
- **Beliefs:** Campi tipizzati Java o OQL query (Object Query Language) su oggetti del dominio.
- **Goals:** Entità di prima classe con ciclo di vita esplicito (*Perform*, *Achieve*, *Maintain*, *Query*).
- **Plans:** Classi Java che estendono la classe base `Plan` e implementano il metodo `body()`.

### 2.2 Ciclo di Vita del Goal e Meccanismi di Deliberazione
A differenza dei linguaggi logici come AgentSpeak in cui i goal sono semplici predicati su stack di intenzioni, in Jadex ogni goal è un oggetto stateful:
- Transizioni tra stati: `Option` $\to$ `Active` $\to$ `Suspended` $\to$ `Completed` / `Failed`.
- **Inhibition Arc (Archi di Inibizione):** Regole dichiarative di precedenza tra goal (es. un goal di sopravvivenza inibisce attivamente un goal di esplorazione).

### 2.3 Piani Imperativi in Java
Il corpo del piano è codice Java ordinario che può eseguire istruzioni asincrone, attendere eventi tramite chiamate bloccanti (`waitFor()`) e invocare metodi su librerie di terze parti.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Confronto nel Capitolo Related Works:** Jadex è il principale rappresentante dell'approccio BDI Object-Oriented basato su middleware. La tesi ne evidenzia i pregi (espressività dei goal) ma anche i pesanti limiti prestazionali per ambienti interattivi: il parsing continuo di XML e le strutture Java pesanti generano latenze elevate e consumo di memoria insostenibile per la simulazione di centinaia di NPC.
2. **Ciclo di Vita delle Intenzioni in C++:** Il runtime di *VESNAPRO C++* incorpora l'eleganza del ciclo di vita dei goal di Jadex (inclusa la sospensione e riattivazione delle intenzioni) ma implementata con strutture C++ a zero overhead senza costrutti XML a runtime.
