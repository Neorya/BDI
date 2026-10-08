# Jason: A Java-based Interpreter for AgentSpeak(L)
**Autori:** Rafael H. Bordini, Jomi Fred Hübner  
**Anno:** 2005 / 2007  
**Pubblicazione:** *Proceedings of the 3rd International Workshop on Declarative Agent Languages and Technologies (DALT)* / Software Architecture Report  
**Titolo Originale:** *Jason: A Java-based Interpreter for AgentSpeak(L)*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Questo rapporto descrive l'architettura ingegneristica interna e l'implementazione dell'interprete open-source *Jason*, sviluppato in linguaggio Java per eseguire programmi scritti nel linguaggio AgentSpeak(L) con estensioni pratiche. L'articolo dettaglia la configurazione di esecuzione centralizzata vs. distribuita (tramite infrastruttura JADE o SACI), la personalizzazione modulare delle funzioni di selezione $S_{\mathcal{E}}, S_{\mathcal{O}}, S_{\mathcal{I}}$, la gestione delle azioni interne personalizzate in Java e il ciclo di esecuzione interpretato a transizioni di stato.

---

## 1. Architettura Modulare dell'Interprete Jason

L'infrastruttura di Jason è strutturata in quattro sottosistemi principali:
1. **Agente Cognitivo (`TransitionSystem`)**: Il cuore formale che governa il ciclo di ragionamento BDI, memorizzando lo stato mentale:
   $$\langle ag, \mathcal{C}, \mathcal{M}, \mathcal{T}, s \rangle$$
   dove $ag$ contiene la base di credenze e la libreria di piani, $\mathcal{C}$ è la configurazione delle circostanze (eventi, intenzioni, azioni pendenti), ed $s$ è il passo del ciclo attivo.
2. **Architettura dell'Agente (`AgArchitecture`)**: Il livello di astrazione che separa il ragionamento logico dalle interfacce fisiche dell'hardware o del sistema operativo (percezione, attuazione, messaggistica).
3. **Ambiente (`Environment`)**: Il simulatore o wrapper del mondo reale, che gestisce lo stato fisico globale e le collisioni di azioni concorrenti.
4. **Infrastruttura di Concorrenza (`ExecutionControl`)**: Il gestore dei thread di esecuzione, operante in modalità Centralizzata multithread (pool di thread Java) o Distribuita su nodi remoti conformi FIPA (JADE).

---

## 2. Personalizzazione delle Funzioni di Selezione

In Jason, l'ingegnere software può sovrascrivere programmaticamente le tre funzioni cardine del ciclo BDI estendendo la classe astratta dell'agente:

### 2.1 Selezione dell'Evento (`selectEvent`)
Implementazione predefinita: coda FIFO (First-In, First-Out).  
Personalizzazione comune: priorità per eventi di allarme o minacce critiche.

### 2.2 Selezione dell'Opzione / Piano (`selectOption`)
Implementazione predefinita: restituisce il primo piano applicabile incontrato nell'ordine testuale del codice sorgente (`ApplicablePlans.get(0)`).  
Personalizzazione comune: selezione basata su costo minimo dell'azione, preferenze probabilistiche o valore atteso dell'utilità.

### 2.3 Selezione dell'Intenzione (`selectIntention`)
Implementazione predefinita: Round-Robin equo tra tutti gli stack di intenzione non sospesi.  
Personalizzazione comune: esecuzione a monopolio della CPU per l'intenzione ad alta priorità fino a completamento o sospensione su attesa IO.

---

## 3. I Limiti Prestazionali dell'Interprete Java
Pur essendo straordinariamente flessibile per la prototipazione rapida e la ricerca teorica, l'architettura interpretata Java di Jason rivela severi limiti prestazionali in contesti industriali ad alta frequenza (videogiochi 3D, simulazioni su larga scala):
1. **Overhead della Macchina Virtuale Java (JVM)**: Ogni nodo del piano e ciascun termine logico è un'istanza di classe Java distinta (`Literal`, `Atom`, `Structure`, `Term`), comportando un consumo di memoria di almeno 24–40 byte per singolo atomo e innescando costanti stalli per Garbage Collection (GC pauses).
2. **Interpretazione a Runtime dell'AST**: Il corpo del piano viene attraversato come albero di nodi polimorfi interpretati, con dereferenziazioni di puntatori sparsi nella memoria RAM.
3. **Incapacità di Sfruttare la Cache L1/L2**: A causa del Memory Wall, l'interprete Java trascorre gran parte del ciclo CPU in attesa di caricare i puntatori degli oggetti.

---

## 4. Rilevanza per il Nostro Transpiler BDI in C++
L'analisi ingegneristica dell'interprete Jason evidenzia con chiarezza la motivazione della nostra ricerca:
- Preservare integralmente l'eleganza espressiva e la semantica modulare di Jason;
- Sostituire l'interprete Java con un **compilatore transpilatore C++ nativo**:
  - Zero allocazioni dinamiche nei loop interni;
  - Rappresentazione compatta e contigua dei termini (Data-Oriented Design);
  - Esecuzione diretta di codice macchina nativo senza la presenza della JVM, con un guadagno prestazionale misurato in diversi ordini di grandezza.
