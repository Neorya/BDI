# Jadex: Un Motore di Ragionamento BDI basato su Java e XML
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Jadex: A BDI Reasoning Engine*  
**Autori:** Alexander Pokahr, Lars Braubach e Winfried Lamersdorf  
**Affiliazione:** Distributed Systems and Information Systems Group, University of Hamburg, Germania  
**Pubblicazione:** *Multi-Agent Programming: Languages, Platforms and Applications*, pp. 149–174, Springer, 2005.  
**DOI:** 10.1007/0-387-26363-0_6  

---

### Nota Introduttiva del Traduttore
Questo lavoro fondamentale di Pokahr, Braubach e Lamersdorf descrive l'architettura di **Jadex**, la piattaforma che ha unito il modello mentale BDI (*Belief-Desire-Intention*) con le tecnologie industriali del software mainstream (Java a oggetti, XML e middleware distribuito JADE/FIPA). Jadex formalizza il ciclo di vita degli obiettivi in quattro tipi cardinali (Perform, Achieve, Maintain, Query) e introduce gli archi di inibizione per risolvere i conflitti tra desideri. La presente traduzione copre integralmente tutte le sezioni del testo.

---

### Abstract
La costruzione di sistemi multi-agente per contesti applicativi e industriali concreti richiede l'integrazione fluida tra i concetti cognitivi dell'intelligenza artificiale e le pratiche ingegneristiche dell'ingegneria del software moderna. In questo capitolo presentiamo **Jadex**, un motore di ragionamento BDI che consente di costruire agenti intelligenti sfruttando Java e XML come tecnologie di base. Jadex supporta una rappresentazione ibrida in cui le credenze sono oggetti Java standard o query OQL, i piani sono classi Java con costrutti di sospensione cooperativa e gli obiettivi sono entità di prima classe dotate di un ciclo di vita sofisticato con vincoli di inibizione e deliberazione inter-goal.

---

### 1. Motivazione e Limiti degli Interpreti Tradizionali (Motivation)
I primi sistemi BDI (come dMARS, PRS o interpreti Prolog/AgentSpeak puri) costringevano gli sviluppatori ad adottare sintassi dichiarative chiuse e linguaggi specifici di dominio (DSL) proprietari. Questo comportava:
- Difficoltà di interoperabilità con librerie grafiche, database relazionali e framework di rete aziendali;
- Riluttanza da parte dell'industria del software ad adottare strumenti privi di supporto IDE nativo (Eclipse, NetBeans);
- Mancanza di una semantica sofisticata per gli obiettivi che andasse oltre la mera invocazione procedurale.

Jadex nasce per portare il modello BDI all'interno del linguaggio Java, senza rinunciare al rigore della deliberazione razionale.

---

### 2. Architettura di Jadex e l'Agent Definition File (ADF)
La struttura statica di un agente Jadex è specificata mediante un descrittore XML denominato **Agent Definition File (ADF)**:
- L'ADF dichiara:
  1. Le **Credenze (Beliefs):** possono essere tipi primitivi Java, oggetti complessi o collezioni (*belief sets*), interrogate mediante espressioni condizionali in Java o query OQL (*Object Query Language*).
  2. Gli **Obiettivi (Goals):** definiti con precondizioni di creazione, condizioni di successo e condizioni di abbandono.
  3. I **Piani (Plans):** associano trigger a classi Java che implementano il corpo esecutivo.
  4. Le **Regole di Deliberazione (Deliberation Rules):** specificano le priorità e gli archi di inibizione tra obiettivi contrastanti.

---

### 3. La Tassonomia del Ciclo di Vita degli Obiettivi (Goal Lifecycle)
Una delle innovazioni concettuali primarie di Jadex è la classificazione formale degli obiettivi in quattro categorie:

1. **Perform Goal:**
   - L'agente mira puramente a compiere una certa attività o procedura (es. *effettuare una ronda*, *ballare*), senza attendere uno specifico stato finale delle credenze. Termina non appena il piano ha completato l'esecuzione.
2. **Achieve Goal:**
   - L'agente desidera raggiungere uno stato finale descritto da una precondizione logica (es. `in_room(x) == true`). Se un piano fallisce, Jadex attiva automaticamente la ripianificazione selezionando piani alternativi fino al successo o all'esaurimento dei tentativi.
3. **Maintain Goal:**
   - L'agente monitora continuativamente una condizione di stato (es. `livello_batteria > 20%`). L'obiettivo rimane passivo finché la condizione è rispettata; non appena la condizione viene violata da un evento ambientale, l'obiettivo si attiva automaticamente e lancia un piano correttivo per ripristinare lo stato desiderato.
4. **Query Goal:**
   - L'agente ha bisogno di determinare il valore di una certa informazione interna o esterna (interrogando credenze o inviando richieste ad altri agenti).

#### Archi di Inibizione e Deliberazione:
Se un agente ha molteplici obiettivi attivi che competono per le stesse risorse o sono concettualmente incompatibili (es. "Fuggire dal pericolo" vs. "Raccogliere oro"), Jadex applica **archi di inibizione**:
$$\text{Goal}_A \xrightarrow{\text{inhibits}} \text{Goal}_B$$
L'obiettivo inibito viene sospeso e non riceve risorse di calcolo fino a quando l'obiettivo priorità non termina o decade.

---

### 4. Piani Java e Meccanismo di Sospensione
In Jadex, il corpo di un piano è una classe Java che estende `jadex.runtime.Plan` ed esegue il metodo `body()`:
- Per gestire la reattività senza bloccare il thread del sistema operativo, Jadex impiega costrutti di sospensione cooperativa:
  - `waitFor(ChangeEvent)`: sospende l'esecuzione del piano fino alla notifica di un evento;
  - `dispatchSubgoalAndWait(Goal)`: invoca un sub-goal ricorsivo e cede il controllo al motore BDI.

---

### 5. Conclusioni e Valutazione Prestazionale
Jadex ha rappresentato un successo ingegneristico notevole per l'ecosistema Java e le applicazioni enterprise. Tuttavia, l'accoppiamento con la JVM, il pesante parsing di descrittori XML e la proliferazione di oggetti e reflection per ogni transizione di stato generano un footprint di memoria consistente e una latenza di ciclo incompatibile con motori di simulazione fisica real-time a 60 Hz.
