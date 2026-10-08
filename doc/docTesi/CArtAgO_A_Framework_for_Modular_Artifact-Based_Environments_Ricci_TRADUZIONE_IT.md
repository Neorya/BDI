# CArtAgO: Un Framework per Ambienti Modulari Basati su Artefatti nei Sistemi Multi-Agente
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *CArtAgO: A Framework for Modular Artifact-Based Environments*  
**Autori:** Alessandro Ricci, Mirko Viroli e Andrea Omicini  
**Affiliazione:** DEIS, Alma Mater Studiorum – Università di Bologna, Cesena, Italia  
**Pubblicazione:** *Applied Artificial Intelligence*, Vol. 22, No. 3, pp. 209–243, Taylor & Francis, 2008.  
**DOI:** 10.1080/08839510701881886  

---

### Nota Introduttiva del Traduttore
Questo influente lavoro della scuola informatica dell'Università di Bologna (Ricci, Viroli, Omicini) ha fondato il meta-modello **Agents & Artifacts (A&A)** nell'ingegneria dei sistemi multi-agente. Storicamente, l'ambiente nei sistemi multi-agente era considerato un mero substrato passivo o una black-box opaca. CArtAgO formalizza l'ambiente come una collezione dinamica e computazionale di **Artefatti**: entità programmabili di primo livello che forniscono servizi, coordinano le interazioni, incorporano risorse esterne ed emettono proprietà osservabili verso gli agenti BDI. La presente traduzione copre integralmente il modello architetturale, le definizioni formali e il funzionamento operativo.

---

### Abstract
Nei sistemi multi-agente, l'ambiente di lavoro è sempre più riconosciuto non solo come una mera entità fisica passiva, ma come una dimensione progettuale di primo livello fondamentale per il coordinamento, la mediazione e la gestione delle risorse condivise. In questo articolo presentiamo **CArtAgO** (*Common Artifact Infrastructure for Agent Open Environments*), un framework computazionale basato sul meta-modello Agents & Artifacts (A&A). Un artefatto è un'entità computazionale situata nell'ambiente che gli agenti possono creare, manipolare, osservare e condividere per supportare le loro attività cooperative. CArtAgO disaccoppia la razionalità cognitiva degli agenti dai meccanismi operativi dell'ambiente, offrendo proprietà osservabili, operazioni asincrone e gestione transazionale delle risorse.

---

### 1. Motivazione: Oltre la Visione Semplificata dell'Ambiente (Motivation)
Nelle prime architetture multi-agente, l'intero focus risiedeva esclusivamente negli agenti interni (ciascuno dotato di credenze, piani e scambi di messaggi punto-a-punto). L'ambiente circostante veniva ridotto a una serie di funzioni primitive `get_perceptions()` e `execute(action)`.
Questo approccio presentava gravi limiti ingegneristici:
- Sovraccaricava gli agenti di compiti di basso livello (gestione di lock, sincronizzazioni concorrenti, bufferizzazione dati);
- Impediva il riuso di componenti software esistenti (come code di messaggi, database, lavagne condivise o controller hardware);
- Contraddiceva la teoria sociologica e l'approccio dell'attività (*Activity Theory*), secondo cui gli esseri umani e gli agenti intelligenti cooperano prevalentemente **attraverso gli strumenti e gli artefatti** che popolano il loro ambiente (es. cartelli stradali, semafori, documenti condivisi).

---

### 2. Il Meta-Modello Agents & Artifacts (A&A)
Il paradigma A&A definisce due entità ontologiche primarie:
1. **Agenti (Agents):** Entità autonome e proattive che perseguono obiettivi, dotate di intenzionalità e controllo del proprio flusso di computazione.
2. **Artefatti (Artifacts):** Entità passive e funzionali prive di scopi intrinseci, progettate per essere utilizzate dagli agenti. Un artefatto incapsula uno stato, espone un'interfaccia operativa e governa le regole di interazione con l'ambiente.

---

### 3. Anatomia di un Artefatto CArtAgO (Artifact Anatomy)
Un artefatto è strutturato formalmente dai seguenti componenti:

1. **Proprietà Osservabili (Observable Properties):**
   - Valori o attributi dello stato dell'artefatto resi visibili dinamicamente agli agenti situati nello stesso spazio di lavoro (*workspace*).
   - Quando una proprietà osservabile muta (es. `temperature(25)` diventa `temperature(30)`), CArtAgO notifica automaticamente gli agenti registrati generando eventi di percezione (`+temperature(30)` e `-temperature(25)`).
2. **Operazioni (Operations):**
   - Procedure computazionali invocate dagli agenti per modificare lo stato dell'artefatto o agire sul mondo esterno.
   - Possono essere atomiche o strutturate in passi di esecuzione asincroni a lungo termine.
3. **Segnali ed Eventi (Signals):**
   - Notifiche asincrone emesse dall'artefatto per avvisare gli agenti del verificarsi di eventi di rilievo (es. allarme incendio, arrivo di una transazione bancaria).
4. **Interfaccia di Utilizzo (Usage Interface):**
   - La collezione di operazioni e controlli che l'artefatto rende disponibili agli agenti che lo agganciano (*focus*).

---

### 4. Ciclo di Interazione tra Agenti e CArtAgO
Gli agenti BDI interagiscono con CArtAgO attraverso quattro azioni primitive fondamentali:
- `makeArtifact(Nome, Tipo, Parametri, Id)`: crea dinamicamente una nuova istanza di artefatto nello spazio di lavoro.
- `focus(Id)`: dichiara l'interesse dell'agente verso l'artefatto specificato. Da quel momento, tutte le sue proprietà osservabili confluiscono automaticamente nella base di credenze dell'agente sotto forma di percezioni sensoriali.
- `stopFocus(Id)`: cessa l'osservazione dell'artefatto e rimuove le relative credenze dalla mente dell'agente.
- `use(Id, Operazione(Parametri))`: invoca l'esecuzione di un'operazione sull'artefatto, attendendo la conclusione o ricevendo i risultati nelle variabili di output.

---

### 5. Conclusioni e Impatto
CArtAgO, unito a Jason e Moise (formando la celebre suite **JaCaMo**), ha ridefinito la progettazione dei MAS moderni. Dimostra come disaccoppiare la logica dell'agente dalle strutture ambientali sia un principio di eccellenza architetturale, principio che ritroviamo fedelmente traslato nell'architettura a nodi ed entità del transpiler BDI VESNAPRO.
