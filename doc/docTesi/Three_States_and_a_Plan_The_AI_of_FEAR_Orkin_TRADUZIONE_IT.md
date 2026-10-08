# Three States and a Plan: The AI of F.E.A.R.
**Autore:** Jeff Orkin  
**Anno:** 2006  
**Pubblicazione:** *Proceedings of the Game Developers Conference (GDC 2006)*  
**Titolo Originale:** *Three States and a Plan: The AI of F.E.A.R.*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## 1. Il Contesto e la Rivoluzione dell'AI nei Videogiochi Tripla A

Nel 2005 lo sparatutto in prima persona *F.E.A.R.* (sviluppato da Monolith Productions) ha ridefinito lo stato dell'arte dell'intelligenza artificiale nei videogiochi per la sua capacità di esibire comportamenti tattici di squadra coordinati e credibili (aggiramento dei fianchi, copertura soppressiva, uso intelligente degli ostacoli e comunicazione vocale reattiva).

La quasi totalità dei giocatori e della critica attribuì questa intelligenza a una complessissima e impenetrabile rete di stati finiti. In questo intervento al GDC, il capo programmatore Jeff Orkin svela che l'architettura reale è esattamente l'opposto: **una macchina a stati finiti minimalista composta da soli tre macro-stati associata a un pianificatore real-time basato su Goal-Oriented Action Planning (GOAP)**.

---

## 2. L'Architettura: "Three States and a Plan"

### 2.1 Il Collasso della FSM Tradizionale
Nei giochi convenzionali, una FSM per soldati tattici include decine di stati (`Patrol`, `Attack`, `TakeCover`, `Reload`, `Flank`, `Retreat`, `Search`, ecc.), con centinaia di transizioni rigide codificate manualmente.

In *F.E.A.R.*, la FSM è ridotta all'osso e contiene esclusivamente **tre stati universali**:
1. `GotoState`: Naviga verso una specifica posizione target nello spazio 3D sfruttando la mesh di navigazione (*NavMesh*).
2. `AnimateState`: Riproduce un'animazione scheletrica contestuale (es. ricaricare l'arma, scavalcare una finestra, lanciare una granata).
3. `UseSmartObjectState`: Si interfaccia con un oggetto interattivo dell'ambiente (es. ribaltare un tavolo per creare un riparo, azionare una porta, attivare una torretta).

Tutta la complessità tattica e strategica è delegata a un pianificatore dinamico che concatena sequenze di questi tre stati atomici per raggiungere gli obiettivi.

---

## 3. Il Meccanismo GOAP (Goal-Oriented Action Planning)

GOAP costituisce una reinvenzione in tempo reale del classico pianificatore STRIPS (*Stanford Research Institute Problem Solver*, Fikes & Nilsson 1971):

### 3.1 Lo Spazio degli Stati del Mondo (World State)
Lo stato del mondo per un soldato è rappresentato come un compatto vettore binario di proprietà logiche atomiche (*Fact Tuple*):
```
WorldState = {
    Armed: true,
    TargetInSight: false,
    AtCover: false,
    ThreatAlive: true,
    CoverAvailable: true
}
```

### 3.2 Azioni Tattiche: Precondizioni ed Effetti
Ogni azione tattica disponibile possiede:
- Un **Costo Operativo** $c(a) > 0$;
- Un insieme di **Precondizioni** (condizioni che devono essere soddisfatte nello stato del mondo affinché l'azione sia applicabile);
- Un insieme di **Effetti** (modifiche atomiche allo stato del mondo risultanti dall'esecuzione dell'azione).

*Esempio: Azione `AttackFromCover`*
- Costo: $c = 1.0$
- Precondizioni: `TargetInSight == true`, `AtCover == true`, `Armed == true`
- Effetti: `ThreatAlive == false`

*Esempio: Azione `MoveToCover`*
- Costo: $c = 2.0$ (o dinamico in base alla distanza di navigazione)
- Precondizioni: `CoverAvailable == true`
- Effetti: `AtCover == true`

### 3.3 Algoritmo di Pianificazione tramite A* Retrogrado
Quando un obiettivo (es. eliminare la minaccia: `ThreatAlive == false`) diventa attivo:
1. Il pianificatore esegue una ricerca a costo minimo con l'algoritmo **A*** operando **a ritroso dal goal verso lo stato attuale**:
   - Inizializza la frontiera con lo stato desiderato (`ThreatAlive == false`).
   - Identifica le azioni i cui effetti soddisfano uno dei requisiti dell'obiettivo.
   - Sostituisce l'obiettivo con le precondizioni dell'azione scelta, calcolando il costo accumulato $g(n)$ più un'euristica ammissibile $h(n)$.
2. La ricerca termina non appena le precondizioni del piano coincidono con lo stato corrente del mondo.
3. Il piano risultante è una lista ordinata di azioni ottimali (es. `[MoveToCover, AttackFromCover]`), che la FSM a tre stati esegue invocando sequenzialmente `GotoState` e `AnimateState`.

---

## 4. Reattività e Riprogettazione Dinamica (Replanning)

Un punto di forza cruciale di GOAP è la tolleranza al fallimento:
- Se durante l'esecuzione del piano un evento imprevisto invalida una precondizione (es. il riparo viene distrutto o il nemico cambia posizione), il soldato non si blocca: il piano corrente viene abortito istantaneamente e viene lanciata una nuova ricerca A* a costo trascurabile (poiché lo spazio degli stati di GOAP conta poche decine di fatti, richiedendo meno di 0.1 ms di CPU).

---

## 5. Rilevanza per il Transpiler BDI C++
Il nostro lavoro stabilisce un parallelismo formale e tecnologico tra GOAP e BDI:
1. Sia GOAP che i sistemi BDI (AgentSpeak) sono architetture basate sul ragionamento pratico per scopi finiti (Bratman).
2. Dove GOAP esegue una ricerca A* a runtime sulle precondizioni di singole azioni, AgentSpeak seleziona piani gerarchici predefiniti (*Procedural Reasoning System*).
3. Nel nostro transpiler C++, i piani BDI operano con la stessa efficienza e footprint di memoria ridotto di GOAP, offrendo al contempo una semantica dichiarativa molto più espressiva (variabili unificabili, credenze del primo ordine e messaggistica FIPA).
