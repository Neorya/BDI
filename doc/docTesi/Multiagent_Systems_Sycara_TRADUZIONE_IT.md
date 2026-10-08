# Multiagent Systems
**Autore:** Katia P. Sycara  
**Anno:** 1998  
**Pubblicazione:** *AI Magazine*, Vol. 19, No. 2, pp. 79–92  
**Titolo Originale:** *Multiagent Systems*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Questo celebre articolo di rassegna su *AI Magazine* definisce in modo fondativo i confini scientifici, le sfide computazionali e le metodologie di coordinamento dei **Sistemi Multi-Agente (MAS)**. Sycara esamina le motivazioni che rendono l'approccio multi-agente superiore ai sistemi monolitici centralizzati in contesti distribuiti, analizza le architetture di coordinamento senza comunicazione esplicita vs. con comunicazione esplicita, e presenta le tecnologie dei "middle-agents" (matchmaker, broker) per l'intermediazione in ambienti aperti.

---

## 1. Caratteristiche Fondamentali dei Sistemi Multi-Agente

Un Sistema Multi-Agente (MAS) è caratterizzato da sei proprietà distintive:
1. Ciascun agente possiede informazioni o capacità parziali e incomplete per risolvere il problema globale (nessun agente possiede la vista omnisciente);
2. Non esiste un controllo globale centralizzato su tutto il sistema (il controllo è intrinsecamente distribuito);
3. I dati sono distribuiti e decentralizzati;
4. Il calcolo procede in modo asincrono;
5. Gli agenti sono autonomi e possono perseguire obiettivi individuali non coincidenti;
6. Il sistema è intrinsecamente scalabile e tollerante ai guasti.

---

## 2. Il Problema del Coordinamento e Risoluzione dei Conflitti

Il coordinamento è definito come l'atto di orchestrare le azioni degli agenti affinché il comportamento collettivo risulti coerente e privo di interferenze distruttive:

### 2.1 Sfide di Coordinamento
- **Conflitto di Risorse**: Più agenti necessitano contemporaneamente della stessa risorsa limitata (spazio, banda, energia).
- **Interferenza di Piani**: L'effetto dell'azione di un agente invalida una precondizione fondamentale per il piano di un altro agente (*clobbering*).
- **Incertezza Sociale**: Un agente non può prevedere con certezza matematica le scelte degli altri agenti.

### 2.2 Tecniche di Coordinamento
1. **Regole Sociali e Convenzioni (Social Laws)**: Insiemi di restrizioni prestabilite e universali che vincolano i comportamenti ammissibili (es. precedenza a destra nel traffico veicolare).
2. **Pianificazione Multi-Agente Condivisa**: Scambio preventivo di piani parziali per identificare e disinnescare conflitti prima dell'attuazione.
3. **Negoziazione Dinamica**: Scambio di concessioni iterative e compensazioni monetarie/utilitarie per raggiungere un accordo mutuamente vantaggioso.

---

## 3. L'Infrastruttura dei Middle-Agents

In ambienti di rete aperti dove i fornitori ed i richiedenti di servizi mutano continuamente, Sycara introduce la tassonomia degli agenti intermediari (*Middle-Agents*):
- **Matchmaker / Yellow Pages**: I fornitori registrano le proprie capacità; i richiedenti interrogano il matchmaker, ottengono il contatto del fornitore e proseguono la contrattazione direttamente con esso.
- **Broker**: Il richiedente invia la richiesta al broker; il broker seleziona il fornitore ottimale, inoltra la richiesta e restituisce il risultato finale all'agente originale (schermando l'identità del fornitore).

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
Nel nostro framework multi-agente in C++:
1. **Scalabilità di Agenti Concorrenti**: I principi esposti da Sycara guidano la cooperazione di sciami di agenti BDI transpilati: ciascun agente mantiene la propria base di credenze locale senza shared-memory locks monolitici.
2. **Matchmaking e Routing Istantaneo**: La gestione della messaggistica e del brokering tra agenti all'interno della stessa simulazione viene eseguita a costo di memoria prossimo a zero tramite un router C++ compatto, realizzando la visione di Sycara di un sistema decentralizzato massimamente reattivo.
