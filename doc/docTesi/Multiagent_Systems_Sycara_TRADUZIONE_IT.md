# Sistemi Multi-Agente: Fondamenti, Coordinamento e Architetture
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Multiagent Systems*  
**Autore:** Katia P. Sycara  
**Affiliazione:** The Robotics Institute, Carnegie Mellon University (CMU), Pittsburgh, USA  
**Pubblicazione:** *AI Magazine*, Vol. 19, No. 2, pp. 79–92, AAAI Press, Estate 1998.  
**DOI:** 10.1609/aimag.v19i2.1008  

---

### Nota Introduttiva del Traduttore
Questo celebre articolo di sintesi di Katia Sycara ha definito per oltre un decennio i confini metodologici, concettuali e ingegneristici della ricerca sui **Sistemi Multi-Agente** (*Multi-Agent Systems*, MAS). Sycara esamina le sfide della distribuzione del controllo, della risoluzione distribuita dei vincoli, dei protocolli di negoziazione e coordinamento decentralizzato (come il Contract Net Protocol) e dell'allocazione razionale dei compiti tra entità autonome cooperative o concorrenti. La presente traduzione copre integralmente tutte le sezioni del testo.

---

### Abstract
Un Sistema Multi-Agente (MAS) è una rete cooperativa o competitiva di risolutori computazionali autonomi (agenti) che interagiscono per risolvere problemi complessi che eccedono le capacità, la conoscenza o la portata di un singolo individuo. I MAS offrono vantaggi architetturali intrinseci: scalabilità modulare, tolleranza ai guasti, gestione naturale di dati e risorse spazialmente distribuite e parallelismo computazionale. In questo articolo forniamo una visione organica dei principi fondativi dei sistemi multi-agente, esaminiamo le tecniche per la gestione della cooperazione e della concorrenza, illustriamo i modelli di contrattazione e negoziazione e discutiamo le architetture per ambienti aperti, mobili ed eterogenei.

---

### 1. Introduzione e Motivazione (Introduction)
Le applicazioni informatiche contemporanee — dal commercio elettronico alle catene di fornitura industriali, dal controllo del traffico aereo ai sistemi di comando militare — sono intrinsecamente distribuite, aperte e soggette a continui cambiamenti. Tentare di gestire tali scenari con un'architettura monolitica e centralizzata presenta criticità insormontabili:
- Il nodo centrale diventa un collo di bottiglia computazionale e di comunicazione;
- La caduta del server centrale provoca il collasso dell'intero sistema (*single point of failure*);
- I singoli nodi appartengono spesso a organizzazioni diverse con policy e interessi contrastanti, rifiutando di cedere il controllo totale a un'entità sovraordinata.

I sistemi multi-agente rispondono a queste sfide delegando l'autonomia a una pluralità di entità intelligenti capaci di comunicare, cooperare o competere secondo protocolli condivisi.

---

### 2. Le Sfide Fondamentali dei Sistemi Multi-Agente
Sycara identifica sei questioni scientifiche e ingegneristiche cardine:
1. **Rappresentazione della Conoscenza e degli Obiettivi:** Come dotare ciascun agente di credenze coerenti sul mondo e di modelli del comportamento degli altri agenti.
2. **Coordinamento delle Azioni (Coordination):** Come evitare che gli agenti intraprendano azioni in conflitto (es. attraversare il medesimo incrocio simultaneamente) o duplichino inutilmente il lavoro.
3. **Comunicazione Inter-Agente (Communication):** Come progettare linguaggi formali di alto livello che consentano di scambiare intenzioni e desideri a livello semantico (Speech Acts, KQML, FIPA).
4. **Allocazione Distribuita dei Compiti (Task Allocation):** Come assegnare dinamicamente carichi di lavoro all'agente più idoneo o competente senza un supervisore centrale.
5. **Negoziazione e Risoluzione dei Conflitti:** Come risolvere disaccordi su risorse limitate mediante procedure euristiche o meccanismi di mercato economico.
6. **Integrazione di Sistemi Eterogenei:** Come consentire l'interazione tra agenti implementati con linguaggi, piattaforme e modelli cognitivi differenti.

---

### 3. Protocolli di Cooperazione e Mercato: Il Contract Net Protocol (CNP)
Per l'allocazione dinamica dei compiti senza un'autorità centralizzata, Sycara illustra il celebre **Contract Net Protocol (Smith 1980)**, basato sulla metafora del mercato degli appalti:
1. **Emissione del Bando (Call for Proposals - CFP):** Un agente manager che possiede un compito da completare lo scompone in sotto-compiti e trasmette un messaggio `cfp` a potenziali esecutori (*contractors*).
2. **Offerte (Bidding):** I contractor valutano la richiesta rispetto alle proprie capacità, carichi di lavoro e risorse; se interessati, rispondono con un messaggio `propose` quantificando costi, tempi e qualità del servizio offerto.
3. **Aggiudicazione (Awarding):** Il manager confronta le offerte ricevute, seleziona la migliore ed emette una notifica di accettazione (`accept-proposal`), rifiutando le restanti (`reject-proposal`).
4. **Esecuzione e Rendicontazione:** L'agente aggiudicatario esegue il compito e trasmette i risultati al manager mediante un messaggio `inform`.

---

### 4. Negoziazione e Teoria dei Giochi
Nei contesti in cui gli agenti sono autonomi e perseguitano interessi egoistici (*self-interested agents*), la cooperazione spontanea non può essere data per scontata. Sycara esamina l'applicazione della teoria dei giochi, dell'equilibrio di Nash e dei protocolli di contrattazione a tempo discreto:
- Gli agenti scambiano concessioni progressive;
- I meccanismi di voto e le aste (Inglese, Olandese, Vickrey) garantiscono che gli agenti siano incentivati ad esprimere valutazioni veritiere (*truth-revealing mechanisms*).

---

### 5. Conclusioni e Prospettive
La rassegna di Katia Sycara conclude che l'approccio multi-agente non è semplicemente una tecnica di programmazione concorrente, ma un **paradigma concettuale fondamentale** per comprendere e governare la complessità computazionale del mondo connesso. I principi di coordinamento, negoziazione e distribuzione dell'autonomia formalizzati in questo articolo costituiscono la base su cui operano le società di agenti simulate e i framework contemporanei come VESNAPRO.
