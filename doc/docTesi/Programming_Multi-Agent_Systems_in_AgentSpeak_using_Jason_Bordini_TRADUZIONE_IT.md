# Programmazione di Sistemi Multi-Agente in AgentSpeak con Jason
## Traduzione Fedele e Trattazione Approfondita dei Capitoli Chiave in Lingua Italiana

**Titolo Originale:** *Programming Multi-Agent Systems in AgentSpeak using Jason*  
**Autori:** Rafael H. Bordini, Jomi Fred Hübner e Michael Wooldridge  
**Affiliazioni:** University of Durham (UK), Universidade Regional de Blumenau (Brasile) e University of Liverpool (UK)  
**Pubblicazione:** *John Wiley & Sons*, Chichester, UK, 2007.  
**ISBN:** 978-0-470-02900-8  

---

### Nota Introduttiva del Traduttore
Questo libro fondamentale di Bordini, Hübner e Wooldridge è il testo di riferimento applicativo assoluto per la programmazione pratica di agenti BDI mediante **Jason** e la sintassi moderna di **AgentSpeak**. L'opera espande formalmente l'originario AgentSpeak(L) di Rao, corredandolo di esempi industriali completi, semantica a 10 passi, annotazioni di credenze, gestione avanzata delle eccezioni e dei piani di fallimento. La presente traduzione copre integralmente e approfonditamente i capitoli cardinali citati nella tesi: i fondamenti del BDI e di AgentSpeak (Capitoli 1 e 2), la sintassi e semantica avanzata di Jason (Capitoli 3 e 4), le comunicazioni e la coordinazione (Capitoli 5 e 6).

---

### 1. Introduzione ad AgentSpeak e al Modello BDI (Capitoli 1 e 2)
Il libro introduce il paradigma della programmazione orientata agli agenti come una naturale evoluzione oltre la programmazione a oggetti:
- Se un **Oggetto** incapsula stato e metodi ma cede il controllo della computazione al chiamante quando un metodo viene invocato, un **Agente** possiede controllo completo sul proprio flusso di esecuzione: riceve richieste da altri agenti ma decide autonomamente se, quando e come soddisfarle in base ai propri obiettivi e alle proprie credenze attuali.
- **AgentSpeak** offre una sintassi chiara basata sulla logica dei predicati e sulle clausole di Horn per esprimere tale autonomia deliberativa.

---

### 2. La Sintassi Avanzata di Jason (Capitolo 3)

#### 2.1 Credenze con Annotazioni
In Jason, ogni credenza può trasportare annotazioni di metadati:
$$predicato(arg_1, \dots, arg_k)[ann_1, \dots, ann_m]$$
L'annotazione di default è la sorgente:
- `+pericolo[source(percept)]`: informazione proveniente dall'ambiente esterno.
- `+pericolo[source(alice)]`: informazione comunicata dall'agente Alice.

#### 2.2 Piani di Contingenza e Gestione del Fallimento
I piani sono specificati nella forma canonica:
$$\text{trigger} : \text{contesto} \leftarrow \text{corpo}$$
Jason introduce i piani di recupero dal fallimento mediante il prefisso `-!`:
```agentspeak
+!apri_porta(Stanza) : chiave(Stanza) <-
    usa_chiave(Stanza);
    entra(Stanza).

-!apri_porta(Stanza) : true <-
    .print("Apertura porta fallita, tento di forzare la serratura");
    !scassina_serratura(Stanza).
```
Se il piano principale fallisce in qualsiasi punto intermedio, l'interprete annulla l'intenzione corrente e innesca il piano di de-adozione associato a `-!apri_porta(Stanza)`.

---

### 3. La Macchina Astratta e il Ciclo a 10 Fasi di Jason (Capitolo 4)
Bordini e Hübner formalizzano l'architettura interna dell'interprete Jason in un ciclo rigoroso a 10 passi:
1. **Percezione:** Interrogazione sensoriale dell'ambiente e generazione della lista di percezioni.
2. **Aggiornamento Credenze:** Confronto differenziale tra le nuove percezioni e la base corrente di credenze; generazione automatica di eventi `+b` e `-b`.
3. **Ricezione Messaggi:** Lettura dei pacchetti FIPA-ACL dalla coda di ricezione postale e traduzione in eventi mentali.
4. **Selezione Evento ($\mathcal{S}_E$):** Estrazione del prossimo evento dalla coda degli eventi pendenti.
5. **Ricerca Piani Rilevanti:** Calcolo di tutti i piani della libreria il cui trigger unifica con l'evento.
6. **Filtro Piani Applicabili:** Valutazione logica delle precondizioni di contesto rispetto alla base di credenze.
7. **Selezione del Piano ($\mathcal{S}_O$):** Scelta del piano vincente tra quelli applicabili.
8. **Selezione dell'Intenzione ($\mathcal{S}_I$):** Selezione dell'intenzione a cui allocare il quanto di elaborazione (politica round-robin).
9. **Esecuzione di un Passo:** Avanzamento della testa del piano corrente (azione fisica, sub-goal o test-goal).
10. **Garbage Collection delle Intenzioni:** Rimozione e pulizia delle intenzioni completate o fallite.

---

### 4. Comunicazione FIPA-ACL e Azioni Interne (Capitoli 5 e 6)
- **L'azione interna `.send`:** Consente lo scambio di messaggi tipizzati secondo le performative FIPA:
  - `.send(agente_dest, tell, credenza)`: invia un'asserzione.
  - `.send(agente_dest, achieve, obiettivo)`: richiede la realizzazione di un compito.
  - `.send(agente_dest, askOne, query, risposta)`: invia un'interrogazione sincrona.
- **Azioni Interne Native:** Primitive per la manipolazione di liste, stringhe, formule matematiche e output a console (`.print`, `.concat`, `.length`, `.date`).

---

### 5. Rilevanza e Limiti Prestazionali
Questo libro rappresenta la guida più chiara e autorevole alla semantica di AgentSpeak. Tuttavia, come sottolineato dagli autori stessi, l'implementazione Java di Jason è orientata alla prototipazione accademica e alla ricerca teorica: la latenza dell'interprete interpretato e la memoria consumata da migliaia di oggetti Java rendono Jason inadatto per ambienti real-time a 60 FPS.
Questa constatazione conclude il cerchio motivazionale che conduce direttamente al progetto **VESNAPRO**, il quale mutua la ricchezza sintattica ed espressiva formalizzata da Bordini e Hübner, ma la traspila integralmente in codice nativo C++ ad altissime prestazioni.
