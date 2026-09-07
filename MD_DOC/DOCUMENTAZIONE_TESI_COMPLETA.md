# Fondamenti Teorici e Stato dell'Arte: Sistemi BDI e Intelligenza Artificiale per Game Engine
## Trattazione Enciclopedica della Conoscenza di Base (Background) e dei Lavori Correlati (Related Work)

**Autore:** Francesco Matano  
**Relatore:** Prof. Davide Ancona  
**Correlatore:** Prof.ssa Viviana Mascardi  
**Istituzione:** Università degli Studi di Genova – DIBRIS (Dipartimento di Informatica, Bioingegneria, Robotica e Ingegneria dei Sistemi)  
**Corso di Laurea Magistrale:** Computer Engineering  
**Argomento:** Modelli Cognitivi BDI, Semantica Formale di AgentSpeak(L), Algoritmi di Unificazione e Risoluzione, Architetture Decisionali per Videogiochi e Stato dell'Arte nei Sistemi Multi-Agente

---

## Indice Generale

1. [Teoria dei Sistemi Multi-Agente (MAS) e Comunicazione FIPA-ACL](#1-teoria-dei-sistemi-multi-agente-mas-e-comunicazione-fipa-acl)
   - 1.1 Definizione Formale e Proprietà dell'Agente Intelligente
   - 1.2 Tassonomia degli Ambienti Operativi
   - 1.3 Sistemi Multi-Agente e Paradigmi di Cooperazione
   - 1.4 Teoria degli Atti Linguistici (Speech Act Theory)
   - 1.5 Lo Standard Internazionale FIPA-ACL e le Performative Comunicative
   - 1.6 Semantica Formale degli Atti FIPA: Precondizioni di Fattibilità ed Effetti Razionali
2. [Il Modello Belief-Desire-Intention (BDI): Origini Filosofiche e Razionalità Pratica](#2-il-modello-belief-desire-intention-bdi-origini-filosofiche-e-razionalità-pratica)
   - 2.1 La Filosofia dell'Azione di Michael E. Bratman (1987)
   - 2.2 Il Paradosso della Risorsa Limitata e la Paralisi Deliberativa
   - 2.3 I Tre Ruoli Funzionali Fondamentali delle Intenzioni
     - 2.3.1 Filtro di Ammissibilità (*Screen of Admissibility*)
     - 2.3.2 Guida Mezzi-Fini (*Means-End Driving*)
     - 2.3.3 Mancata Riconsiderazione di Default (*Non-Reconsideration by Default*)
   - 2.4 Piani Parziali, Gerarchici e Impegno Razionale (*Commitment*)
3. [Formalizzazione Logico-Matematica del Modello BDI (Rao & Georgeff)](#3-formalizzazione-logico-matematica-del-modello-bdi-rao--georgeff)
   - 3.1 Il Paradigma del Tempo Ramificato (*Branching-Time Paradigm*)
   - 3.2 Strutture di Kripke e Relazioni di Accessibilità Epistemica
   - 3.3 Logica Temporale ad Albero di Calcolo: Sintassi e Semantica di $CTL^*$
   - 3.4 Modalità Doxastiche e Teleologiche: $\mathcal{B}$, $\mathcal{D}$, $\mathcal{I}$
   - 3.5 Assiomi di Compatibilità: Realismo Debole vs Realismo Forte
   - 3.6 Strategie Razionali di Impegno Temporale (*Commitment Strategies*)
     - 3.6.1 Impegno Cieco o Fanatico (*Blind / Fanatical Commitment*)
     - 3.6.2 Impegno Determinato (*Single-Minded Commitment*)
     - 3.6.3 Impegno Aperto (*Open-Minded Commitment*)
   - 3.7 La Transizione dall'Astrazione Logica all'Architettura Astratta Eseguibile
4. [Fondamenti di Programmazione Logica, Clausole di Horn e Risoluzione SLD](#4-fondamenti-di-programmazione-logica-clausole-di-horn-e-risoluzione-sld)
   - 4.1 Logica del Primo Ordine e Restrizione a Clausole di Horn (van Emden & Kowalski 1976)
   - 4.2 Tassonomia delle Clausole: Fatti, Regole Definite e Goal
   - 4.3 Vantaggi Computazionali e Trattabilità dell'Inferenza
   - 4.4 Dal Principio di Risoluzione Generale di Robinson (1965) alla Risoluzione SLD
   - 4.5 Meccanismo Formale della Risoluzione SLD (Selective Linear Definite)
   - 4.6 Alberi di Derivazione SLD, Spazio di Ricerca e Backtracking
   - 4.7 Ipotesi del Mondo Chiuso (CWA) e Negazione per Fallimento (NAF)
   - 4.8 Il Ruolo della Risoluzione SLD nel Ciclo Deliberativo BDI
5. [Teoria e Algoritmi di Unificazione Logica (Most General Unifier - MGU)](#5-teoria-e-algoritmi-di-unificazione-logica-most-general-unifier---mgu)
   - 5.1 Definizione Algebrica di Termine, Sostituzione e Unificatore
   - 5.2 L'Unificatore Più Generale (MGU) e le sue Proprietà Formali
   - 5.3 Algoritmo di Unificazione di Robinson (1965)
     - 5.3.1 Principio Sintattico, Disagreement Set e Occur Check
     - 5.3.2 Dimostrazione della Complessità Esponenziale nel Caso Peggiore
   - 5.4 Algoritmo di Martelli & Montanari (1982)
     - 5.4.1 Riformulazione come Risoluzione di Sistemi di Equazioni
     - 5.4.2 Le Quattro Regole di Trasformazione: Delete, Decompose, Swap, Eliminate
     - 5.4.3 Teorema di Terminazione e Complessità Polinomiale
   - 5.5 Algoritmo di Unificazione basato su Strutture Dati Union-Find (Tarjan 1975, Knight 1989)
     - 5.5.1 Rappresentazione a Foresta di Insiemi Disgiunti
     - 5.5.2 Operazioni Find con Path Compression e Union by Rank
     - 5.5.3 Complessità Quasi-Lineare $O(n \cdot \alpha(n))$ e Vantaggi per il Tempo Reale
   - 5.6 Tavola Comparativa Sinottica degli Algoritmi di Unificazione
6. [Il Linguaggio AgentSpeak(L) e la Piattaforma JASON](#6-il-linguaggio-agentspeakl-e-la-piattaforma-jason)
   - 6.1 Origine e Sintassi Formale di AgentSpeak(L) (Rao 1996)
   - 6.2 Componenti dello Stato Mentale: Credenze, Desideri, Intenzioni, Eventi
   - 6.3 Anatomia di un Piano: Trigger, Contesto e Corpo
   - 6.4 Semantica Operazionale Formale (SOS - Structural Operational Semantics)
     - 6.4.1 La Configurazione Globale dell'Agente $\langle ag, \mathcal{C}, \mathcal{M}, \mathcal{T} \rangle$
     - 6.4.2 Regole di Transizione di Stato: Percezione, Selezione Eventi, Piani Rilevanti e Applicabili
     - 6.4.3 Adozione dell'Intenzione, Esecuzione dei Passi e Gestione del Fallimento
   - 6.5 L'Architettura Software della Piattaforma Jason (Bordini & Hübner 2007)
     - 6.5.1 Componenti Strutturali: `Ag`, `Circumstance`, `TransitionSystem`
     - 6.5.2 Tracciamento Epistemico delle Fonti di Conoscenza tramite Annotazioni
     - 6.5.3 Layer di Astrazione Ambientale: `AgArch` ed `Environment`
7. [Stato dell'Arte delle Tecniche Decisionali nei Videogiochi (Related Work)](#7-stato-dellarte-delle-tecniche-decisionali-nei-videogiochi-related-work)
   - 7.1 Vincoli Computazionali Real-Time del Game Loop (Frame Budget a 60/120 FPS)
   - 7.2 Macchine a Stati Finiti (FSM) e Macchine a Stati Gerarchiche (HFSM)
   - 7.3 Behavior Trees (BT - Colledanchise & Ögren 2018)
     - 7.3.1 Flusso di Controllo basato sul Tick e Stati di Esecuzione
     - 7.3.2 Nodi Compositi, Decoratori e Nodi Foglia
     - 7.3.3 Pregi, Difetti e Fenomeno del *Tree Bloat*
   - 7.4 Goal-Oriented Action Planning (GOAP - Orkin 2004)
     - 7.4.1 Formalismo STRIPS e Ricerca Euristica Regressiva con A*
     - 7.4.2 Limiti dello Stato Proposizionale Piatto e Costo della Ricerca
   - 7.5 Hierarchical Task Networks (HTN - Millington & Funge 2019)
     - 7.5.1 Decomposizione Top-Down di Compiti Composti in Compiti Primitivi
     - 7.5.2 Controllo Autoriale vs Rigidità Euristica
   - 7.6 Sistemi Decisionali basati su Utilità (Utility AI)
     - 7.6.1 Teoria Economica dell'Utilità e Curve di Risposta Normalizzate
     - 7.6.2 Comportamenti Organici vs la "Maledizione della Taratura" (*Tuning Curse*)
   - 7.7 Tavola Sinottica Comparativa Multi-Dimensionale delle Tecniche di Game AI
8. [Stato dell'Arte sull'Integrazione di Sistemi BDI in Ambienti Virtuali e Game Engine](#8-stato-dellarte-sullintegrazione-di-sistemi-bdi-in-ambienti-virtuali-e-game-engine)
   - 8.1 Piattaforme BDI Dichiarative Accademiche (Jadex, 2APL, GOAL)
   - 8.2 Integrazioni basate su Bridge IPC, Socket di Rete e Middleware (EIS, CArtAgO)
     - 8.2.1 I Colli di Bottiglia: Latenza I/O, Serializzazione e Garbage Collection
     - 8.2.2 Desincronizzazione rispetto al Tick del Frame Rate
   - 8.3 Integrazioni basate su Java Native Interface (JNI)
   - 8.4 Framework BDI Nativi in C++ e Robotici (LightBDI, ROS-BDI, BDI4ROS)
   - 8.5 Compilazione Ahead-Of-Time (AOT) per Linguaggi Logici e per Agenti
   - 8.6 Posizionamento Scientifico della Tesi nel Panorama della Letteratura
9. [Catalogo Analitico e Critico della Letteratura Scientifica di Riferimento](#9-catalogo-analitico-e-critico-della-letteratura-scientifica-di-riferimento)
   - 9.1 I 24 Paper Scientifici e Libri Fondamentali della Tesi
   - 9.2 Sintesi Sinottica degli Autori, Contributi e Correlazioni Concettuali

---

## 1. Teoria dei Sistemi Multi-Agente (MAS) e Comunicazione FIPA-ACL

### 1.1 Definizione Formale e Proprietà dell'Agente Intelligente
Nel campo dell'Intelligenza Artificiale Distribuita (DAI), la nozione di agente trascende quella di mero modulo software o componente computazionale. Secondo la formalizzazione canonica proposta da Wooldridge e Jennings (1995), un **agente** è un'entità computazionale fisica o virtuale insediata all'interno di un ambiente, capace di percepire tale ambiente tramite sensori, di deliberare sul corso d'azione più opportuno e di agire su di esso attraverso attuatori in modo flessibile e autonomo.

La nozione di flessibilità comportamentale è rigorosamente definita attraverso il soddisfacimento simultaneo di quattro proprietà cardinali:
1. **Autonomia:** L'agente opera senza l'intervento diretto o continuo di esseri umani o di altri processi esterni, possedendo il pieno controllo sia sul proprio stato interno (*internal state*) che sulle decisioni relative all'esecuzione delle proprie azioni. L'autonomia implica che l'agente non possa essere "forzato" dall'esterno ad eseguire un'operazione, ma scelga se e come soddisfare una richiesta in base ai propri obiettivi correnti e credenze.
2. **Reattività (*Reactivity*):** L'agente percepisce il contesto ambientale e risponde alle modifiche e agli stimoli esterni in modo tempestivo. La reattività garantisce che l'agente non rimanga vincolato ciecamente a piani predeterminati qualora l'ambiente renda tali piani inefficaci o dannosi.
3. **Proattività (*Proactiveness*):** L'agente non si limita a reagire passivamente agli eventi sensoriali (comportamento tipico dei sistemi a regole *event-driven* o delle architetture puramente subsumption), ma prende l'iniziativa orientando la propria condotta verso il soddisfacimento di obiettivi a lungo termine (*goal-directed behavior*).
4. **Abilità Sociale (*Social Ability*):** L'agente è in grado di interagire e cooperare con altri agenti (e potenzialmente con utenti umani) attraverso un linguaggio di comunicazione espressivo ad alto livello, negoziando compiti, coordinando risorse e condividendo conoscenze.

### 1.2 Tassonomia degli Ambienti Operativi
La progettazione teorica di un'architettura decisionale per agenti dipende intrinsecamente dalla tipologia di ambiente (*Environment*) con cui l'agente interagisce. Russell e Norvig (2020) classificano gli ambienti lungo le seguenti dimensioni ortogonali:
- **Completamente Osservabile vs Parzialmente Osservabile:** Se i sensori dell'agente consentono di accedere alla totalità dello stato del mondo in ogni istante temporale, l'ambiente è completamente osservabile. Nei videogiochi complessi e nel mondo reale, gli ambienti sono tipicamente *parzialmente osservabili*: l'agente possiede una percezione limitata (cono visivo, raggio uditivo), costringendolo a costruire e mantenere un modello epistemico interno (una *Belief Base*) per rappresentare ciò che non è visibile al momento.
- **Deterministico vs Stocastico:** L'ambiente è deterministico se lo stato successivo è interamente specificato dallo stato attuale e dall'azione intrapresa dall'agente. Se intervengono fattori casuali, rumore o interferenze di altri agenti autonomi, l'ambiente diventa *stocastico*, rendendo i piani suscettibili a fallimenti imprevisti.
- **Statico vs Dinamico:** Se l'ambiente muta mentre l'agente sta deliberando, l'ambiente è *dinamico*. I videogiochi operano a frequenze di aggiornamento elevate (60–120 FPS); pertanto, un agente che impiega troppo tempo per decidere rischia di agire su uno stato non più valido (*deliberative deadlock*).
- **Discreto vs Continuo:** Riguarda la natura del tempo e dello spazio. Se il numero di stati percettivi e di azioni possibili è finito e numerabile (es. scacchi), l'ambiente è discreto. Se coordinate spaziali, rotazioni e tempo scorrono con continuità reale (es. motori fisici 3D), l'ambiente è *continuo*.
- **Singolo Agente vs Multi-Agente:** Se l'ambiente contiene altre entità autonome che perseguono obiettivi propri (cooperativi o competitivi), l'agente deve considerare gli impatti reciproci delle azioni, rendendo necessaria la teoria dei giochi o protocolli di coordinamento.

### 1.3 Sistemi Multi-Agente e Paradigmi di Cooperazione
Un **Sistema Multi-Agente (MAS)** è un ecosistema distribuito costituito da molteplici agenti interagenti (Sycara 1998). La cooperazione all'interno di un MAS non presuppone un controllore centralizzato onnisciente, bensì emerge dall'interazione tra pari:
- **Comunicazione Diretta:** Scambio esplicito di messaggi semantici strutturati punto-a-punto (*point-to-point*) o in diffusione (*broadcast*).
- **Comunicazione Indiretta o Stigmergia:** Interazione mediata dall'ambiente fisico o virtuale. Gli agenti modificano tracce o artefatti ambientali (es. feromoni artificiali, segnali sonori nel mondo di gioco) che influenzano le percezioni e le decisioni successive degli altri agenti.
- **Organizzazioni Sociali e Ruoli:** Ripartizione strutturata delle responsabilità, gerarchie (leader/follower, venditore/acquirente) e protocolli formali di interazione.

### 1.4 Teoria degli Atti Linguistici (Speech Act Theory)
I modelli informatici tradizionali di comunicazione (ad esempio chiamate di procedura remota RPC, socket a byte-stream o API REST sincrone) si fondano su un paradigma imperativo: l'invocazione di un endpoint ordina l'esecuzione di una porzione di codice all'interno del processo ricevente. Questo approccio viola in radice il principio cardine dell'**Autonomia dell'Agente**: nessun agente esterno può forzare deterministicamente un altro agente a compiere un'azione o a mutare la propria cognizione interna contro la sua volontà.

Per risolvere questa contraddizione fondamentale, la comunicazione nei sistemi ad agenti viene formalizzata attraverso la **Teoria degli Atti Linguistici (*Speech Act Theory*)**, formulata originariamente dal filosofo John L. Austin (1962) e successivamente sviluppata e assiomatizzata da John Searle (1969).

Secondo la teoria pragmatica del linguaggio, il proferimento di una frase o la trasmissione di un messaggio non è un mero trasferimento passivo di simboli, bensì costituisce a tutti gli effetti un'**azione** volta a modificare la realtà o lo stato mentale degli interlocutori. Searle individua tre livelli dimensionali in ogni atto comunicativo:
1. **Atto Locutorio (*Locutionary Act*):** L'emissione fisica o sintattica dell'enunciato conforme a una grammatica e a un vocabolario (es. la sequenza di bit o caratteri trasmessa).
2. **Atto Illocutorio (*Illocutionary Act*):** L'intenzione o forza pragmatica che il locutore attribuisce al messaggio (es. affermare, promettere, ordinare, richiedere, avvertire).
3. **Atto Perlocutorio (*Perlocutionary Act*):** L'effetto psicologico o comportamentale effettivo prodotto sull'ascoltatore in virtù dell'atto illocutorio (es. indurlo a credere qualcosa o a svolgere un compito).

Negli agenti intelligenti, la forza illocutoria viene resa esplicita associando ad ogni messaggio una specifica etichetta semantica universale, denominata **Performativa (*Performative*)**.

### 1.5 Lo Standard Internazionale FIPA-ACL e le Performative Comunicative
Al fine di standardizzare l'interoperabilità semantica tra agenti eterogenei, la *Foundation for Intelligent Physical Agents* (FIPA), organismo confluito nell'IEEE, ha codificato lo standard **FIPA-ACL** (*Agent Communication Language*, 2002).

Un messaggio conforme a FIPA-ACL è modellato formalmente come una tupla strutturata contenente metadati semantici espliciti:
$$\text{Message} = \langle \text{sender}, \text{receiver}, \text{performative}, \text{content}, \text{language}, \text{ontology}, \text{protocol}, \text{conversation-id} \rangle$$

Le performative fondamentali utilizzate nei sistemi cognitivi BDI (e incorporate nella semantica di AgentSpeak e Jason) si articolano nelle seguenti categorie operative:
- **`tell` (Informativa affermativa):** Il mittente informa il ricevente che ritiene vera una data proposizione logica $\phi$. Ricevendo una `tell`, un agente autonomo non adotta automaticamente $\phi$ come verità assoluta; piuttosto, registra che il mittente crede $\phi$ ed eventualmente inserisce la credenza nella propria base di conoscenza annotando la fonte: $\phi[\text{source}(mittente)]$.
- **`untell` (Informativa negativa):** Il mittente comunica che una proposizione $\phi$, precedentemente affermata, non è più considerata vera. Il ricevente rimuove o aggiorna la corrispondente credenza dalla propria base di conoscenza.
- **`achieve` (Richiesta di perseguimento obiettivo):** Il mittente richiede al destinatario di adottare ed eseguire un nuovo obiettivo di realizzazione (*achievement goal*, denotato sintatticamente con $+!\psi$). Il ricevente valuterà in base alla propria autonomia se accogliere la richiesta, trasformandola in un evento interno che innescherà la ricerca di un piano operativo applicabile.
- **`unachieve` (Cancellazione di obiettivo):** Il mittente richiede la revoca o l'interruzione di un obiettivo precedentemente richiesto ($-!\psi$).
- **`askOne` (Interrogazione singola):** Il mittente interroga il ricevente per sapere se una determinata formula logica unifica con la sua base di credenze, richiedendo la prima sostituzione valida per le variabili libere contenute nella query.
- **`askAll` (Interrogazione esaustiva):** Il mittente richiede la totalità delle sostituzioni coerenti con la base di credenze del ricevente.
- **`askHow` (Interrogazione procedurale):** L'agente richiede a un altro agente di condividere i piani presenti nella propria libreria (*Plan Library*) atti a risolvere un determinato evento scatenante.
- **`cfp` (*Call for Proposal*):** Avvia un protocollo di negoziazione (es. *Contract Net Protocol*, Smith 1980), invitando molteplici agenti a sottomettere offerte per un compito.
- **`propose` / `refuse`:** L'agente risponde a una `cfp` presentando un'offerta quantitativa o rifiutando la partecipazione.
- **`accept_proposal` / `reject_proposal`:** Il coordinatore ratifica o declina le proposte ricevute dagli appaltatori.

### 1.6 Semantica Formale degli Atti FIPA: Precondizioni di Fattibilità ed Effetti Razionali
La semantica formale di FIPA-ACL è rigorosamente basata sulla logica modale BDI e definita in termini di:
1. **Precondizioni di Fattibilità (*Feasibility Preconditions - FP*):** Condizioni mentali che devono essere soddisfatte affinché il mittente possa proferire l'atto comunicativo in modo sincero e razionale. Ad esempio, per inviare un messaggio $\text{tell}(i, j, \phi)$, il mittente $i$ deve credere che $\phi$ sia vero ($\mathcal{B}_i \phi$) e deve credere che il ricevente $j$ non creda già che $\phi$ sia vero ($\neg \mathcal{B}_i \mathcal{B}_j \phi$).
2. **Effetto Razionale (*Rational Effect - RE*):** Lo stato mentale che il mittente desidera indurre nel ricevente attraverso l'atto. Per $\text{tell}(i, j, \phi)$, l'effetto razionale è che il ricevente creda $\phi$ ($\mathcal{B}_j \phi$). Tuttavia, l'effetto razionale non è garantito a priori, dipendendo dall'autonomia e dalla fiducia epistemica del ricevente.

---

## 2. Il Modello Belief-Desire-Intention (BDI): Origini Filosofiche e Razionalità Pratica

### 2.1 La Filosofia dell'Azione di Michael E. Bratman (1987)
Il modello **Belief-Desire-Intention (BDI)** affonda le proprie radici teoriche nell'opera miliare del filosofo di Stanford Michael E. Bratman: *"Intention, Plans, and Practical Reasoning"* (1987).

Prima del lavoro di Bratman, la filosofia della mente e la teoria standard della decisione razionale (ereditata dalla tradizione aristotelica e dall'utilitarismo davidsoniano) consideravano il comportamento razionale come il risultato dell'interazione dicotomica tra due sole categorie mentali:
- **Credenze (*Beliefs*):** La rappresentazione informativa sul mondo, ovvero ciò che il soggetto assume essere vero o falso.
- **Desideri (*Desires*):** Le disposizioni motivazionali, ovvero ciò che il soggetto desidera o trova vantaggioso realizzare.

Secondo il modello classico desideri-credenze, l'azione razionale è semplicemente quella che massimizza l'utilità attesa calcolata su tutti i desideri ponderati alla luce delle credenze correnti.

### 2.2 Il Paradosso della Risorsa Limitata e la Paralisi Deliberativa
Bratman individua la lacuna fatale del modello classico quando viene applicato ad **agenti a razionalità limitata (*resource-bounded agents*)**, categoria a cui appartengono sia gli esseri umani che i calcolatori elettronici. Un agente reale possiede risorse computazionali, memoria e tempo strettamente finiti.

Se un agente dovesse ricalcolare costantemente la condotta ottima a partire dall'interezza dei propri desideri e credenze ogni qualvolta l'ambiente subisce una minima variazione, cadrebbe inevitabilmente nella **paralisi deliberativa (*deliberative deadlock*)**: il tempo impiegato per decidere quale azione compiere supererebbe il tempo utile entro cui l'azione deve essere eseguita, portando al collasso operativo dell'agente.

Per superare questa impasse, Bratman dimostra l'esigenza logico-funzionale di una terza categoria mentale irriducibile: l'**Intenzione (*Intention*)**.

### 2.3 I Tre Ruoli Funzionali Fondamentali delle Intenzioni
Un'intenzione non è un semplice desiderio più intenso o preferito; essa rappresenta un **impegno all'azione (*commitment to act*)**. Quando un agente forma un'intenzione, egli assume uno stato mentale persistente che vincola e orienta il suo ragionamento pratico futuro. Bratman formalizza tre funzioni vitali svolte dalle intenzioni:

#### 2.3.1 Filtro di Ammissibilità (*Screen of Admissibility*)
Le intenzioni già adottate agiscono come un severo filtro selettivo a monte di qualsiasi deliberazione successiva. Quando l'agente valuta nuovi desideri o opzioni d'azione concorrenti, vengono scartate a costo computazionale nullo tutte le opzioni che risultano logicamente o praticamente incompatibili con le intenzioni a cui l'agente si è già vincolato. In questo modo, lo spazio di ricerca combinatorio dell'agente viene drasticamente potato, impedendo che l'agente sprechi cicli di calcolo su percorsi incoerenti.

#### 2.3.2 Guida Mezzi-Fini (*Means-End Driving*)
Poiché l'agente non possiede piani totalmente completi fin dall'inizio, le intenzioni si presentano come piani ad alto livello o parziali. L'adozione di un'intenzione genera una forza propulsiva razionale: essa costringe l'agente a deliberare sui **mezzi** necessari per conseguire il **fine** stabilito. L'intenzione iniziale genera così una gerarchia dinamica di sotto-obiettivi (*sub-goals*) e azioni concrete che completano i dettagli esecutivi man mano che si rendono necessari.

#### 2.3.3 Mancata Riconsiderazione di Default (*Non-Reconsideration by Default*)
Una volta adottata un'intenzione, l'agente non deve rimetterla continuamente in discussione ad ogni ciclo di clock o istante percettivo. L'intenzione possiede una naturale inerzia o stabilità temporale: l'agente persevera nel piano stabilito a meno che non intervengano eventi imprevisti di rilevanza eccezionale che invalidano palesemente i presupposti del piano o dimostrano il raggiungimento/fallimento irreversibile dell'obiettivo. Questo principio protegge l'agente dalla continua oscillazione decisionale.

### 2.4 Piani Parziali, Gerarchici e Impegno Razionale (*Commitment*)
Le intenzioni sono strutturate come **piani parziali e gerarchici**:
- L'agente non pianifica ogni singola mossa atomica da qui all'infinito futuro, poiché l'ambiente dinamico renderebbe tali piani obsoleti prima ancora di essere eseguiti.
- L'agente fissa gli obiettivi strategici generali e specifica i passi operativi immediati, delegando la pianificazione dei passi successivi all'istante in cui saranno realmente affrontati, integrando le credenze sensoriali più aggiornate.
- Il concetto di **Commitment** quantifica il grado di determinazione con cui l'agente persegue il proprio piano, bilanciando la perseveranza (*proattività*) con la capacità di abbandonare piani non più fattibili (*reattività*).

---

## 3. Formalizzazione Logico-Matematica del Modello BDI (Rao & Georgeff)

### 3.1 Il Paradigma del Tempo Ramificato (*Branching-Time Paradigm*)
Muovendo dall'analisi filosofica di Bratman, Anand S. Rao e Michael P. Georgeff (1991, 1995) hanno elaborato la formalizzazione logico-matematica standard del paradigma BDI, fondandola sulla logica modale temporale e sul paradigma del **Tempo Ramificato (*Branching Time*)**.

Nel modello lineare, il tempo evolve lungo una sequenza univoca di stati passati, presenti e futuri. Al contrario, per modellare un agente che delibera in un universo non deterministico, il tempo deve essere concepito come una struttura ad albero:
- Il passato è una linea retta fissa e immutabile (storia già accaduta).
- Il presente è un nodo dell'albero.
- Il futuro si ramifica in molteplici percorsi alternativi (*branching paths*). Ciascuna ramificazione rappresenta un esito possibile determinato dalle scelte decisionali dell'agente, dalle azioni di altri agenti o da eventi casuali dell'ambiente.

### 3.2 Strutture di Kripke e Relazioni di Accessibilità Epistemica
La semantica dei mondi possibili (*Possible-Worlds Semantics*) di Kripke viene impiegata per formalizzare gli stati mentali dell'agente in ciascun istante temporale.

Un modello BDI è formalizzato come una struttura:
$$\mathcal{M} = \langle W, T, \mathcal{R}_B, \mathcal{R}_D, \mathcal{R}_I, \Phi, \pi \rangle$$
dove:
- $W$ è un insieme non vuoto di mondi possibili, ciascuno dei quali è una struttura temporale ad albero.
- $T$ è un insieme discreto di punti temporali ordinati temporalmente.
- $\Phi$ è l'insieme delle proposizioni atomiche del dominio.
- $\pi: W \times T \to 2^\Phi$ è una funzione di interpretazione che associa ad ogni coppia (mondo, tempo) le formule proposizionali vere.
- $\mathcal{R}_B, \mathcal{R}_D, \mathcal{R}_I \subseteq (W \times T) \times W$ sono le **relazioni di accessibilità epistemica** che associano ad un dato mondo e istante temporale l'insieme dei mondi accessibili secondo le credenze, i desideri e le intenzioni dell'agente:
  - $\mathcal{R}_B$: definisce i mondi che l'agente considera compatibili con le proprie conoscenze correnti (*Belief-accessible worlds*).
  - $\mathcal{R}_D$: definisce i mondi in cui i desideri dell'agente trovano realizzazione (*Desire-accessible worlds*).
  - $\mathcal{R}_I$: definisce i mondi che l'agente si è attivamente impegnato a realizzare (*Intention-accessible worlds*).

### 3.3 Logica Temporale ad Albero di Calcolo: Sintassi e Semantica di $CTL^*$
Per esprimere proprietà lungo la struttura ad albero temporale, Rao e Georgeff estendono la logica $CTL^*$ (*Computation Tree Logic*). La logica combina due classi di operatori:

#### Quantificatori sui Cammini (Path Quantifiers)
Valutati rispetto a un nodo di stato $s$:
- $\mathbf{A} \, \phi$ (**All**): la formula $\phi$ è vera su **tutti** i cammini che si originano dal nodo $s$.
- $\mathbf{E} \, \phi$ (**Exists**): esiste **almeno un** cammino originato da $s$ lungo il quale $\phi$ è vera.

#### Operatori Temporali Lineari (Linear Temporal Operators)
Valutati lungo un determinato cammino temporale $p = (s_0, s_1, s_2, \dots)$:
- $\mathbf{X} \, \phi$ (**Next**): la formula $\phi$ è vera nel nodo immediatamente successivo ($s_1$).
- $\mathbf{F} \, \phi$ (**Future / Eventually**): la formula $\phi$ è vera in almeno un nodo futuro del cammino ($\exists i \ge 0: s_i \models \phi$).
- $\mathbf{G} \, \phi$ (**Globally / Always**): la formula $\phi$ è vera in tutti i nodi futuri del cammino ($\forall i \ge 0: s_i \models \phi$).
- $\phi \, \mathbf{U} \, \psi$ (**Until**): la formula $\phi$ rimane vera in tutti i nodi intermedi finché $\psi$ non diventa vera ($\exists k \ge 0: s_k \models \psi \land \forall j < k: s_j \models \phi$).

### 3.4 Modalità Doxastiche e Teleologiche: $\mathcal{B}$, $\mathcal{D}$, $\mathcal{I}$
Agli operatori temporali vengono affiancati gli operatori modali BDI:
- $\mathcal{B}(\phi)$: L'agente crede che $\phi$ sia vero. Formalmente: $\phi$ è vera in tutti i mondi accessibili mediante $\mathcal{R}_B$. La modalità $\mathcal{B}$ soddisfa gli assiomi del sistema modale $KD45$ (consistenza logica, introspezione positiva e negativa).
- $\mathcal{D}(\phi)$: L'agente desidera che $\phi$ sia vero. Soddisfa il sistema $KD$ (consistenza dei desideri).
- $\mathcal{I}(\phi)$: L'agente intende realizzare $\phi$. Soddisfa il sistema $KD$ (consistenza delle intenzioni: l'agente non può intendere simultaneamente $\phi$ e $\neg \phi$).

### 3.5 Assiomi di Compatibilità: Realismo Debole vs Realismo Forte
Uno dei contributi teorici più significativi di Rao e Georgeff risiede nella formalizzazione delle interrelazioni che devono sussistere tra le tre relazioni di accessibilità affinché l'agente sia razionale:

1. **Assioma di Realismo Debole (*Weak Realism*):**
   Un agente non può desiderare o intendere qualcosa che crede essere assolutamente falso:
   $$\mathcal{I}(\phi) \implies \neg \mathcal{B}(\neg \phi) \quad \text{e} \quad \mathcal{D}(\phi) \implies \neg \mathcal{B}(\neg \phi)$$
2. **Assioma di Realismo Forte (*Strong Realism*):**
   Formalizza l'inclusione insiemistica delle relazioni di accessibilità:
   $$\mathcal{R}_I \subseteq \mathcal{R}_D \subseteq \mathcal{R}_B$$
   Questo principio garantisce che:
   - Se un mondo è compatibile con le intenzioni dell'agente, esso deve essere necessariamente un mondo desiderabile ($\mathcal{R}_I \subseteq \mathcal{R}_D$).
   - Se un mondo è desiderabile, esso deve essere creduto possibile dall'agente ($\mathcal{R}_D \subseteq \mathcal{R}_B$).
   L'agente non persegue mai chimere che egli stesso giudica irrealizzabili.

### 3.6 Strategie Razionali di Impegno Temporale (*Commitment Strategies*)
La dinamica temporale con cui un agente abbandona o preserva le proprie intenzioni definisce la sua strategia di impegno razionale (*commitment strategy*). Rao e Georgeff ne individuano tre formulazioni canoniche:

#### 3.6.1 Impegno Cieco o Fanatico (*Blind / Fanatical Commitment*)
L'agente mantiene la propria intenzione $\phi$ a oltranza, perseverando finché non acquisisce la credenza che l'obiettivo sia stato pienamente soddisfatto:
$$\mathcal{I}(\phi) \implies \mathbf{A} \left( \mathcal{I}(\phi) \, \mathbf{U} \, \mathcal{B}(\phi) \right)$$
*Criticità:* Se l'ambiente muta rendendo l'obiettivo irrealizzabile, l'agente cieco rimarrà bloccato all'infinito nel tentativo di perseguire l'impossibile.

#### 3.6.2 Impegno Determinato (*Single-Minded Commitment*)
L'agente mantiene l'intenzione finché non crede che sia stata soddisfatta, oppure finché non realizza che l'obiettivo è divenuto completamente irraggiungibile:
$$\mathcal{I}(\phi) \implies \mathbf{A} \left( \mathcal{I}(\phi) \, \mathbf{U} \, \left( \mathcal{B}(\phi) \lor \neg \mathcal{B}(\mathbf{E}\mathbf{F}\phi) \right) \right)$$
Questa rappresenta la strategia standard della maggior parte dei sistemi BDI pragmatici.

#### 3.6.3 Impegno Aperto (*Open-Minded Commitment*)
L'agente mantiene l'intenzione finché la ritiene raggiungibile e finché continua a desiderarla: se i suoi desideri ad alto livello mutano, l'intenzione viene revocata:
$$\mathcal{I}(\phi) \implies \mathbf{A} \left( \mathcal{I}(\phi) \, \mathbf{U} \, \left( \mathcal{B}(\phi) \lor \neg \mathcal{D}(\phi) \lor \neg \mathcal{B}(\mathbf{E}\mathbf{F}\phi) \right) \right)$$

### 3.7 La Transizione dall'Astrazione Logica all'Architettura Astratta Eseguibile
Sebbene la logica modale BDI in $CTL^*$ fornisca una solida fondazione formale per specificare e verificare formalmente i sistemi ad agenti, essa è computazionalmente intrattabile per l'esecuzione diretta: il problema del *Model Checking* in $CTL^*$ ha complessità iperspaziale o esponenziale.

Per tradurre la teoria in calcolo pratico, Rao e Georgeff (1995) hanno definito l'**Architettura Astratta BDI**, mappando gli operatori logici su strutture dati algoritmiche concrete:
- Le formule doxastiche $\mathcal{B}$ diventano un database relazionale indicizzato di fatti simbolici: la **Belief Base**.
- Le formule teleologiche $\mathcal{D}$ diventano eventi di comparsa di nuovi obiettivi nella **Event Queue**.
- Le modalità intenzionali $\mathcal{I}$ diventano strutture computazionali attive composte da stack di piani procedurali: le **Intentions**.
- Il ragionamento modale continuo viene rimpiazzato da un ciclo di controllo discreto e deterministico: il **Ciclo di Ragionamento BDI (*BDI Reasoning Cycle*)**.

---

## 4. Fondamenti di Programmazione Logica, Clausole di Horn e Risoluzione SLD

### 4.1 Logica del Primo Ordine e Restrizione a Clausole di Horn (van Emden & Kowalski 1976)
La programmazione logica, fondata sul celebre aforisma di Robert Kowalski *"Algorithm = Logic + Control"* (1979), impiega la logica matematica formale non solo come strumento dichiarativo di rappresentazione della conoscenza, ma come vero e proprio linguaggio di computazione ed inferenza.

Nella logica del primo ordine (calcolo dei predicati), la dimostrazione automatica di teoremi su formule ben formate generiche è un problema computazionalmente semi-decidibile e, nel caso proposizionale finito, NP-completo. Per rendere l'inferenza trattabile e lineare, Maarten van Emden e Robert Kowalski (1976) hanno introdotto l'uso delle **Clausole di Horn**.

Una clausola nel calcolo dei predicati è una disgiunzione logica di letterali:
$$L_1 \lor L_2 \lor \dots \lor L_m$$
dove ciascun letterale $L_i$ è un atomo $A$ (letterale positivo) oppure la sua negazione $\neg A$ (letterale negativo).

Una **Clausola di Horn** è definita formalmente come una clausola contenente **al massimo un letterale positivo**.

### 4.2 Tassonomia delle Clausole: Fatti, Regole Definite e Goal
In base al numero e alla tipologia di letterali, le clausole di Horn si ripartiscono in tre categorie teoriche:

1. **Fatti (Clausole definite unitarie):**
   Clausole costituite da esattamente un letterale positivo e zero letterali negativi:
   $$A \quad \equiv \quad A \leftarrow \text{true}$$
   Rappresentano assiomi incondizionati o asserzioni di verità assoluta nella base di conoscenza (es. $\text{nemico}(\text{orco})$).

2. **Regole Definite (Clausole di Horn con corpo non vuoto):**
   Clausole costituite da esattamente un letterale positivo (detto **Testa** o *Head*) e uno o più letterali negativi (detti congiuntamente **Corpo** o *Body*):
   $$A \lor \neg B_1 \lor \neg B_2 \dots \lor \neg B_n$$
   Applicando l'equivalenza logica $(P \lor \neg Q) \equiv (Q \implies P)$ e le leggi di De Morgan, la formula viene riscritta canonicamente come un'implicazione logica:
   $$A \leftarrow B_1 \land B_2 \land \dots \land B_n$$
   che nella sintassi standard di Prolog e AgentSpeak assume la forma:
   $$A \text{ :- } B_1, B_2, \dots, B_n.$$
   Significato semantico: la testa $A$ è considerata vera se tutti i sotto-obiettivi $B_1, \dots, B_n$ del corpo vengono provati simultaneamente come veri.

3. **Goal o Query (Clausole negative o di confutazione):**
   Clausole prive di letterali positivi, composte esclusivamente da letterali negativi:
   $$\neg G_1 \lor \neg G_2 \lor \dots \lor \neg G_m \quad \equiv \quad \leftarrow G_1 \land \dots \land G_m$$
   Rappresentano la negazione della query che si intende dimostrare, innescando la dimostrazione per confutazione (*proof by refutation*).

### 4.3 Vantaggi Computazionali e Trattabilità dell'Inferenza
La restrizione alle clausole di Horn apporta benefici determinanti:
- Elimina l'ambiguità delle disgiunzioni positive multiple (es. $A \lor B$, in cui non è noto quale dei due disgiunti sia vero).
- Consente una semantica dei modelli minimi (*Minimal Model Semantics*): l'intersezione di tutti i modelli di Herbrand di un programma a clausole di Horn è ancora un modello di Herbrand, garantendo l'esistenza di un modello canonico unico a costo minimo.
- Trasforma il problema della deduzione logica generale in un processo orientato agli obiettivi guidato dalla sintassi, con complessità drasticamente ridotta.

### 4.4 Dal Principio di Risoluzione Generale di Robinson (1965) alla Risoluzione SLD
Nel 1965, John Alan Robinson formulò il **Principio di Risoluzione Generale**, dimostrando che una singola regola inferenziale è corretta e confutazionalmente completa per la logica del primo ordine in Forma Normale a Congiunzioni (CNF):
$$\frac{A \lor C_1 \quad \neg B \lor C_2}{(C_1 \lor C_2)\theta} \quad \text{dove } \theta = \text{mgu}(A, B)$$

Tuttavia, applicare la risoluzione libera su clausole arbitrarie innesca un'esplosione combinatoria incontrollabile: ad ogni passaggio, qualsiasi coppia di clausole unificabili può essere selezionata, generando un numero esponenziale di risolventi inutili.

Per conferire determinismo e direzione all'inferenza, Kowalski e van Emden definirono la **Risoluzione SLD** (*Selective Linear Definite clause resolution*), che vincola la risoluzione ad operare esclusivamente lungo una catena lineare orientata dagli obiettivi.

### 4.5 Meccanismo Formale della Risoluzione SLD (Selective Linear Definite)
L'acronimo **SLD** specifica le tre proprietà costruttive della derivazione:
- **S (Selective):** Una regola di selezione prefissata (tipicamente *leftmost*: il primo atomo a sinistra del goal corrente) sceglie univocamente il letterale da risolvere ad ogni passo.
- **L (Linear):** La sequenza di derivazione è rigorosamente lineare: ogni passo combina il goal derivato al passo precedente $G_i$ con una singola clausola definita prelevata dalla base di conoscenza per produrre $G_{i+1}$.
- **D (Definite clauses):** L'intero programma logico consiste esclusivamente di clausole di Horn definite.

Dato un goal iniziale $G_0 = \leftarrow L_1, L_2, \dots, L_m$ e una base di conoscenza $\mathcal{P}$, l'algoritmo esegue iterativamente la seguente transizione:
1. **Selezione:** La funzione di selezione estrae un letterale $L_k$ da $G_i$.
2. **Matching e Unificazione:** Il motore ricerca in $\mathcal{P}$ una clausola la cui testa $H$ unifichi con $L_k$. Per evitare collisioni tra le variabili omonime della regola e quelle del goal, le variabili della clausola vengono preventivamente rinominate in modo univoco (**Standardize Apart**): $H' \leftarrow B'_1, \dots, B'_n$. Viene calcolato l'unificatore più generale:
   $$\theta = \text{mgu}(L_k, H')$$
3. **Derivazione del Risolvente:** Il letterale $L_k$ viene sostituito dal corpo della regola, applicando la sostituzione $\theta$ all'intera formula risultante:
   $$G_{i+1} = \left( \leftarrow L_1, \dots, L_{k-1}, B'_1, \dots, B'_n, L_{k+1}, \dots, L_m \right)\theta$$
4. **Terminazione con Successo:** Se attraverso successive risoluzioni si ottiene la clausola vuota (denotata convenzionalmente con $\square$), la derivazione termina con successo. La composizione cumulativa delle sostituzioni:
   $$\Theta = \theta_1 \circ \theta_2 \circ \dots \circ \theta_k$$
   ristretta alle variabili libere originarie di $G_0$, costituisce la **risposta calcolata (*computed answer substitution*)**.

### 4.6 Alberi di Derivazione SLD, Spazio di Ricerca e Backtracking
L'intero spazio di ricerca per un dato programma e una data query è rappresentabile graficamente come un **Albero SLD (*SLD-Tree*)**:
- La radice è la query originaria $G_0$.
- Ciascun nodo intermedio è una clausola goal.
- Gli archi uscenti da un nodo corrispondono alle diverse clausole del programma che unificano con il letterale selezionato.
- Le foglie dell'albero possono essere di tre tipi:
  1. **Nodi di Successo ($\square$):** Raggiungimento della clausola vuota (soluzione valida).
  2. **Nodi di Fallimento Finito:** Il letterale selezionato non unifica con alcuna testa di clausola nel database; il ramo si arresta.
  3. **Rami Infiniti:** Sequenze illimitate di derivazione causate da regole ricorsive prive di clausola base o con ricorsione a sinistra non controllata.

La strategia di attraversamento standard adottata nei motori di programmazione logica (come la *Warren Abstract Machine* di Prolog e i moduli di deduzione BDI) è la visita in profondità con ritorno indietro (**Depth-First Search with Backtracking**):
- Il motore esplora il primo ramo a sinistra.
- Ad ogni bivio (presenza di più clausole candidate per unificare con lo stesso goal), viene creato un punto di scelta (**ChoicePoint**) salvando lo stato delle sostituzioni correnti nello stack.
- Qualora un ramo termini con un fallimento, l'interprete esegue il *backtracking*: ripristina lo stato al punto di scelta più recente e tenta la clausola alternativa successiva.

### 4.7 Ipotesi del Mondo Chiuso (CWA) e Negazione per Fallimento (NAF)
Nella logica classica del primo ordine, la negazione $\neg \phi$ è valida se e solo se è possibile dimostrare formalmente che $\phi$ è falso in tutti i modelli possibili.

Nella programmazione logica e nei sistemi per agenti, si applica l'**Ipotesi del Mondo Chiuso (*Closed World Assumption - CWA*)** formulata da Reiter (1978): tutto ciò che non è esplicitamente presente nella base di conoscenza o che non può essere logicamente derivato da essa, viene ipotizzato essere falso.

Su questa base poggia la **Negazione per Fallimento (*Negation as Failure - NAF*)**, indicata con l'operatore $\text{not}$ o $\sim$ (Clark 1978):
- La query $\text{not } \phi$ ha successo se il tentativo di dimostrare $\phi$ tramite risoluzione SLD **fallisce esaustivamente** (cioè l'albero SLD per $\phi$ è finito e non contiene alcun nodo foglia $\square$).
- Se invece $\phi$ viene dimostrato con successo, $\text{not } \phi$ fallisce immediatamente.

### 4.8 Il Ruolo della Risoluzione SLD nel Ciclo Deliberativo BDI
Nel ciclo di ragionamento BDI e nella semantica di AgentSpeak, la risoluzione SLD costituisce l'organo cognitivo di valutazione dei contesti:
- Quando un evento seleziona un insieme di piani candidati, ciascun piano presenta una guardia logica denominata **Contesto (*Context*)**.
- Il contesto è una congiunzione di letterali che interroga la memoria epistemica dell'agente.
- L'agente lancia un'istanza di risoluzione SLD trattando il contesto come una query $G_0$ risolta a partire dalle clausole presenti nella **Belief Base**.
- Solo se la risoluzione SLD produce successo, il piano viene dichiarato *applicabile* e le sostituzioni calcolate $\theta$ istanziano le variabili del corpo del piano.

---

## 5. Teoria e Algoritmi di Unificazione Logica (Most General Unifier - MGU)

### 5.1 Definizione Algebrica di Termine, Sostituzione e Unificatore
L'operazione atomica basilare su cui si regge l'intera deduzione logica è l'**Unificazione**.

Sia dato un insieme numerabile di variabili $\mathcal{V} = \{X, Y, Z, \dots\}$ e un insieme graduato di simboli di funzione e costanti $\mathcal{F}$. L'insieme dei termini del prim'ordine $\mathcal{T}(\mathcal{F}, \mathcal{V})$ è definito induttivamente:
1. Ogni variabile $X \in \mathcal{V}$ è un termine.
2. Ogni costante $c \in \mathcal{F}$ (simbolo di arità 0) è un termine.
3. Se $f \in \mathcal{F}$ è un simbolo di funzione di arità $n \ge 1$ e $t_1, \dots, t_n$ sono termini, allora $f(t_1, \dots, t_n)$ è un termine.

Una **Sostituzione** $\sigma$ è una funzione $\sigma: \mathcal{V} \to \mathcal{T}(\mathcal{F}, \mathcal{V})$ definita su un dominio finito di variabili $\text{Dom}(\sigma) \subset \mathcal{V}$, convenzionalmente rappresentata come un insieme finito di coppie variabile-termine:
$$\sigma = \{X_1 \mapsto t_1, X_2 \mapsto t_2, \dots, X_k \mapsto t_k\}$$
tale che $X_i \neq t_i$ e tutte le $X_i$ siano distinte.

L'applicazione di una sostituzione $\sigma$ a un termine $s$, denotata con $s\sigma$, consiste nel rimpiazzare simultaneamente ogni occorrenza della variabile $X_i$ in $s$ con il corrispondente termine $t_i$.

Date due sostituzioni $\sigma$ e $\tau$, la loro **composizione** $\sigma \circ \tau$ è definita in modo che per ogni termine $t$:
$$t(\sigma \circ \tau) = (t\sigma)\tau$$

Dati due termini $s$ e $t$, un **Unificatore** per $s$ e $t$ è una sostituzione $\theta$ tale che:
$$s\theta = t\theta$$
Se tale $\theta$ esiste, i due termini si dicono **unificabili**.

### 5.2 L'Unificatore Più Generale (MGU) e le sue Proprietà Formali
In generale, possono esistere infiniti unificatori per due termini. Ad esempio, per $s = f(X)$ e $t = f(Y)$, le sostituzioni $\theta_1 = \{X \mapsto a, Y \mapsto a\}$, $\theta_2 = \{X \mapsto b, Y \mapsto b\}$, $\theta_3 = \{X \mapsto Y\}$ rendono tutte identici i termini. Tuttavia, $\theta_1$ e $\theta_2$ vincolano prematuramente le variabili a costanti arbitrarie.

Un unificatore $\mu$ è definito **Unificatore Più Generale (*Most General Unifier - MGU*)** se per ogni altro unificatore valido $\sigma$, esiste una sostituzione $\gamma$ tale che:
$$\sigma = \mu \circ \gamma$$
L'MGU calcola il vincolo minimo necessario per rendere i due termini sintatticamente coincidenti, preservando la massima generalità delle variabili.

**Teorema di Unicità di Robinson (1965):** Se due termini $s$ e $t$ sono unificabili, esiste un MGU idempotente ($\mu \circ \mu = \mu$) che è unico a meno di una banale ridenominazione biiettiva di variabili (*alphabetic variance*).

### 5.3 Algoritmo di Unificazione di Robinson (1965)
L'algoritmo classico introdotto da J. Alan Robinson nel 1965 adotta un approccio sintattico puramente ricorsivo basato sulla scansione stringa da sinistra verso destra.

#### 5.3.1 Principio Sintattico, Disagreement Set e Occur Check
Dati due termini $s$ e $t$, l'algoritmo opera come segue:
1. Inizializza la sostituzione cumulativa $\theta_0 = \emptyset$ e $k = 0$.
2. Se $s\theta_k = t\theta_k$, l'algoritmo termina restituendo l'MGU $\theta_k$.
3. Altrimenti, l'algoritmo scansiona simultaneamente i due termini da sinistra verso destra fino a individuare il primo carattere in cui differiscono. I sotto-termini che iniziano a partire da tale posizione costituiscono il **Disagreement Set (Insieme di Disaccordo)** $D_k = \{d_1, d_2\}$.
4. **Analisi del Disagreement Set:**
   - Se uno degli elementi è una variabile $X$ e l'altro è un termine $u$:
     - **Occur Check:** Verifica se la variabile $X$ compare all'interno del termine $u$ ($X \in \text{vars}(u)$). Se $X$ compare in $u$ e $X \neq u$, l'algoritmo termina con un **fallimento irrecuperabile**. L'Occur Check previene la creazione di strutture dati cicliche infinite (es. unificare $X$ con $f(X)$ genererebbe il termine infinito $f(f(f(\dots)))$).
     - Se l'Occur Check ha successo ($X \notin \text{vars}(u)$), definisce la nuova sostituzione $\sigma_{k+1} = \{X \mapsto u\}$, aggiorna la sostituzione complessiva:
       $$\theta_{k+1} = \theta_k \circ \sigma_{k+1}$$
       e reitera incrementando $k$.
   - Se nessuno dei due elementi è una variabile, oppure se sono due simboli di funzione/costanti differenti, l'unificazione **fallisce**.

#### 5.3.2 Dimostrazione della Complessità Esponenziale nel Caso Peggiore
L'algoritmo di Robinson presenta un grave tallone d'Achille teorico: la sua complessità temporale e spaziale nel caso peggiore è **esponenziale** rispetto alla dimensione sintattica dei termini:
$$\mathcal{O}(2^n)$$
Questo fenomeno degenerativo si verifica a causa della propagazione a cascata delle sostituzioni esplicite. Si consideri la celebre famiglia di termini patologici di Paterson e Wegman:
$$s_n = f(X_1, X_2, \dots, X_n)$$
$$t_n = f(g(X_0, X_0), g(X_1, X_1), \dots, g(X_{n-1}, X_{n-1}))$$
Ad ogni passo $i$, la variabile $X_i$ viene sostituita con un termine contenente due copie di $X_{i-1}$. La dimensione del termine cresce come $2^n$, richiedendo la duplicazione ripetuta di sotto-alberi identici in memoria e degradando drasticamente le prestazioni del sistema.

### 5.4 Algoritmo di Martelli & Montanari (1982)
Nel 1982, Alberto Martelli e Ugo Montanari rivoluzionarono la teoria dell'unificazione pubblicando su *ACM TOPLAS* l'articolo fondamentale *"An Efficient Implementation of MGU Algorithm"*.

#### 5.4.1 Riformulazione come Risoluzione di Sistemi di Equazioni
L'innovazione di Martelli e Montanari consiste nel riformulare l'unificazione non come una scansione sintattica ricorsiva di stringhe, bensì come un problema algebrico di **risoluzione di un sistema di equazioni multivariabili tra termini**.

Dati due termini $s$ e $t$ da unificare, l'algoritmo parte dall'equazione singola:
$$E_0 = \{s \doteq t\}$$
L'algoritmo applica in modo non deterministico un insieme di **quattro regole di trasformazione** che preservano l'insieme delle soluzioni, fino a raggiungere una forma risolta triangolare (**Solved Form**), da cui l'MGU può essere letto direttamente.

#### 5.4.2 Le Quattro Regole di Trasformazione
Dato il sistema corrente di equazioni $E$:
1. **Delete (Cancellazione delle equazioni identiche):**
   $$E \cup \{t \doteq t\} \quad \Longrightarrow \quad E$$
   Rimuove le identità banali che non apportano vincoli informativi.
2. **Decompose (Decomposizione di termini strutturati):**
   $$E \cup \{f(s_1, \dots, s_n) \doteq f(t_1, \dots, t_n)\} \quad \Longrightarrow \quad E \cup \{s_1 \doteq t_1, \dots, s_n \doteq t_n\}$$
   Se i simboli di funzione e le arità coincidono, l'equazione sui termini composti viene spezzata nelle equazioni tra i singoli argomenti omologhi. Se i funtori o le arità differiscono, il sistema abortisce con fallimento (*clash failure*).
3. **Swap o Orient (Normalizzazione simmetrica):**
   $$E \cup \{t \doteq X\} \quad \Longrightarrow \quad E \cup \{X \doteq t\} \quad \text{se } X \in \mathcal{V} \text{ e } t \notin \mathcal{V}$$
   Forza la variabile ad apparire sempre sul lato sinistro dell'equazione.
4. **Eliminate (Eliminazione ed istanziazione di variabile):**
   $$E \cup \{X \doteq t\} \quad \Longrightarrow \quad E[X \mapsto t] \cup \{X \doteq t\}$$
   se $X \in \mathcal{V}$, $X \notin \text{vars}(t)$ e $X$ compare in almeno un'altra equazione di $E$. La variabile $X$ viene sostituita globalmente con $t$ nel resto del sistema. Se invece $X \in \text{vars}(t)$ e $X \neq t$, l'algoritmo termina con fallimento (*occur-check failure*).

#### 5.4.3 Teorema di Terminazione e Complessità Polinomiale
Martelli e Montanari dimostrano formalmente che l'applicazione delle quattro regole termina sempre. Quando nessuna regola è ulteriormente applicabile, il sistema si trova in forma canonica risolta:
$$\{X_1 \doteq t_1, X_2 \doteq t_2, \dots, X_k \doteq t_k\}$$
dove le $X_i$ sono variabili distinte che non compaiono in alcun termine a destra. L'insieme delle sostituzioni $\{X_1 \mapsto t_1, \dots, X_k \mapsto t_k\}$ costituisce esattamente l'MGU cercato.

Impiegando una rappresentazione a grafo aciclico diretto (**DAG**) che condivide le sotto-espressioni invece di duplicarle, la complessità temporale di Martelli-Montanari scende a livello polinomiale:
$$\mathcal{O}(n^2) \quad \text{oppure} \quad \mathcal{O}(n \log n)$$
rappresentando un salto qualitativo rispetto alla complessità esponenziale di Robinson.

### 5.5 Algoritmo di Unificazione basato su Strutture Dati Union-Find (Tarjan 1975, Knight 1989)
Nonostante l'efficienza di Martelli-Montanari, l'algoritmo richiede ancora l'eliminazione esplicita delle variabili e la ri-etichettatura dei nodi del grafo. Per ottenere la massima efficienza teorica e implementativa richiesta dalle applicazioni real-time, la ricerca computazionale (Huet 1976, Paterson & Wegman 1978, Knight 1989) ha combinato la formulazione equazionale con la struttura dati per **Insiemi Disgiunti (*Disjoint-Set* o *Union-Find*)** analizzata da Robert Endre Tarjan (1975).

#### 5.5.1 Rappresentazione a Foresta di Insiemi Disgiunti
In questo approccio, i termini e le variabili non vengono mai ricopiati o modificati. L'intero dominio di variabili e termini viene modellato come una **foresta di alberi**, dove:
- Ciascun nodo rappresenta una variabile, una costante o un simbolo funzionale.
- Ciascun albero rappresenta una classe di equivalenza di termini che devono essere unificati.
- Ogni nodo possiede un puntatore diretto al proprio nodo genitore (`parent`).

#### 5.5.2 Operazioni Find con Path Compression e Union by Rank
Il processo inferenziale si articola su due sole operazioni algebriche:

1. **`Find(x)` con Compressione del Percorso (*Path Compression*):**
   Risale la catena dei puntatori `parent` a partire dal nodo $x$ fino a identificare la radice canonica della classe di equivalenza.
   *Path Compression:* Durante la risalita, tutti i nodi attraversati vengono ricollegati direttamente alla radice trovata. Nelle invocazioni future, l'accesso al rappresentante canonico avverrà in tempo $\mathcal{O}(1)$.

2. **`Union(x, y)` con Unione per Rango (*Union by Rank*):**
   Fonde le classi di equivalenza dei nodi $x$ e $y$. L'algoritmo calcola le rispettive radici $r_x = \text{Find}(x)$ e $r_y = \text{Find}(y)$.
   *Union by Rank:* L'albero di rango (profondità stimata) inferiore viene innestato sotto la radice dell'albero di rango superiore, evitando che l'albero degeneri in una lista lineare e mantenendo l'altezza complessiva rigorosamente logaritmica.

Quando due termini composti $f(s_1, \dots, s_n)$ e $f(t_1, \dots, t_n)$ vengono fusi, la loro compatibilità viene validata e i puntatori dei rispettivi argomenti $(s_i, t_i)$ vengono unificati ricorsivamente tramite `Union`, senza duplicare alcun atomo in memoria.

#### 5.5.3 Complessità Quasi-Lineare $O(n \cdot \alpha(n))$ e Vantaggi per il Tempo Reale
Tarjan ha dimostrato formalmente che una sequenza di $m$ operazioni di `Find` e `Union` su $n$ elementi eseguita con Path Compression e Union by Rank presenta una complessità temporale totale pari a:
$$\mathcal{O}(m \cdot \alpha(n))$$
dove $\alpha(n)$ rappresenta la **funzione inversa di Ackermann**.

Poiché la funzione di Ackermann $A(x, x)$ cresce con una rapidità astronomica (ad esempio, per valori pratici $n \le 10^{80}$, pari al numero stimato di atomi nell'universo osservabile, risulta $\alpha(n) \le 4$), il fattore $\alpha(n)$ è a tutti gli effetti pratici una costante strettamente minore o uguale a 4.

Di conseguenza, l'unificazione basata su Union-Find raggiunge una **complessità quasi-lineare $\mathcal{O}(n)$**:
- **Zero Duplicazione di Memoria:** Nessun termine viene mai copiato o riallocato nell'heap.
- **Backtracking Immediato:** Per annullare un'unificazione durante il backtracking SLD, è sufficiente memorizzare in uno stack (*trail*) le modifiche apportate ai puntatori `parent` e ripristinarle in tempo $\mathcal{O}(1)$.

### 5.6 Tavola Comparativa Sinottica degli Algoritmi di Unificazione

| Proprietà Teorica | Robinson (1965) | Martelli-Montanari (1982) | Paterson-Wegman (1978) | Union-Find (Tarjan/Knight) |
| :--- | :--- | :--- | :--- | :--- |
| **Paradigma** | Sintattico ricorsivo | Risoluzione di equazioni | Grafo Aciclico Diretto | Foreste di Insiemi Disgiunti |
| **Complessità Temporale (Caso Peggiore)** | $\mathcal{O}(2^n)$ (Esponenziale) | $\mathcal{O}(n^2)$ o $\mathcal{O}(n \log n)$ | $\mathcal{O}(n)$ (Strettamente Lineare) | $\mathcal{O}(n \cdot \alpha(n))$ (Quasi-Lineare) |
| **Complessità Spaziale** | $\mathcal{O}(2^n)$ (Duplicazione stringhe) | $\mathcal{O}(n)$ (Condivisione sotto-termini) | $\mathcal{O}(n)$ (Overhead topologico DAG) | $\mathcal{O}(n)$ (Puntatori `parent` compatti) |
| **Occur Check** | Ripetuto ad ogni binding | Controllato all'eliminazione | Integrato nel ciclo del DAG | Integrato sul rappresentante di classe |
| **Complessità Implementativa** | Bassa (immediata da scrivere) | Media | Altissima (costante elevata) | Bassa/Media (struttura snella) |
| **Idoneità a Sistemi Real-Time** | Totalmente inadatto | Discreta per basi ridotte | Scarsa (troppe strutture accessorie) | **Ottima (massima velocità e zero allocazioni)** |

---

## 6. Il Linguaggio AgentSpeak(L) e la Piattaforma JASON

### 6.1 Origine e Sintassi Formale di AgentSpeak(L) (Rao 1996)
Nel 1996, Anand S. Rao pubblicò il saggio seminale *"AgentSpeak(L): BDI Agents Speak Out in a Logical Computable Language"*, introducendo il linguaggio **AgentSpeak(L)** con il deliberato scopo di colmare la frattura esistente tra le complesse formalizzazioni logiche in $CTL^*$ e la pratica implementativa dell'ingegneria del software.

AgentSpeak(L) definisce una grammatica rigorosa ispirata alla programmazione logica di Horn, introducendo costrutti espliciti per la gestione di eventi reattivi e piani orientati agli obiettivi.

### 6.2 Componenti dello Stato Mentale: Credenze, Desideri, Intenzioni, Eventi
Lo stato cognitivo di un agente AgentSpeak in un dato istante temporale è formalizzato come una quadrupla:
$$\langle bs, ps, Es, Is \rangle$$
dove:
- $bs$ (**Belief Base**): Insieme dinamico di clausole logiche di Horn (fatti atomici e regole di inferenza) che descrivono ciò che l'agente sa di sé e dell'ambiente.
- $ps$ (**Plan Library**): Insieme statico di piani procedurali codificati dal progettista dell'agente.
- $Es$ (**Event Queue**): Coda ordinata di eventi scatenanti in attesa di elaborazione. Un evento descrive una discrepanza rilevata tra l'ambiente e lo stato mentale:
  - Aggiornamento di credenza: $+b$ (nuova credenza acquisita) o $-b$ (credenza revocata).
  - Adozione di obiettivo di realizzazione (*Achievement Goal*): $+!g$ (perseguire il goal $g$) o gestione del suo fallimento: $-!g$.
  - Interrogazione (*Test Goal*): $+?g$ (verificare sincronicamente se $g$ è vero).
- $Is$ (**Set of Intentions**): Insieme delle intenzioni correntemente attive. Ciascuna intenzione $i \in Is$ è modellata computazionalmente come uno **stack LIFO (*Last-In, First-Out*) di istanze di piani**. L'elemento in cima allo stack è il piano attualmente in fase di esecuzione; i piani sottostanti sono piani parzialmente eseguiti rimasti sospesi in attesa del completamento di un sotto-obiettivo generato dal piano in cima.

### 6.3 Anatomia di un Piano: Trigger, Contesto e Corpo
Un piano in AgentSpeak esprime una regola dichiarativa che associa una risposta operativa a un evento scatenante:
$$\text{trigger\_event} : \text{context} \leftarrow \text{body}.$$

Ciascun piano si compone rigorosamente di tre partizioni sintattiche:
1. **Trigger Event (Evento Attivatore):** Specifica la tipologia di evento a cui il piano è predisposto a rispondere (es. `+!muovi_a(X, Y)` o `+nemico_avvistato(E)`).
2. **Context (Contesto Logico o Guardia):** Una congiunzione di letterali logici separati dall'operatore `&` (e opzionalmente disgiunzioni `|` o negazioni `not`). Il contesto stabilisce le precondizioni epistemiche affinché il piano sia applicabile. Viene valutato mediante risoluzione SLD sulla Belief Base $bs$:
   $$\text{context} = L_1 \ \& \ L_2 \ \& \ \dots \ \& \ L_m$$
   Se la risoluzione ha successo, le variabili libere del contesto e del trigger vengono legate tramite la sostituzione unificatrice $\theta$.
3. **Body (Corpo del Piano):** Una sequenza ordinata di istruzioni operative separate da punto e virgola (`;`), che l'agente eseguirà linearmente. Gli elementi del corpo possono essere:
   - **Azioni Esterne (*Environment Actions*):** Comandi inviati all'ambiente fisico o virtuale (es. `spara(Arma)`, `naviga(Destinazione)`).
   - **Azioni Interne (*Internal Actions*):** Funzioni native di sistema identificate convenzionalmente da un prefisso a punto (es. `.print("Messaggio")`, `.send(Agente, tell, info)`).
   - **Aggiornamenti Mentali (*Mental Updates*):** Aggiunta o rimozione esplicita di credenze dalla Belief Base ($+b$, $-b$).
   - **Sotto-Obiettivi Sincroni (*Achievement Sub-Goals*):** Invocazione di un obiettivo subordinato (`!subgoal`), che sospende il piano corrente e attiva una nuova ricerca di piani.
   - **Obiettivi Concorrenti Asincroni (*Parallel Goals*):** Invocazione di un obiettivo su un'intenzione parallela disgiunta (`!!nuovo_goal`).

### 6.4 Semantica Operazionale Formale (SOS - Structural Operational Semantics)
La semantica del ciclo di ragionamento di AgentSpeak è stata formalizzata rigorosamente da Bordini, Hübner e Vieira (2007) impiegando il formalismo delle **Semantiche Operazionali Strutturali (SOS)** di Plotkin.

#### 6.4.1 La Configurazione Globale dell'Agente
La configurazione istantanea dell'agente è definita dalla tupla:
$$\langle ag, \mathcal{C}, \mathcal{M}, \mathcal{T} \rangle$$
dove:
- $ag = \langle bs, ps \rangle$ racchiude le componenti logiche statiche e le credenze dell'agente.
- $\mathcal{C} = \langle E, I, A \rangle$ rappresenta la **Circumstance (Circostanza)**:
  - $E$: Insieme degli eventi.
  - $I$: Insieme delle intenzioni.
  - $A$: Azione fisica correntemente deliberata per l'esecuzione esterna.
- $\mathcal{M} = \langle In, Out \rangle$ è la casella postale (messaggi in entrata e in uscita).
- $\mathcal{T} = \langle S_E, S_O, S_I \rangle$ rappresenta la terna delle **funzioni di selezione deterministiche**:
  - $S_E(E)$: Funzione che seleziona l'evento prioritario $e \in E$ da elaborare nel ciclo corrente.
  - $S_O(O)$: Funzione che seleziona un piano applicabile univoco dall'insieme delle opzioni applicabili $O$.
  - $S_I(I)$: Funzione che seleziona l'intenzione $i \in I$ a cui concedere il quanto di calcolo per l'esecuzione del prossimo passo d'azione.

#### 6.4.2 Regole di Transizione di Stato: SOS Transition Rules
Il ciclo di ragionamento avanza applicando un sistema formale di regole di inferenza della forma:
$$\frac{\text{Precondizioni}}{\langle ag, \mathcal{C}, \mathcal{M}, \mathcal{T} \rangle \longrightarrow \langle ag', \mathcal{C}', \mathcal{M}', \mathcal{T}' \rangle}$$

Le regole operative fondamentali comprendono:

1. **Regola di Percezione e Aggiornamento Credenze ($\text{Perceive}$):**
   $$\frac{\text{Percepts} = \text{getPercepts}() \quad \Delta b = \text{Percepts} \setminus bs \quad \Delta b^- = bs \setminus \text{Percepts}}{\langle \langle bs, ps \rangle, \langle E, I, A \rangle \dots \rangle \longrightarrow \langle \langle (bs \cup \Delta b) \setminus \Delta b^-, ps \rangle, \langle E \cup \{+b \mid b \in \Delta b\} \cup \{-b \mid b \in \Delta b^-\}, I, A \rangle \dots \rangle}$$
   Gli input sensoriali mutano $bs$ e iniettano gli eventi di credenza corrispondenti nella coda $E$.

2. **Regola di Selezione dell'Evento ($\text{SelEv}$):**
   Estrazione dell'evento mediante la funzione di selezione:
   $$e = S_E(E), \quad E' = E \setminus \{e\}$$

3. **Regola dei Piani Rilevanti ed Applicabili ($\text{RelPlans}$ e $\text{ApplPlans}$):**
   - L'insieme dei piani **rilevanti** identifica tutti i piani della libreria il cui trigger unifica sintatticamente con $e$:
     $$\text{Rel}(e, ps) = \{ (p, \theta) \mid p \in ps \land \theta = \text{mgu}(\text{trigger}(p), e) \}$$
   - L'insieme dei piani **applicabili** (le *Opzioni* $O$) filtra i piani rilevanti dimostrando il contesto mediante risoluzione SLD rispetto alla Belief Base corrente:
     $$\text{App}(e, bs) = \{ (p, \theta \circ \sigma) \mid (p, \theta) \in \text{Rel}(e, ps) \land \sigma \in \text{SLD\_Solve}(\text{context}(p)\theta, bs) \}$$

4. **Regola di Selezione dell'Opzione e Adozione dell'Intenzione ($\text{ExtInt}$ vs $\text{IntInt}$):**
   La funzione di selezione sceglie un piano applicabile: $(p^*, \gamma) = S_O(\text{App}(e, bs))$.
   - Se l'evento $e$ era un **evento esterno** (generato da percezione o da un messaggio), viene istanziata una nuova intenzione $i_{new} = [p^*\gamma]$ che viene aggiunta all'insieme delle intenzioni:
     $$I' = I \cup \{i_{new}\}$$
   - Se l'evento $e$ era un **evento interno** (sotto-obiettivo $+!g$ sollevato da un piano preesistente appartenente all'intenzione $i$), il piano $p^*\gamma$ viene inserito in cima allo stack dell'intenzione generatrice $i$:
     $$i' = \text{push}(p^*\gamma, i)$$

5. **Regola di Esecuzione del Passo d'Azione ($\text{ExecAct}$):**
   La funzione $S_I$ sceglie un'intenzione attiva $i = S_I(I)$. L'interprete analizza il primo elemento $h$ del corpo del piano posto in cima a $i$:
   - Se $h$ è un'azione fisica, viene impostata in $A$ e inviata all'ambiente esterno; il piano avanza al passo successivo.
   - Se $h$ è un'azione interna, viene eseguita localmente e le sostituzioni vengono propagate.
   - Se $h$ è un aggiornamento mentale $+b$ o $-b$, $bs$ viene aggiornata istantaneamente.
   - Se $h$ è un sotto-obiettivo $!g$, l'interprete genera un evento interno $+!g$ associato all'intenzione $i$ e sospende il frame corrente.
   - Se il piano in cima a $i$ ha esaurito tutte le istruzioni del corpo, viene effettuata un'operazione di `pop`: il frame viene deallocato dallo stack e l'intenzione sottostante riprende la propria esecuzione.

6. **Regola di Gestione del Fallimento ($\text{FailInt}$):**
   Qualora un'azione fisica fallisca o un sotto-obiettivo non trovi alcun piano applicabile (insieme $\text{App}(e, bs) = \emptyset$), il sistema intercetta il fallimento e genera l'evento di gestione fallimento corrispondente:
   $$-!g$$
   Se nella Plan Library è presente un piano con trigger `-!g` il cui contesto è valido, l'agente attiva il piano di recupero (*Recovery Plan*). In caso contrario, l'intera intenzione fallisce e viene abortita e rimossa da $I$.

### 6.5 L'Architettura Software della Piattaforma Jason (Bordini & Hübner 2007)
**Jason** è la piattaforma di riferimento accademica mondiale per lo sviluppo di sistemi ad agenti BDI in AgentSpeak(L). Sviluppata interamente in Java, implementa un'architettura software a componenti altamente modulare.

#### 6.5.1 Componenti Strutturali: `Ag`, `Circumstance`, `TransitionSystem`
- `jason.asSemantics.Agent` ($\mathit{Ag}$): Incapsula lo stato cognitivo dell'agente (Belief Base, Plan Library, funzioni di selezione).
- `jason.asSemantics.Circumstance` ($\mathcal{C}$): Gestisce le code operative e lo stato temporale di avanzamento ($E, I, A, M$). Jason introduce due insiemi specializzati:
  - $I_A$: Insieme delle intenzioni sospese in attesa del segnale di completamento di un'azione asincrona dall'ambiente.
  - $I_M$: Insieme delle intenzioni sospese in attesa della ricezione di un messaggio FIPA-ACL con un determinato `conversation-id`.
- `jason.asSemantics.TransitionSystem` ($TS$): Il motore esecutivo che esegue in un loop continuo le transizioni di stato SOS descritte nel paragrafo precedente.

#### 6.5.2 Tracciamento Epistemico delle Fonti di Conoscenza tramite Annotazioni
Una delle estensioni più potenti introdotte da Jason rispetto ad AgentSpeak originale è il supporto alle **Annotazioni Logiche**. Ogni credenza all'interno della Belief Base può essere arricchita con una lista di termini racchiusi tra parentesi quadre:
$$\text{predicato}(\text{arg}_1, \dots, \text{arg}_n)[\text{annot}_1, \dots, \text{annot}_k]$$

Jason sfrutta le annotazioni per implementare il **tracciamento epistemico della sorgente di verità**:
- Quando una credenza viene dedotta da sensori fisici, il runtime le assegna automaticamente l'annotazione: `[source(percept)]`.
- Quando viene appresa da un messaggio inviato da un altro agente `ag1`, viene annotata come: `[source(ag1)]`.
- Quando viene inserita dall'agente stesso come aggiornamento mentale, viene annotata come: `[source(self)]`.
Ciò consente all'agente di implementare politiche di fiducia, sicurezza epistemica e validazione logica all'interno dei contesti dei piani (es. accettare un piano solo se la credenza proviene da una fonte autorevole o da un'osservazione sensoriale diretta).

#### 6.5.3 Layer di Astrazione Ambientale: `AgArch` ed `Environment`
Per disaccoppiare la deliberazione astratta dal mondo fisico, Jason introduce due classi ponte:
- `jason.architecture.AgArch`: L'architettura dell'agente. Intercetta le chiamate di I/O dell'interprete e fornisce l'infrastruttura di comunicazione per la spedizione e ricezione fisica dei messaggi FIPA-ACL.
- `jason.environment.Environment`: Classe base astratta che modella l'ambiente. Fornisce i metodi con cui gli agenti interrogano lo stato del mondo (`getPercepts`) e attuano modifiche (`executeAction`).

---

## 7. Stato dell'Arte delle Tecniche Decisionali nei Videogiochi (Related Work)

### 7.1 Vincoli Computazionali Real-Time del Game Loop (Frame Budget a 60/120 FPS)
Nel settore dei videogiochi e delle simulazioni virtuali interattive, il software è governato dal ciclo continuo del **Game Loop**. Per garantire un'esperienza fluida e prevenire fenomeni di chinetosi (*motion sickness*), il motore grafico deve mantenere una frequenza di aggiornamento costante e non negoziabile:
- **60 FPS:** L'intero frame budget temporale è pari a **16.6 millisecondi**.
- **120 FPS (Realtà Virtuale e Monitor Gaming):** Il frame budget scende a **8.3 millisecondi**.

All'interno di questo stretto margine temporale, la CPU deve eseguire sequenzialmente o in parallelo:
1. Elaborazione degli input dell'utente.
2. Simulazione del motore fisico (rilevamento collisioni, corpi rigidi, cinematiche inverse).
3. Elaborazione della logica di gioco e del motore audio.
4. Invio dei comandi di rendering alla GPU (*draw calls* e gestione scene graph).
5. **Intelligenza Artificiale degli NPC.**

In termini industriali reali, la quota di tempo CPU allocata all'intero sottosistema di intelligenza artificiale per decine o centinaia di NPC oscilla tra **1.0 e 3.0 millisecondi per frame**.

Qualsiasi algoritmo che introduca picchi non deterministici di computazione (*hitch*) o pause impreviste provoca la caduta del framerate (*frame drop*), compromettendo irreversibilmente la qualità del titolo. Per soddisfare questi vincoli estremi, l'industria del videogioco ha storicamente adottato una serie di modelli decisionali.

### 7.2 Macchine a Stati Finiti (FSM) e Macchine a Stati Gerarchiche (HFSM)
Le **Macchine a Stati Finiti (*Finite State Machines - FSM*)** (Millington 2019) costituiscono il modello più longevo dell'industria videoludica.

Formalmente, una FSM è definita come una quintupla $\langle S, \Sigma, \delta, s_0, F \rangle$:
- L'NPC risiede in un singolo stato attivo $s \in S$ (es. `Pattuglia`, `Insegui`, `Attacca`).
- Al verificarsi di un evento percettivo o condizione $\sigma \in \Sigma$, la funzione di transizione $\delta: S \times \Sigma \to S$ sposta atomicamente l'agente verso un nuovo stato.

Le **Hierarchical FSM (HFSM)** mitigano la ridondanza raggruppando gli stati affini in macro-stati (es. `Combattimento` contiene i sotto-stati `Mischia`, `Distanza`, `CercaRiparo`).

**Analisi Critica:**
- **Vantaggi:** Costo computazionale infinitesimale: le transizioni si riducono a controlli booleani in tempo $\mathcal{O}(1)$. Footprint di memoria irrisorio (una singola variabile intera o puntatore).
- **Limiti Strutturali (*State Explosion Problem*):** Il numero di archi di transizione cresce quadraticamente rispetto al numero di stati: $\mathcal{O}(|S|^2)$. L'automa degenera rapidamente in un grafo ingovernabile di transizioni intrecciate (*spaghetti code*). Le FSM sono totalmente prive di inferenza simbolica, credenze parziali o capacità di pianificazione a lungo termine: la reazione è puramente meccanica e statica.

### 7.3 Behavior Trees (BT - Colledanchise & Ögren 2018)
Introdotti originariamente da Damian Isla per l'IA di *Halo 2* (2004) e formalizzati matematicamente da Michele Colledanchise e Petter Ögren (2018), i **Behavior Trees (BT)** sono diventati lo standard industriale dominante per i motori commerciali come Unreal Engine e Unity.

#### 7.3.1 Flusso di Controllo basato sul Tick e Stati di Esecuzione
Un Behavior Tree è un grafo aciclico diretto strutturato ad albero gerarchico. L'esecuzione è governata da un segnale discreto periodico, denominato **Tick**, propagato dalla radice verso i rami foglia ad ogni frame.

Ogni nodo attraversato restituisce al proprio padre uno stato di ritorno appartenente all'insieme discreto:
$$\mathcal{S} = \{ \text{SUCCESS}, \text{FAILURE}, \text{RUNNING} \}$$
Lo stato `RUNNING` riveste un'importanza fondamentale: indica che l'azione richiede tempo per essere completata (es. raggiungere un waypoint di navigazione), permettendo all'albero di sospendere l'elaborazione e riprenderla esattamente dallo stesso punto nel frame successivo.

#### 7.3.2 Nodi Compositi, Decoratori e Nodi Foglia
I nodi si suddividono formalmente in tre categorie:
1. **Nodi di Controllo Compositi (*Composite Nodes*):**
   - **Selector o Fallback ($\boldsymbol{?}$):** Esegue i propri figli in ordine da sinistra a destra. Restituisce `SUCCESS` non appena incontra il primo figlio che completa con esito positivo. Se un figlio restituisce `RUNNING`, restituisce `RUNNING`. Restituisce `FAILURE` se e solo se **tutti** i figli falliscono. Modella la scelta tra opzioni alternative a priorità decrescente.
   - **Sequence ($\boldsymbol{\rightarrow}$):** Esegue i propri figli sequenzialmente da sinistra a destra. Se un figlio restituisce `FAILURE`, interrompe la sequenza e restituisce `FAILURE`. Se un figlio è in `RUNNING`, restituisce `RUNNING`. Restituisce `SUCCESS` solo se **tutti** i figli hanno successo. Modella un piano a passi sequenziali.
   - **Parallel ($\boldsymbol{\rightrightarrows}$):** Esegue tutti i figli simultaneamente inviando il tick a cascata e combinando i risultati secondo una policy (es. successo se almeno uno o tutti completano).
2. **Nodi Decoratori (*Decorator Nodes*):** Possiedono un unico figlio e ne alterano il comportamento logico (es. *Inverter* scambia successo e fallimento, *Repeater* ripete l'esecuzione, *Cooldown* limita la frequenza del tick).
3. **Nodi Foglia (*Execution Nodes*):**
   - **Action:** Esegue un'operazione concreta nel mondo di gioco (restituisce `RUNNING`, `SUCCESS`, o `FAILURE`).
   - **Condition:** Valuta un predicato booleano sullo stato del mondo in tempo $\mathcal{O}(1)$ (restituisce istantaneamente `SUCCESS` o `FAILURE`).

#### 7.3.3 Pregi, Difetti e Fenomeno del *Tree Bloat*
- **Vantaggi:** Elevata modularità: i sotto-alberi possono essere testati e riutilizzati in modo indipendente. Ottima leggibilità visiva nei tool di authoring dei game engine. Integrazione deterministica nel frame loop.
- **Limiti Strutturali:**
  - *Assenza di Ragionamento Simbolico:* I Behavior Tree valutano variabili piatte condivise all'interno di una tabella hash globale denominata **Blackboard**. Non supportano unificazione di termini, variabili logiche libere o deduzione ricorsiva.
  - *Tree Bloat:* Per gestire comportamenti reattivi complessi e condizioni di annullamento dinamiche, l'albero deve essere imbottito di decoratori ridondanti e precondizioni duplicate su ogni ramo, rendendo la struttura visiva ipertrofica, complessa da mantenere e computazionalmente onerosa per via del continuo re-ticking di nodi attivi.

### 7.4 Goal-Oriented Action Planning (GOAP - Orkin 2004)
Sviluppato da Jeff Orkin per l'innovativa IA degli avversari nel titolo *F.E.A.R.* (2004), il **Goal-Oriented Action Planning (GOAP)** ha segnato il passaggio dalla programmazione procedurale alla pianificazione automatica nel videogioco.

#### 7.4.1 Formalismo STRIPS e Ricerca Euristica Regressiva con A*
GOAP deriva dai formalismi classici della pianificazione automatica dell'Intelligenza Artificiale, nello specifico dal sistema **STRIPS** (Fikes & Nilsson 1971):
- Lo stato del mondo è modellato come un vettore di proprietà proposizionali booleane (es. `arma_carica = true`, `nemico_visibile = true`).
- L'NPC non possiede sequenze fisse di azioni, bensì un **catalogo di azioni atomiche**. Ciascuna azione $A_i$ è formalmente descritta da:
  - **Preconditions ($Pre(A_i)$):** Insieme di condizioni di stato che devono valere affinché l'azione possa essere intrapresa.
  - **Effects ($Eff(A_i)$):** Modifiche applicate allo stato del mondo al termine dell'azione.
  - **Cost ($Cost(A_i)$):** Valore numerico che misura la difficoltà o il costo energetico dell'azione.
- Quando l'agente attiva un obiettivo prioritario (*Goal*, definito come un sottoinsieme desiderato di variabili di stato, es. `nemico_morto = true`), GOAP formula il piano a runtime invocando l'algoritmo di ricerca euristica **A\***.
- L'algoritmo opera solitamente in modo regressivo (**Backward Search**): parte dallo stato obiettivo desiderato e risale a ritroso cercando le azioni i cui effetti soddisfano le precondizioni richieste, fino a congiungersi con lo stato del mondo attuale, generando la sequenza a costo complessivo minimo.

#### 7.4.2 Limiti dello Stato Proposizionale Piatto e Costo della Ricerca
- **Vantaggi:** Altissima adattabilità e comportamenti emergenti. L'agente compone sequenze di azioni inedite non esplicitamente codificate dal programmatore per risolvere problemi ambientali imprevisti.
- **Limiti:**
  - *Costo Computazionale Esponenziale di A\*:* La ricerca nello spazio degli stati presenta una complessità temporale elevata: $\mathcal{O}(b^d)$ dove $b$ è il branching factor delle azioni e $d$ la profondità del piano. In presenza di scenari con decine di NPC simultanei, il ricalcolo dei piani sfora inevitabilmente il frame budget di 16.6 ms, costringendo gli sviluppatori a ricorrere a time-slicing asincrono e a limitare drasticamente il numero di pianificatori attivi.
  - *Stato Proposizionale Piatto:* GOAP è storicamente confinato alla logica proposizionale pura (vettori di bit). Non supporta la logica del primo ordine, il passaggio di argomenti generici unificati o l'inferenza deduttiva su basi di regole.

### 7.5 Hierarchical Task Networks (HTN - Millington & Funge 2019)
Le **Hierarchical Task Networks (HTN)** (Millington 2019) rappresentano l'evoluzione della pianificazione impiegata nelle grandi produzioni videoludiche tripla A (es. *Killzone*, *Transformers*, *Horizon Zero Dawn*).

#### 7.5.1 Decomposizione Top-Down di Compiti Composti in Compiti Primitivi
A differenza di GOAP, che pianifica collegando azioni atomiche da zero, l'approccio HTN adotta una decomposizione gerarchica guidata dal dominio:
- **Primitive Tasks:** Azioni atomiche direttamente eseguibili nel mondo di gioco.
- **Compound Tasks:** Obiettivi concettuali complessi ad alto livello (es. `PattugliaSettore`, `AssaltaPosizione`).
- **Methods:** Metodi predefiniti che specificano come decomporre un determinato Compound Task in una sequenza di sotto-task più semplici. Ciascun metodo possiede precondizioni di validità rispetto allo stato corrente.

Il pianificatore HTN parte da un compito radice e lo decompone ricorsivamente dall'alto verso il basso (*top-down*). Se le precondizioni di un metodo falliscono, l'algoritmo esegue il backtracking e seleziona un metodo alternativo, fino a produrre una lista completamente risolta di sole Primitive Tasks.

#### 7.5.2 Controllo Autoriale vs Rigidità Euristica
- **Vantaggi:** Ricerca immensamente più rapida ed efficiente rispetto a GOAP, poiché la gerarchia dei metodi pota a priori gran parte dello spazio di ricerca. Garantisce che i piani generati rispettino i vincoli stilistici e di gameplay desiderati dai game designer.
- **Limiti:** Estrema rigidità: la totalità dei metodi di decomposizione deve essere concepita ed esplicitata a mano in fase di progettazione. Se l'NPC si trova in una combinazione di stati non prevista dai metodi dell'autore, la decomposizione fallisce totalmente. Inoltre, opera su strutture dati imperative prive di inferenza logica simbolica.

### 7.6 Sistemi Decisionali basati su Utilità (Utility AI)
I sistemi di **Utility AI** modellano il processo di selezione comportamentale ispirandosi alla teoria economica dell'utilità attesa (Von Neumann & Morgenstern 1944).

#### 7.6.1 Teoria Economica dell'Utilità e Curve di Risposta Normalizzate
Invece di adottare regole binarie rigide vero/falso, ogni potenziale azione o comportamento viene valutato mediante una funzione matematica che assegna un punteggio numerico di utilità normalizzato:
$$U(a) \in [0.0, 1.0]$$

Il calcolo dell'utilità combina una molteplicità di fattori ambientali e interni opportunamente ponderati, trasformati attraverso **curve di risposta (*Response Curves*)**:
- Curve lineari: $U = m \cdot x + c$.
- Curve polinomiali/quadratiche: $U = x^k$.
- Curve sigmoidi/logistiche: $U = \frac{1}{1 + e^{-k(x - x_0)}}$, ideali per modellare risposte fisiologiche o comportamentali (es. panico, aggressività all'avvicinarsi di una minaccia).

Ad ogni ciclo decisionale, l'agente valuta le funzioni di utilità di tutte le azioni candidate e seleziona l'azione con il punteggio massimo:
$$a^* = \arg\max_{a} U(a)$$

#### 7.6.2 Comportamenti Organici vs la "Maledizione della Taratura" (*Tuning Curse*)
- **Vantaggi:** Produce comportamenti estremamente fluidi, sfumati e organici. Elimina le transizioni a scatto e l'artificiosità tipica di FSM e Behavior Trees. Consente un bilanciamento trasparente tra bisogni concorrenti (es. curarsi vs contrattaccare).
- **Limiti:**
  - *La Maledizione della Taratura (*Tuning Curse*):* All'aumentare delle azioni e dei parametri da ponderare, tarare e bilanciare i coefficienti numerici delle curve di risposta diventa un incubo algebrico. Piccole variazioni in un peso numerico possono provocare anomalie comportamentali incontrollabili e difficili da diagnosticare.
  - *Assenza di Memoria Dichiarativa e Pianificazione:* L'Utility AI è un decisore puramente istantaneo atomico; non possiede una rappresentazione strutturata di piani estesi nel tempo o di relazioni causali mezzi-fini.

### 7.7 Tavola Sinottica Comparativa Multi-Dimensionale delle Tecniche di Game AI

| Dimensione di Confronto | FSM / HFSM | Behavior Trees (BT) | GOAP | HTN | Utility AI | BDI (AgentSpeak) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Modello Cognitivo** | Automa a stati | Grafo di tick | Pianificazione ad azioni | Decomposizione compiti | Funzioni di valore numerico | **Razionalità Pratica (Bratman)** |
| **Espressività Logica** | Nulla | Bassa (booleana su blackboard) | Media (proposizionale a bit) | Media (tabelle imperative) | Nulla (algebrica) | **Massima (Logica 1° Ordine / Horn)** |
| **Unificazione Simbolica** | Assente | Assente | Assente | Assente | Assente | **Presente (MGU / Union-Find)** |
| **Pianificazione Mezzi-Fini** | Assente | Limitata a rami Sequence | Presente (A* su STRIPS) | Presente (Metodi top-down) | Assente | **Nativa (Gerarchia Sub-Goals)** |
| **Reattività nel Frame** | Massima $\mathcal{O}(1)$ | Ottima (Tick discreto) | Bassa (costo ricerca A*) | Buona | Ottima | **Alta (guidato da eventi e budget)** |
| **Manutenibilità su Complessità** | Pessima (State Explosion) | Media (Rischio Tree Bloat) | Buona (Azioni disaccoppiate) | Discreta (Rigidità metodi) | Bassa (Tuning Curse) | **Ottima (Piani modulari dichiarativi)** |
| **Supporto Nativo Multi-Agente** | Assente | Assente | Assente | Assente | Assente | **Nativo (Atti FIPA-ACL standard)** |
| **Spiegabilità (*Explainability*)**| Bassa | Media | Buona | Buona | Pessima (Scatola nera matematica)| **Massima (Dimostrazione SLD formale)** |

---

## 8. Stato dell'Arte sull'Integrazione di Sistemi BDI in Ambienti Virtuali e Game Engine

### 8.1 Piattaforme BDI Dichiarative Accademiche (Jadex, 2APL, GOAL)
La comunità scientifica internazionale dei Sistemi Multi-Agente ha prodotto nel corso degli anni una prestigiosa serie di piattaforme dichiarative BDI:
- **Jadex (Braubach et al. 2004):** Integra il modello BDI con l'ingegneria del software ad oggetti, implementando gli agenti come componenti attivi in ambiente Java e consentendo la specifica di credenze e piani sia mediante descrittori XML che annotazioni Java native.
- **2APL (*A Practical Agent Programming Language*, Dastani 2008):** Unifica costrutti dichiarativi e programmazione imperativa, offrendo un supporto teorico rigoroso alla riparazione automatica dei piani falliti (*Plan Repair*) e alla gestione formale degli obiettivi non realizzati.
- **GOAL (*Goal-Oriented Agent Language*, Hindriks 2009):** Piattaforma concettuale focalizzata sull'impegno cieco su obiettivi dichiarativi, fornendo verifiche formali di correttezza tramite *Model Checking*.

Tutte queste piattaforme condividono un denominatore comune: sono concepite per la ricerca accademica e dipendono strettamente dall'ecosistema della **Java Virtual Machine (JVM)**.

### 8.2 Integrazioni basate su Bridge IPC, Socket di Rete e Middleware (EIS, CArtAgO)
La motivazione di combinare la ricchezza visiva e fisica dei moderni motori grafici (Unity, Unreal Engine) con l'espressività dichiarativa del BDI ha originato molteplici progetti accademici negli ultimi quindici anni.

L'approccio di gran lunga dominante nella letteratura scientifica consiste nell'adottare un'**Architettura Disaccoppiata basata su Bridge IPC**:
- Il motore grafico (sviluppato in C++ o C\#) viene eseguito come processo indipendente.
- Il motore di ragionamento dell'agente (es. Jason o 2APL su JVM) viene eseguito in un processo Java separato.
- I due mondi comunicano attraverso un canale di comunicazione inter-processo (**IPC**): socket TCP/UDP loopback, WebSockets o middleware standardizzati come l'**Environment Interface Standard (EIS)** (Behrens et al. 2011) o l'infrastruttura **CArtAgO** (*Common Artifact Infrastructure for Agent Open Environments*, Ricci et al. 2009).

#### 8.2.1 I Colli di Bottiglia: Latenza I/O, Serializzazione e Garbage Collection
Nonostante l'eleganza teorica del disaccoppiamento, la letteratura ha ampiamente documentato il fallimento di questo approccio nel soddisfare i requisiti del tempo reale per l'industria videoludica:
1. **Latenza di Serializzazione e Rete:** Ad ogni ciclo di percezione, le coordinate fisiche e i dati di gioco devono essere estratti dal motore, serializzati in stringhe formattate (spesso in formato JSON o XML), instradati nello stack di rete del sistema operativo tramite socket e infine parsati dalla JVM. Il medesimo tragitto inverso avviene per i comandi di azione. Questo passaggio introduce un ritardo (*overhead*) quantificabile in diversi millisecondi per messaggio, rendendo insostenibile la presenza di più di una manciata di agenti simultanei.
2. **Pause non deterministiche del Garbage Collector (GC Pauses):** La JVM gestisce la deallocazione di memoria tramite Garbage Collection automatica. Durante le fasi di pulizia profonda (*Stop-The-World*), la JVM congela indiscriminatamente tutti i thread di esecuzione dell'agente. Nella simulazione grafica a 60 FPS, questo provoca blocchi evidenti, desincronizzazioni fisiche e perdita di frame (*hitching*).

#### 8.2.2 Desincronizzazione rispetto al Tick del Frame Rate
Nel modello a socket, il loop di ragionamento BDI gira in asincronia temporale rispetto al ciclo di rendering del motore grafico. Ne consegue che un agente può prendere una decisione basandosi su percezioni vecchie di diversi frame, ordinando azioni che collidono con uno stato del mondo già radicalmente mutato nel game engine.

### 8.3 Integrazioni basate su Java Native Interface (JNI)
Per eliminare la latenza di rete dei socket TCP, alcuni autori hanno sperimentato l'incorporamento (*embedding*) del runtime Java direttamente nel processo nativo del motore di gioco attraverso la **Java Native Interface (JNI)**.

Tuttavia, l'approccio JNI introduce colli di bottiglia computazionali altrettanto severi:
- Ogni attraversamento della frontiera JNI (da C++ a Java e viceversa) richiede il marshaling e la conversione dei tipi di dato nativi in oggetti Java, con un consumo notevole di cicli CPU.
- Non risolve in alcun modo il problema del Garbage Collector della JVM, che continua a causare pause improvvise all'interno del processo del gioco.
- Rende pressoché impossibile l'esportazione multipiattaforma del gioco su piattaforme con vincoli architetturali severi, come console da salotto (PlayStation, Xbox, Nintendo Switch) o dispositivi mobili (iOS, Android).

### 8.4 Framework BDI Nativi in C++ e Robotici (LightBDI, ROS-BDI, BDI4ROS)
Di fronte ai limiti della JVM, la ricerca nel settore della robotica autonoma in tempo reale ha sviluppato framework BDI nativi codificati direttamente in C++ (es. *LightBDI*, *ROS-BDI*, *BDI4ROS* per il Robot Operating System).

Tuttavia, questi strumenti presentano significative limitazioni concettuali:
- **Assenza di Compilazione AOT e Sintassi Imperativa:** Non offrono un transpiler o un parser per linguaggi dichiarativi ad alto livello come AgentSpeak. Lo sviluppatore è costretto a codificare credenze, piani e contesti direttamente in C++ in maniera manuale e imperativa, mediante classi derivate, puntatori a funzione, espressioni lambda e tabelle hash. Ciò distrugge l'astrazione e la leggibilità tipiche della programmazione orientata agli agenti.
- **Interpretazione Inefficiente a Runtime:** L'unificazione logica nei framework C++ esistenti viene effettuata interpretando grafi e strutture polimorfiche dinamiche a runtime con ricerca lineare o tabelle associative, risultando notevolmente meno performante rispetto a costrutti fortemente tipizzati e ottimizzati in fase di compilazione.
- **Assenza di Astrazione per Game Engine:** Essendo pensati prevalentemente per l'ecosistema ROS o per la robotica industriale, questi framework mancano di legami architetturali con i loop grafici e con i sistemi di nodi gerarchici dei moderni Game Engine (quali Godot, Unreal Engine o Unity).

### 8.5 Compilazione Ahead-Of-Time (AOT) per Linguaggi Logici e per Agenti
La compilazione anticipata (*Ahead-Of-Time - AOT*) per la programmazione logica affonda le proprie origini nello sviluppo della **Warren Abstract Machine (WAM)** (Warren 1983) per Prolog e nei tentativi storici di tradurre clausole logiche in codice C standard ottimizzato (ad esempio con strumenti quali *wam2c*).

Nell'ambito dei sistemi ad agenti, il linguaggio **Astra** (Collier 2015) ha introdotto la traduzione da un linguaggio per agenti verso un linguaggio general-purpose (Java), ma rimanendo ancora vincolato all'ecosistema JVM. Tentativi embrionali di portare AgentSpeak su microcontrollori e sistemi embedded (es. derivati C-BDI) hanno dimostrato la fattibilità teorica della conversione in C/C++, ma limitandosi a sottoinsiemi minimi del linguaggio, rinunciando spesso all'unificazione completa dei termini o appoggiandosi a strutture di allocazione dinamica frammentata inadatta al calcolo a 60 FPS costanti.

### 8.6 Posizionamento Scientifico della Tesi nel Panorama della Letteratura
Il lavoro teorico e architetturale sviluppato in questa tesi magistrale (**VESNAPRO C++**) si posiziona come il punto di convergenza ideale tra due mondi finora considerati incompatibili:
1. Da un lato, **conserva l'interezza dell'espressività dichiarativa** e il rigore formale del modello BDI originario di Bratman, Rao & Georgeff e del linguaggio AgentSpeak(L) standardizzato da Jason (con annotazioni epistemiche, piani orientati agli eventi e comunicazione FIPA-ACL).
2. Dall'altro, **elimina radicalmente ogni traccia di virtual machine esterne, garbage collection o canali IPC**, fondando l'esecuzione su:
   - Compilazione Ahead-Of-Time che trasforma la logica dichiarativa in classi C++ native strongly-typed.
   - Algoritmi di unificazione quasi-lineare basati su Union-Find con Path Compression $O(n \cdot \alpha(n))$.
   - Integrazione deterministica all'interno dello stesso spazio di memoria del Game Engine a 60 FPS.

---

## 9. Catalogo Analitico e Critico della Letteratura Scientifica di Riferimento

### 9.1 I 24 Paper Scientifici e Libri Fondamentali della Tesi

Di seguito viene fornita la rassegna enciclopedica e l'analisi critica di ciascun documento scientifico citato e presente nel patrimonio documentale della tesi:

#### 1. Bratman, Michael E. (1987) – *Intention, Plans, and Practical Reasoning*
- **Sede Editoriale:** Harvard University Press, Cambridge, MA.
- **Contributo Teorico Fondamentale:** L'opera filosofica genitrice dell'intero paradigma BDI. Introduce la distinzione tra desideri e intenzioni, formalizza i concetti di *commitment*, piani parziali, *screen of admissibility*, *means-end reasoning* e *non-reconsideration by default*.
- **Rilevanza per la Tesi:** Costituisce la giustificazione concettuale per limitare lo spazio di calcolo degli agenti nei videogiochi senza compromettere la razionalità delle scelte.

#### 2. Rao, Anand S. & Georgeff, Michael P. (1991) – *Modeling Rational Agents within a BDI-Architecture*
- **Sede Editoriale:** Proceedings of the 2nd International Conference on Principles of Knowledge Representation and Reasoning (KR'91).
- **Contributo Teorico Fondamentale:** Prima formalizzazione matematica del BDI mediante logica modale temporale $CTL^*$. Introduce le relazioni di accessibilità $\mathcal{R}_B, \mathcal{R}_D, \mathcal{R}_I$, gli assiomi di consistenza e il realismo forte.
- **Rilevanza per la Tesi:** Fornisce la semantica formale di riferimento per la validazione della correttezza delle credenze e intenzioni.

#### 3. Rao, Anand S. & Georgeff, Michael P. (1995) – *BDI Agents: From Theory to Practice*
- **Sede Editoriale:** Technical Note 56, Australian Artificial Intelligence Institute (AAII).
- **Contributo Teorico Fondamentale:** Formula la transizione dalla teoria modale $CTL^*$ all'architettura astratta eseguibile dell'agente. Mappa credenze su database, desideri su code di eventi e intenzioni su stack di piani, delineando il canonico BDI Reasoning Cycle.
- **Rilevanza per la Tesi:** Rappresenta il blueprint architetturale su cui è modellato il motore di esecuzione nativo in C++.

#### 4. Rao, Anand S. (1996) – *AgentSpeak(L): BDI Agents Speak Out in a Logical Computable Language*
- **Sede Editoriale:** Agents Breaking Away, LNAI 1038, Springer.
- **Contributo Teorico Fondamentale:** Invenzione del linguaggio di programmazione AgentSpeak(L). Definisce la sintassi dichiarativa `trigger : context <- body` e la semantica operazionale per l'esecuzione di piani basati sulla logica di Horn.
- **Rilevanza per la Tesi:** È la specifica grammaticale e formale che costituisce il linguaggio sorgente del transpiler.

#### 5. Bordini, Rafael H., Hübner, Jomi F. & Wooldridge, Michael (2007) – *Programming Multi-Agent Systems in AgentSpeak using Jason*
- **Sede Editoriale:** John Wiley & Sons.
- **Contributo Teorico Fondamentale:** Il testo sacro della piattaforma Jason. Formalizza la semantica SOS di AgentSpeak esteso, il tracciamento delle credenze con annotazioni epistemiche (`[source(...)]`), la gestione degli atti FIPA-ACL e l'interazione con ambienti complessi.
- **Rilevanza per la Tesi:** Punto di riferimento assoluto di conformità funzionale: tutte le funzionalità del transpiler C++ mirano a preservare la semantica descritta in questo volume, eliminando la JVM.

#### 6. Robinson, John Alan (1965) – *A Machine-Oriented Logic Based on the Resolution Principle*
- **Sede Editoriale:** Journal of the ACM (JACM), 12(1):23–41.
- **Contributo Teorico Fondamentale:** Introduzione storica del Principio di Risoluzione e del primo algoritmo formale di Unificazione (MGU) per la logica del primo ordine, con formulazione dell'Occur Check.
- **Rilevanza per la Tesi:** Fornisce il punto di partenza teorico per l'inferenza e il pattern matching dei piani.

#### 7. Martelli, Alberto & Montanari, Ugo (1982) – *An Efficient Implementation of Unification Algorithm*
- **Sede Editoriale:** ACM Transactions on Programming Languages and Systems (TOPLAS), 4(2):258–282.
- **Contributo Teorico Fondamentale:** Riformulazione dell'unificazione come risoluzione di sistemi di equazioni mediante regole di riscrittura (Delete, Decompose, Swap, Eliminate). Dimostrazione del passaggio dalla complessità esponenziale a polinomiale $\mathcal{O}(n^2)$.
- **Rilevanza per la Tesi:** Basi algoritmiche per l'ottimizzazione del pattern matching delle variabili di contesto nei piani BDI.

#### 8. Tarjan, Robert Endre (1975) – *Efficiency of a Good But Not Linear Set Union Algorithm*
- **Sede Editoriale:** Journal of the ACM (JACM), 22(2):215–225.
- **Contributo Teorico Fondamentale:** Analisi rigorosa della struttura dati Disjoint-Set (Union-Find) con Path Compression e Union by Rank. Dimostrazione della complessità quasi-lineare $\mathcal{O}(m \cdot \alpha(n))$ mediante la funzione inversa di Ackermann.
- **Rilevanza per la Tesi:** Costituisce il pilastro algoritmico del modulo di unificazione ad alte prestazioni adottato nel motore nativo C++.

#### 9. van Emden, Maarten H. & Kowalski, Robert A. (1976) – *The Semantics of Predicate Logic as a Programming Language*
- **Sede Editoriale:** Journal of the ACM (JACM), 23(4):733–742.
- **Contributo Teorico Fondamentale:** Fondazione teorica della programmazione logica. Dimostrazione che la semantica dei modelli minimi di Herbrand e la risoluzione SLD su clausole di Horn sono corrette e complete.
- **Rilevanza per la Tesi:** Fondamento teorico per la risoluzione dei contesti dei piani e delle regole nella base di credenze.

#### 10. Kowalski, Robert A. (1979) – *Algorithm = Logic + Control*
- **Sede Editoriale:** Communications of the ACM, 22(7):424–436.
- **Contributo Teorico Fondamentale:** Sancisce la separazione concettuale tra la componente logica dichiarativa (cosa il problema richiede) e la componente di controllo algoritmico (come l'esecutore persegue la soluzione).
- **Rilevanza per la Tesi:** Ispira la divisione tra il codice dichiarativo AgentSpeak scritto dal game designer e il controllo esecutivo efficiente implementato nel motore nativo C++.

#### 11. Colledanchise, Michele & Ögren, Petter (2018) – *Behavior Trees in Robotics and AI: An Introduction*
- **Sede Editoriale:** CRC Press, Taylor & Francis Group.
- **Contributo Teorico Fondamentale:** Formalizzazione matematica completa dei Behavior Trees (BT), compositi (Sequence, Fallback, Parallel), analisi di stabilità ed equivalenza con le FSM.
- **Rilevanza per la Tesi:** Riferimento accademico per l'analisi dello stato dell'arte e per il confronto teorico tra BT e BDI.

#### 12. Orkin, Jeff (2004) – *Applying Goal-Oriented Action Planning to Games*
- **Sede Editoriale:** AI Game Programming Wisdom 2, Charles River Media.
- **Contributo Teorico Fondamentale:** Formalizzazione e prima applicazione su larga scala del GOAP nell'industria videoludica (*F.E.A.R.*). Mappatura di STRIPS su ricerca A* su stati proposizionali.
- **Rilevanza per la Tesi:** Riferimento per il confronto critico tra la pianificazione classica regressiva e la pianificazione guidata da intenzioni BDI.

#### 13. Millington, Ian & Funge, John (2019) – *Artificial Intelligence for Games (3rd Edition)*
- **Sede Editoriale:** CRC Press.
- **Contributo Teorico Fondamentale:** Il manuale enciclopedico di riferimento per l'IA nei videogiochi: analisi dettagliata di FSM, HFSM, HTN, NavMesh, Steering Behaviors e Utility AI.
- **Rilevanza per la Tesi:** Riferimento tassonomico per l'inquadramento delle tecniche industriali di game decision-making.

#### 14. Wooldridge, Michael & Jennings, Nicholas R. (1995) – *Intelligent Agents: Theory and Practice*
- **Sede Editoriale:** The Knowledge Engineering Review, 10(2):115–152.
- **Contributo Teorico Fondamentale:** La definizione formale canonica di agente intelligente e la formalizzazione delle proprietà di autonomia, reattività, proattività e abilità sociale.
- **Rilevanza per la Tesi:** Definizione epistemologica dell'agente adottata nell'introduzione e nel background della tesi.

#### 15. Sycara, Katia P. (1998) – *Multiagent Systems*
- **Sede Editoriale:** AI Magazine, 19(2):79–92.
- **Contributo Teorico Fondamentale:** Trattazione panoramica sui problemi di coordinamento, negoziazione, risoluzione distribuita dei conflitti e architetture MAS.
- **Rilevanza per la Tesi:** Base per la modellazione dei gruppi di NPC cooperativi nei mondi virtuali.

#### 16. FIPA (2002) – *FIPA ACL Message Structure Specification*
- **Sede Editoriale:** Foundation for Intelligent Physical Agents, Standard SC00061G.
- **Contributo Teorico Fondamentale:** Lo standard internazionale universale per la sintassi, i parametri e le performative comunicative della comunicazione tra agenti autonomi.
- **Rilevanza per la Tesi:** Specifica formale adottata per la gestione dei messaggi FIPA-ACL e per l'azione interna `.send`.

#### 17. Searle, John R. (1969) – *Speech Acts: An Essay in the Philosophy of Language*
- **Sede Editoriale:** Cambridge University Press.
- **Contributo Teorico Fondamentale:** Formalizzazione filosofica e pragmatica degli atti linguistici, classificazione delle forze illocutorie e regole costitutive della comunicazione intenzionale.
- **Rilevanza per la Tesi:** Fondamento teorico per la preservazione dell'autonomia decisionale dell'agente nelle interazioni multi-agente.

#### 18. Warren, David H. D. (1983) – *An Abstract Prolog Instruction Set (The WAM)*
- **Sede Editoriale:** Technical Note 309, SRI International.
- **Contributo Teorico Fondamentale:** La Warren Abstract Machine (WAM): formalizzazione della macchina virtuale a registri per la compilazione efficiente di clausole logiche in codice macchina/C, gestione dello stack di ambienti e ChoicePoints.
- **Rilevanza per la Tesi:** Modello teorico a cui si ispira il motore di risoluzione SLD iterativo senza ricorsione profonda.

#### 19. Braubach, Lars, Pokahr, Alexander & Moldt, Daniel (2004) – *Jadex: A BDI Agent System Combining XML and Java*
- **Sede Editoriale:** Software Agent-Based Applications, Platforms and Development Kits, Birkhäuser.
- **Contributo Teorico Fondamentale:** Progettazione di un framework BDI basato su programmazione orientata agli oggetti e componenti attivi.
- **Rilevanza per la Tesi:** Analisi dello stato dell'arte sulle piattaforme BDI gestite su JVM.

#### 20. Dastani, Mehdi (2008) – *2APL: A Practical Agent Programming Language*
- **Sede Editoriale:** Autonomous Agents and Multi-Agent Systems, 16(3):214–248.
- **Contributo Teorico Fondamentale:** Formalizzazione del linguaggio 2APL con supporto integrato alla riparazione dei piani e gestione avanzata dei fallimenti cognitivi.
- **Rilevanza per la Tesi:** Riferimento per l'analisi dei meccanismi di recovery (`-!goal`) e gestione delle eccezioni nei linguaggi per agenti.

#### 21. Behrens, Tristan M. et al. (2011) – *The Environment Interface Standard (EIS)*
- **Sede Editoriale:** Journal of Autonomous Agents and Multi-Agent Systems.
- **Contributo Teorico Fondamentale:** Specifica formale dello standard EIS per disaccoppiare piattaforme ad agenti eterogenee da ambienti virtuali complessi.
- **Rilevanza per la Tesi:** Analisi critica nel capitolo dei lavori correlati sui colli di bottiglia dei middleware IPC.

#### 22. Ricci, Alessandro, Viroli, Mirko & Omicini, Andrea (2009) – *CArtAgO: An Alternative Infrastructure for Agent-Based Environment*
- **Sede Editoriale:** Coordination, Organizations, Institutions, and Norms in Agent Systems III, Springer.
- **Contributo Teorico Fondamentale:** Il paradigma A&A (Agents and Artifacts). Modella l'ambiente virtuale non come una scatola nera, ma come un insieme di artefatti funzionali con cui gli agenti interagiscono.
- **Rilevanza per la Tesi:** Inquadramento teorico della separazione tra attori decisionali (BDI) e oggetti interattivi dell'ambiente di gioco.

#### 23. Knight, Kevin (1989) – *Unification: A Multidisciplinary Survey*
- **Sede Editoriale:** ACM Computing Surveys (CSUR), 21(1):93–124.
- **Contributo Teorico Fondamentale:** Rassegna enciclopedica e tassonomica universale su tutti gli algoritmi di unificazione noti: Robinson, Martelli-Montanari, Union-Find, unificazione $E$-equazionale e complessità asintotiche comparate.
- **Rilevanza per la Tesi:** Fonte bibliografica primaria per la rassegna e la tavola comparativa degli algoritmi di unificazione.

#### 24. Paterson, Michael S. & Wegman, Mark N. (1978) – *Linear Unification*
- **Sede Editoriale:** Journal of Computer and System Sciences, 16(2):158–167.
- **Contributo Teorico Fondamentale:** Dimostrazione formale dell'algoritmo di unificazione in tempo strettamente lineare $\mathcal{O}(n)$ basato su grafi aciclici diretti (DAG) e partizioni topologiche.
- **Rilevanza per la Tesi:** Riferimento teorico per i limiti inferiori di complessità del problema dell'unificazione algebrica.

### 9.2 Sintesi Sinottica degli Autori, Contributi e Correlazioni Concettuali

L'intero impianto concettuale della tesi unifica le seguenti direttrici storiche:
- **Filosofia della Mente e dell'Azione:** Bratman (1987), Searle (1969), Austin (1962) $\longrightarrow$ Giustificano la razionalità pratica a risorse finite, l'uso delle intenzioni e l'autonomia sociale negli atti linguistici.
- **Logica Matematica e Formalizzazione Modale:** Rao & Georgeff (1991, 1995, 1996), van Emden & Kowalski (1976), Robinson (1965) $\longrightarrow$ Formalizzano il modello $CTL^*$, le clausole di Horn, l'MGU e il calcolo della risoluzione SLD.
- **Algoritmica e Strutture Dati ad Alte Prestazioni:** Tarjan (1975), Martelli & Montanari (1982), Knight (1989), Warren (1983) $\longrightarrow$ Forniscono gli strumenti per abbattere la complessità computazionale dell'inferenza da esponenziale a quasi-lineare $\mathcal{O}(n \cdot \alpha(n))$.
- **Ingegneria dei Sistemi ad Agenti:** Bordini, Hübner & Wooldridge (2007), FIPA (2002), Dastani (2008), Braubach (2004) $\longrightarrow$ Definiscono lo standard operazionale di Jason e AgentSpeak.
- **Decision-Making nei Videogiochi e Simulazioni:** Millington (2019), Colledanchise & Ögren (2018), Orkin (2004) $\longrightarrow$ Dettano i vincoli operativi del Game Loop a 60 FPS (16.6 ms) e mettono in luce i limiti strutturali di FSM, Behavior Trees e GOAP.

---
*Documentazione teorica ed enciclopedica per la tesi di laurea magistrale in Computer Engineering – Università degli Studi di Genova, DIBRIS.*
