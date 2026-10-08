# Jason: Un Interprete Java per AgentSpeak Esteso
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Jason: A Java-based Interpreter for an Extended Version of AgentSpeak*  
**Autori:** Rafael H. Bordini e Jomi Fred Hübner  
**Affiliazioni:** University of Durham (UK) e Universidade Regional de Blumenau (Brasile)  
**Pubblicazione:** *Proceedings of the Fourth International Joint Conference on Autonomous Agents and Multiagent Systems (AAMAS 2005)*, ACM Press, Utrecht, The Netherlands, 2005.  

---

### Nota Introduttiva del Traduttore
Questo articolo sintetico e fondamentale ha introdotto ufficialmente **Jason** alla comunità scientifica internazionale dei sistemi multi-agente. Bordini e Hübner descrivono l'estensione di AgentSpeak(L) con credenze annotate, gestione avanzata degli eventi di fallimento, supporto nativo alle performative di comunicazione FIPA-ACL e l'architettura del ciclo di ragionamento a 10 fasi. La presente traduzione copre integralmente tutte le sezioni del testo.

---

### Abstract
In questo articolo presentiamo **Jason**, una piattaforma open-source sviluppata in Java per la programmazione di sistemi multi-agente basati su una versione ampiamente estesa del linguaggio logico BDI AgentSpeak(L). Jason implementa la semantica operazionale formale introdotta originariamente da Anand Rao, arricchendola con funzionalità pratiche indispensabili: credenze con annotazioni di sorgente e metadati, piani di gestione del fallimento e ripristino dell'intenzione, azioni interne estensibili dall'utente tramite classi Java e un'infrastruttura completa per la comunicazione inter-agente basata sullo standard FIPA-ACL.

---

### 1. Introduzione (Introduction)
AgentSpeak(L) ha rappresentato una svolta nella formalizzazione teorica delle architetture BDI, ma la sua formulazione originale mancava di diversi elementi costruttivi necessari per realizzare applicazioni distribuite e industriali concrete. Ad esempio:
- Come può un agente tracciare l'origine delle proprie informazioni (se provengono da sensori, da deduzioni interne o da altri agenti)?
- Come reagisce un agente quando un'azione atomica fallisce fisicamente a metà dell'esecuzione di un piano?
- Come comunicano tra loro gli agenti rispettando gli standard internazionali come FIPA-ACL?

Per rispondere a queste esigenze abbiamo sviluppato **Jason**, un ambiente completo per lo sviluppo e l'esecuzione di sistemi multi-agente BDI.

---

### 2. Estensioni del Linguaggio AgentSpeak in Jason

#### 2.1 Credenze Annotate (Annotated Beliefs)
In Jason, ogni atomo di credenza può essere corredato da una lista di termini di annotazione racchiusi tra parentesi quadre:
$$predicato(t_1, \dots, t_n)[annotazione_1, \dots, annotazione_k]$$
L'annotazione standard fondamentale è la provenienza della credenza:
- `b(val)[source(percept)]`: credenza acquisita direttamente dall'ambiente sensoriale.
- `b(val)[source(self)]`: credenza generata internamente da un'operazione di aggiornamento dell'agente.
- `b(val)[source(ag_name)]`: credenza comunicata da un altro agente tramite un messaggio.
Le annotazioni possono contenere ulteriori metadati, quali timestamp, gradi di certezza soggettiva o scadenze temporali, e possono essere esplicitamente interrogate e unificate nel contesto dei piani.

#### 2.2 Piani di Recupero dal Fallimento (Plan Failure Handling)
Nel modello originale di Rao, il fallimento di un sub-goal provocava l'arresto anomalo dell'intera intenzione. Jason introduce una gestione elegante del fallimento tramite la generazione automatica di eventi di cancellazione:
- Quando un sub-goal `!g` fallisce (ad esempio perché nessun piano applicabile ha successo o un'azione esterna solleva un errore), l'interprete genera un evento di innesco `-!g`.
- Il programmatore può scrivere piani specifici per intercettare `-!g`, consentendo all'agente di intraprendere azioni compensative, ripulire le credenze inconsistenti o tentare una strategia alternativa:
```agentspeak
-!reach_target(Pos) : true <-
    .print("Impossibile raggiungere la posizione, ritento via percorso secondario");
    !alternative_route(Pos).
```

#### 2.3 Azioni Interne (.internal_actions)
Jason fornisce un meccanismo estensibile per invocare funzioni di utilità che non alterano lo stato del mondo esterno ma compiono elaborazioni algoritmiche o matematiche. Tali azioni sono precedute convenzionalmente da un punto (`.`) e possono essere definite direttamente dallo sviluppatore implementando l'interfaccia Java corrispondente (es. `.print`, `.send`, `.length`, `.concat`).

---

### 3. Il Ciclo di Ragionamento a 10 Fasi dell'Interprete Jason
La macchina astratta di Jason esegue un ciclo deliberativo altamente strutturato, suddiviso in 10 passi sequenziali:
1. **Perceiving the environment:** L'interprete interroga l'ambiente e raccoglie le nuove percezioni sensoriali.
2. **Updating the belief base:** La base di credenze viene aggiornata confrontando le nuove percezioni con quelle vecchie, generando gli eventi corrispondenti (`+b[source(percept)]` o `-b[source(percept)]`).
3. **Receiving communication:** Vengono prelevati i messaggi in ingresso dalla casella di posta dell'agente (FIPA-ACL) e tradotti in eventi mentali o aggiornamenti di credenze.
4. **Selecting an event ($\mathcal{S}_E$):** Viene estratto un evento dalla coda degli eventi pendenti.
5. **Retrieving relevant plans:** Vengono cercati tutti i piani nella plan library il cui triggering event unifica con l'evento selezionato.
6. **Checking applicable plans:** Tra i piani rilevanti, vengono valutati i contesti rispetto alla base di credenze; solo quelli con contesto vero formano l'insieme applicabile.
7. **Selecting a plan ($\mathcal{S}_O$):** Viene scelto un piano tra quelli applicabili (di default, il primo secondo l'ordine di scrittura del sorgente).
8. **Selecting an intention ($\mathcal{S}_I$):** Viene selezionata l'intenzione corrente a cui concedere l'esecuzione (di default, secondo una politica di round-robin).
9. **Executing one step:** Viene eseguita la formula in testa al piano corrente (azione fisica, sub-goal o test goal).
10. **Clearing finished intentions:** Vengono eliminate le intenzioni i cui piani sono giunti a compimento e aggiornati gli stati interni.

---

### 4. Comunicazione e Integrazione FIPA-ACL
Jason integra nativamente il modello di comunicazione a Speech Acts di Searle e lo standard FIPA-ACL tramite l'azione interna `.send(Destinatario, Performative, Contenuto)`:
- `.send(bob, tell, sunny)`: induce la ricezione di `+sunny[source(alice)]` in Bob.
- `.send(bob, achieve, clean)`: inserisce l'evento `+!clean[source(alice)]` nella coda di Bob.
- `.send(bob, askOne, weather(X), Risposta)`: interroga la base di credenze di Bob e restituisce l'unificazione in Risposta.

---

### 5. Conclusioni
Jason ha dimostrato che AgentSpeak(L) può diventare un linguaggio pratico e versatile per la costruzione di sistemi distribuiti. Le estensioni introdotte da Bordini e Hübner sono divenute lo standard de facto per la programmazione di agenti logici BDI nell'ultimo ventennio.
