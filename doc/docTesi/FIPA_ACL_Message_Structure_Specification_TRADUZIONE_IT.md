# FIPA ACL Message Structure Specification
**Organizzazione:** Foundation for Intelligent Physical Agents (FIPA)  
**Data di Pubblicazione:** 3 Dicembre 2002  
**Identificatore Documento:** SC00061G  
**Stato dello Standard:** Standard Normativo  
**Titolo Originale:** *FIPA ACL Message Structure Specification*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## 1. Ambito e Obiettivi dello Standard

La presente specifica formale definisce la struttura sintattica e il modello concettuale dei messaggi scambiati tra agenti software conformi allo standard **FIPA ACL** (*Agent Communication Language*). L'obiettivo primario di FIPA è garantire l'interoperabilità semantica tra agenti eterogenei, operanti su piattaforme hardware, sistemi operativi e linguaggi di programmazione differenti, fondando la comunicazione sulla teoria formale degli atti linguistici (*Speech Act Theory*).

---

## 2. La Struttura dei Parametri del Messaggio FIPA ACL

Un messaggio FIPA ACL è formalmente una collezione di parametri nominali tipizzati. Nessun parametro singolo è obbligatorio a priori ad eccezione del performativo comunicativo (*communicative act*), ma la presenza combinata di specifici parametri garantisce l'efficacia pragmatica dell'interazione.

### 2.1 I Parametri Fondamentali
1. **`performative` (Tipo di Atto Comunicativo - Obbligatorio)**: Denota l'intenzione illocutoria dell'agente mittente (ad es. `inform`, `request`, `agree`, `refuse`, `cfp`, `propose`).
2. **`sender` (Mittente)**: L'identificatore univoco globale dell'agente che genera il messaggio (`Agent Identifier - AID`).
3. **`receiver` (Destinatari)**: Una sequenza non vuota di AID rappresentanti gli agenti a cui il messaggio è destinato.
4. **`reply-to` (Indirizzo di Risposta)**: AID opzionale a cui indirizzare le risposte future in una conversazione, utile per la delega di compiti.
5. **`content` (Contenuto del Messaggio)**: La proposizione o l'azione oggetto dell'atto comunicativo, espressa nel linguaggio di contenuto prescelto.
6. **`language` (Linguaggio di Contenuto)**: Specifica il formalismo logico o la sintassi impiegata nel campo `content` (ad es. `fipa-sl`, `prolog`, `kif`, `json`, `xml`).
7. **`encoding` (Codifica Dati)**: La codifica binaria o testuale del contenuto (es. `utf-8`, `base64`).
8. **`ontology` (Ontologia di Riferimento)**: L'identificatore ontologico che fornisce il vocabolario concettuale e le relazioni semantiche per interpretare i simboli presenti nel contenuto.
9. **`protocol` (Protocollo di Interazione)**: Il protocollo formale multi-turno a cui appartiene il messaggio (ad es. `fipa-request`, `fipa-contract-net`, `fipa-auction-english`).
10. **`conversation-id` (ID di Conversazione)**: Una stringa alfanumerica univoca creata dal mittente per correlare tutti i messaggi appartenenti al medesimo flusso dialogico.
11. **`reply-with` (Token di Risposta Attesa)**: Un token temporaneo generato dal mittente affinché la controparte lo includa nel campo `in-reply-to` della risposta diretta.
12. **`in-reply-to` (Riferimento a Messaggio Precedente)**: Identificatore che mappa la risposta al corrispondente `reply-with` originario.
13. **`reply-by` (Tempo Limite di Risposta - Deadline)**: Timestamp ISO indicante la scadenza temporale oltre la quale il messaggio di risposta sarà considerato nullo o rifiutato.

---

## 3. Tassonomia dei Performativi Comunicativi Fondamentali

La libreria degli atti comunicativi FIPA include oltre 20 performativi rigorosamente definiti in termini di precondizioni di fattibilità (*Feasibility Preconditions - FP*) ed effetto razionale atteso (*Rational Effect - RE*):

### 3.1 Scambio di Informazione e Credenze
- **`inform`**: Il mittente asserisce che una proposizione è vera.
  - FP: Il mittente crede nella verità della proposizione $B_i \phi$ e non crede che il destinatario già lo sappia.
  - RE: Il destinatario acquisisce la credenza $B_j \phi$.
- **`inform-if`**: Il mittente informa se una data proposizione sia vera o falsa.
- **`query-if`**: Il mittente interroga il destinatario chiedendo se una specifica proposizione sia vera.
- **`query-ref`**: Il mittente richiede il valore o l'identità che soddisfa una determinata espressione referenziale.

### 3.2 Richiesta di Azioni e Cooperazione
- **`request`**: Il mittente richiede al destinatario di eseguire una specifica azione.
  - FP: Il mittente desidera l'azione e crede che il destinatario abbia la capacità di eseguirla.
  - RE: Il destinatario esegue l'azione richiesta.
- **`agree`**: Il destinatario accetta formalmente di eseguire l'azione richiesta in una precedente `request`.
- **`refuse`**: Il destinatario rifiuta motivatamente l'esecuzione dell'azione richiesta (es. per precondizioni non soddisfatte o conflitto di scopi).

### 3.3 Negoziazione e Contrattazione (Contract Net Protocol)
- **`cfp` (Call for Proposals)**: Il manager indice una gara d'appalto per l'esecuzione di un compito, specificando i vincoli di progetto.
- **`propose`**: L'appaltatore invia una proposta formale con costo, tempo di consegna e parametri di qualità.
- **`accept-proposal`**: Il manager accetta la proposta vincente dell'appaltatore.
- **`reject-proposal`**: Il manager scarta le proposte non selezionate.

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
Nel nostro framework transpiler:
1. **Serializzazione Compatta Zero-Allocation**: Invece di manipolare pesanti stringhe di testo FIPA ad albero (come nei parser XML/Lisp FIPA legacy), il nostro runtime C++ modella i messaggi FIPA tramite struct con campi enumerati a 16 bit e identificatori di conversazione a 64 bit (`uint64_t conv_id`).
2. **Reattività dei Messaggi**: L'arrivo di un messaggio FIPA `inform` genera direttamente un evento percettivo interno `+belief[source(sender)]` che si inserisce nel ring-buffer delle credenze dell'agente con latenza a livello di frazioni di microsecondo.
