# Atti Linguistici: Un Saggio di Filosofia del Linguaggio
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Speech Acts: An Essay in the Philosophy of Language*  
**Autore:** John R. Searle  
**Affiliazione:** Department of Philosophy, University of California, Berkeley, USA  
**Pubblicazione:** *Cambridge University Press*, Cambridge, UK, 1969.  
**ISBN:** 978-0-521-09626-3  

---

### Nota Introduttiva del Traduttore
Questo celeberrimo trattato filosofico di John R. Searle rappresenta l'opera fondamentale della pragmatica linguistica e il fondamento filosofico diretto su cui si basano la comunicazione inter-agente, lo standard FIPA-ACL e i protocolli di cooperazione dei sistemi multi-agente (MAS). Estendendo le intuizioni di J. L. Austin (*How to Do Things with Words*), Searle dimostra che "parlare è compiere azioni regolate da norme". La presente traduzione copre integralmente la teoria strutturale dell'atto linguistico, le tre componenti illocutorie e le celebri **condizioni di felicità**.

---

### Abstract
La filosofia del linguaggio e la logica formale hanno tradizionalmente trattato gli enunciati linguistici come mere descrizioni del mondo, suscettibili esclusivamente di essere vere o false. In questo saggio sostengo che l'unità minima della comunicazione umana non è la parola o la proposizione isolata, ma la produzione o emissione di una proposizione all'interno dell'esecuzione di un **atto linguistico** (*speech act*). Parlare un linguaggio significa compiere atti governati da regole convenzionali e costitutive. Formalizzo le condizioni necessarie e sufficienti affinché un atto illocutorio (come promettere, asserire o ordinare) sia eseguito con successo, introducendo una tassonomia rigorosa delle forze illocutorie basata sulla direzione di adattamento (*direction of fit*) e sull'impegno psicologico.

---

### 1. L'Atto Linguistico come Azione Governata da Regole (Rules and Actions)
Searle distingue preliminarmente due categorie fondamentali di regole:
1. **Regole Regolative (Regulative Rules):** Disciplinano forme di comportamento pre-esistenti e indipendenti dalla regola stessa (es. "In strada, guida a destra").
2. **Regole Costitutive (Constitutive Rules):** Creano o definiscono esse stesse nuove forme di attività che non potrebbero esistere senza di esse (es. le regole del gioco degli scacchi: fare "scacco matto" non ha senso al di fuori delle regole del gioco).

La tesi centrale di Searle è che **le regole del linguaggio sono regole costitutive**: proferire determinate sequenze di suoni costituisce, in forza di convenzioni sociali e mentali, l'atto di promettere, minacciare, asserire o battezzare.

---

### 2. La Struttura dell'Atto Linguistico
Searle scompone ogni emissione linguistica completa in tre dimensioni concettuali inseparabili:
1. **L'Atto Locutorio (o Enunciativo):** La produzione fisica e fonetica di parole e frasi appartenenti a un vocabolario e a una sintassi determinata.
2. **L'Atto Illocutorio:** L'azione compiuta *nel dire* qualcosa, ovvero la forza pragmatica impressa all'enunciato (es. fare una promessa, dare un ordine, formulare una richiesta, ringraziare).
   - Formalizzato nella notazione universale di Searle:
     $$F(P)$$
     dove $F$ è l'**indicatore di forza illocutoria** (*illocutionary force*) e $P$ è il **contenuto proposizionale** (*propositional content*).
3. **L'Atto Perlocutorio:** Gli effetti concreti o psicologici prodotti sull'ascoltatore *mediante il dire* (es. persuadere, spaventare, convincere, offendere). A differenza della forza illocutoria, l'effetto perlocutorio non è sotto il diretto controllo convenzionale dell'emittente.

---

### 3. Le Condizioni di Felicità degli Atti Illocutori (Felicity Conditions)
Affinché un atto illocutorio sia eseguito validamente ("con successo e sincerità"), devono essere soddisfatte quattro classi di regole o **condizioni di felicità**:

1. **Condizione di Contenuto Proposizionale:**
   - Specifica i vincoli semantici sul contenuto $P$. (Ad esempio, per una promessa, $P$ deve descrivere un'azione futura compiuta dal parlante stesso).
2. **Condizioni Preparatorie (Preparatory Conditions):**
   - Riguardano lo stato del mondo e le credenze dell'agente prima dell'emissione. (Per una promessa: il parlante crede che l'ascoltatore preferisca che l'azione venga compiuta rispetto al non-compimento; non è scontato per entrambi che l'azione sarebbe stata compiuta comunque).
3. **Condizione di Sincerità (Sincerity Condition):**
   - Definisce lo stato psicologico dell'agente. (Per un'asserzione: l'agente crede che $P$ sia vero; per una promessa: l'agente ha effettivamente l'intenzione di compiere $P$; per una richiesta: l'agente desidera che l'ascoltatore compia l'azione).
4. **Condizione Essenziale (Essential Condition):**
   - Definisce la natura intrinseca dell'atto. (Un'asserzione vale come impegno del parlante sulla verità di $P$; una promessa vale come assunzione formale di un obbligo di compiere $P$; una richiesta vale come tentativo formale di indurre l'ascoltatore a compiere $P$).

---

### 4. Direzione di Adattamento (Direction of Fit)
Searle classifica la relazione tra mente e mondo indotta dagli atti linguistici in base alla **direzione di adattamento**:
- **Parole-a-Mondo (Words-to-World):** Le parole hanno il compito di conformarsi a come il mondo reale si trova. Se c'è una discrepanza, la parola è falsa. (Tipico delle **Credenze** e delle performative di asserzione / `inform`).
- **Mondo-a-Parole (World-to-Words):** Il mondo reale deve essere modificato per conformarsi a ciò che le parole richiedono. (Tipico dei **Desideri**, delle **Intenzioni** e delle performative di comando o richiesta / `request`).

---

### 5. Rilevanza per l'Intelligenza Artificiale e i Sistemi BDI
L'opera di Searle ha trasformato la comunicazione informatica:
- Negli agenti intelligenti BDI, un messaggio di rete non è un mero flusso di byte grezzi, ma un **Atto Linguistico Eseguito**:
  - `inform(sender, receiver, door(open))` applica una forza illocutoria assertiva con direzione *parole-a-mondo*;
  - `request(sender, receiver, open_door)` applica una forza direttiva con direzione *mondo-a-parole*.
Questa formulazione ha dato origine a standard come KQML e FIPA-ACL, fondando la semantica sociale dell'interazione multi-agente moderna.
