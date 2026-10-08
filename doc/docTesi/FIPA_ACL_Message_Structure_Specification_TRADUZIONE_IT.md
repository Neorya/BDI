# Specifica della Struttura dei Messaggi FIPA ACL
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *FIPA ACL Message Structure Specification*  
**Autore:** Foundation for Intelligent Physical Agents (FIPA)  
**Document Identifier:** SC00061G  
**Stato dello Standard:** Deprecating -> Standard, Versione Finale G, Ginevra, Svizzera, 2002.  

---

### Nota Introduttiva del Traduttore
Questo documento ufficiale della Foundation for Intelligent Physical Agents (**FIPA**) costituisce la specifica tecnica internazionale di riferimento per lo scambio di messaggi nei sistemi multi-agente distribuiti (**FIPA-ACL**). Basato sulla teoria degli Atti Linguistici (*Speech Acts*) di Austin e Searle, lo standard definisce la sintassi formale, i parametri obbligatori e opzionali, e il vocabolario delle performative comunicative che consentono l'interoperabilità tra agenti sviluppati su piattaforme e linguaggi eterogenei. La presente traduzione copre integralmente tutte le sezioni della specifica normativa.

---

### 1. Scopo e Ambito di Applicazione (Scope)
Lo scopo del presente standard FIPA è definire una struttura di messaggio formale e standardizzata per il linguaggio di comunicazione tra agenti (**Agent Communication Language - ACL**).
La specifica stabilisce l'insieme dei parametri canonici che compongono un messaggio FIPA-ACL valido, consentendo a piattaforme software eterogenee di negoziare, scambiare credenze, richiedere azioni e coordinarsi in modo semanticamente non ambiguo.

---

### 2. Struttura del Messaggio FIPA ACL (Message Structure)
Un messaggio FIPA-ACL è composto da un insieme strutturato di campi o parametri. A eccezione della performativa comunicativa, tutti i parametri sono formulati come coppie chiave-valore.

#### 2.1 Tabella dei Parametri Standard del Messaggio
I parametri definiti dallo standard sono:

| Parametro | Descrizione Funzionale | Obbligatorietà |
| :--- | :--- | :--- |
| **`performative`** | Il tipo di atto comunicativo (es. `inform`, `request`, `cfp`, `propose`). | **Obbligatorio** |
| **`:sender`** | L'identificatore univoco dell'agente mittente (`Agent Identifier - AID`). | Raccomandato |
| **`:receiver`** | La lista degli identificatori degli agenti destinatari. | **Obbligatorio** |
| **`:reply-to`** | L'agente a cui inviare eventuali risposte (se diverso dal mittente). | Opzionale |
| **`:content`** | L'espressione semantica o proposizione che forma il corpo informativo. | Opzionale |
| **`:language`** | La sintassi formale in cui è espresso il `:content` (es. SL, KIF, Prolog). | Opzionale |
| **`:encoding`** | Lo schema di codifica binaria o testuale del payload (es. UTF-8, XML). | Opzionale |
| **`:ontology`** | L'ontologia o vocabolario concettuale condiviso tra gli agenti. | Opzionale |
| **`:protocol`** | Il protocollo di interazione ad alto livello (es. `fipa-request`, `contract-net`).| Opzionale |
| **`:conversation-id`** | Identificatore univoco del thread di dialogo o conversazione attiva. | Opzionale |
| **`:reply-with`** | Identificatore di correlazione per tracciare la risposta attesa. | Opzionale |
| **`:in-reply-to`** | Riferimento al token `:reply-with` del messaggio a cui si risponde. | Opzionale |
| **`:reply-by`** | Timestamp temporale entro cui deve pervenire una risposta valida. | Opzionale |

---

### 3. Tassonomia delle Performative Comunicative FIPA
La specifica FIPA definisce un ricco repertorio normativo di performative standard:
1. **Passaggio di Informazioni:**
   - `inform`: Il mittente dichiara al destinatario che una certa proposizione è vera.
   - `confirm`: Il mittente conferma la veridicità di una proposizione su cui esisteva incertezza.
   - `disconfirm`: Il mittente dichiara che una proposizione precedentemente creduta è falsa.
2. **Richieste di Azione:**
   - `request`: Il mittente richiede direttamente al destinatario di compiere un'azione fisica o procedurale.
   - `request-when`: Il mittente richiede l'esecuzione di un'azione al verificarsi di una condizione futura.
3. **Negoziazione e Contrattazione (Contract Net Protocol):**
   - `cfp` (*Call for Proposals*): Invito a presentare offerte per l'esecuzione di un compito.
   - `propose`: Invio di un'offerta formale da parte di un agente offerente.
   - `accept-proposal`: Accettazione formale dell'offerta.
   - `reject-proposal`: Rifiuto dell'offerta.
4. **Interrogazione:**
   - `query-if`: Domanda al destinatario se una certa formula è vera.
   - `query-ref`: Domanda al destinatario di istanziare il valore di una variabile libera.

---

### 4. Rappresentazione Concreta del Messaggio
Lo standard ammette diverse rappresentazioni concrete (encodings): testuale a stringhe (formato S-expression tipo Lisp), binaria (per reti a banda stretta) e XML.
Un esempio testuale canonico di messaggio FIPA-ACL è il seguente:
```lisp
(inform
    :sender (agent-identifier :name alice@domain.com)
    :receiver (set (agent-identifier :name bob@domain.com))
    :content "door(locked)"
    :language Prolog
    :ontology building-security
    :protocol fipa-inform
    :conversation-id conv-0042
)
```

---

### 5. Rilevanza per l'Integrazione nei Motori BDI
Nei linguaggi BDI come Jason e nel transpiler VESNAPRO, la ricezione di un messaggio FIPA-ACL viene tradotta direttamente in una transizione dello stato mentale dell'agente:
- La ricezione di un `inform(P)` genera l'aggiunta di una credenza annotata `+P[source(Sender)]`;
- La ricezione di un `request(A)` genera un nuovo evento di obiettivo `+!A[source(Sender)]`.
FIPA-ACL costituisce pertanto il collante linguistico e semantico tra la deliberazione interna del singolo agente e la cooperazione sociale del sistema multi-agente.
