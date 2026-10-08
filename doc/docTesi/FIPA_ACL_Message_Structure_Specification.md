# FIPA ACL Message Structure Specification

**Autore:** Foundation for Intelligent Physical Agents (FIPA)  
**Anno:** 2002  
**Standard Tecnico:** FIPA Standard Document SC00061E, Ginevra, Svizzera  
**File Associato:** `FIPA_ACL_Message_Structure_Specification.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel dicembre del 2002, la Foundation for Intelligent Physical Agents (FIPA, successivamente integrata in IEEE Computer Society) rilascia la specifica formale definitiva **SC00061E** per la struttura dei messaggi nel linguaggio **FIPA ACL** (*Agent Communication Language*). Questo documento standardizza il formato universale di interscambio dati per i sistemi multi-agente aperti ed eterogenei a livello globale. Fondato sulla teoria filosofica degli Atti Linguistici (*Speech Acts*), lo standard stabilisce che la comunicazione tra agenti autonomi non può essere ridotta al semplice scambio di dati grezzi o a chiamate di procedura remota (RPC), ma deve essere espressa come un **atto comunicativo esplicito, tipizzato e dichiarativo**.

---

## 2. Struttura e Analisi Dettagliata per Sezioni della Specifica

### Sezione 1: Scope and Overview
- Scopo della specifica: definire l'insieme formale di parametri che compongono un messaggio FIPA ACL, indipendente dalla codifica concreta su filo (XML, stringhe di testo ASCII o bit-efficient encoding binario).

### Sezione 2: ACL Message Parameters (I Parametri Fondamentali)
La specifica elenca e definisce i parametri costitutivi di un messaggio FIPA ACL:
1. **`performative` (Tipo di Atto Comunicativo - Obbligatorio):**
   Denota l'intenzione pragmatica del messaggio (es. `inform`, `request`, `agree`, `refuse`, `failure`, `cfp`, `propose`, `query-if`, `query-ref`).
2. **`sender` (Mittente):** L'identificatore univoco globale dell'agente mittente (AID - *Agent Identifier*).
3. **`receiver` (Destinatari):** Un insieme non vuoto di identificatori di agenti destinatari.
4. **`reply-to`:** L'identificatore facoltativo a cui instradare le eventuali risposte.
5. **`content` (Contenuto del Messaggio):** Il payload semantico dell'atto, contenente proposizioni, azioni o descrizioni espresse in un linguaggio di contenuto dedicato.
6. **`language` (Linguaggio di Contenuto):** La sintassi utilizzata per codificare il payload (es. `fipa-sl`, `prolog`, `agentspeak`, `json`).
7. **`ontology` (Ontologia di Riferimento):** Il vocabolario semantico condiviso necessario per interpretare i simboli e i predicati presenti nel `content`.
8. **`protocol`:** Il protocollo di interazione multi-agente a cui appartiene il messaggio (es. `fipa-request`, `fipa-contract-net`, `fipa-auction`).
9. **`conversation-id`:** Un identificatore alfanumerico univoco generato dal mittente per raggruppare e correlare tutti i messaggi appartenenti alla medesima sessione di dialogo.
10. **`reply-with` e `in-reply-to`:** Token di tracciamento per implementare comunicazioni asincrone con accoppiamento richiesta-risposta (*correlation IDs*).
11. **`reply-by`:** Scadenza temporale (*deadline*) entro cui il mittente attende una risposta.

### Sezione 3: Semantics and Speech Act Foundations
- La specifica richiama la semantica degli atti illocutori: ogni performativa possiede **Condizioni di Fattibilità** (*Feasibility Preconditions*, FP) e un **Effetto Razionale** (*Rational Effect*, RE):
  - Un messaggio con performativa `inform` ha come effetto razionale che il ricevente creda nel contenuto, purché il mittente sia ritenuto affidabile;
  - Un messaggio `request` ha come effetto razionale che il ricevente adotti l'intenzione di compiere l'azione richiesta.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Struttura C++ `AclMessage`:**
   Il runtime C++ di *VESNAPRO* implementa la specifica FIPA all'interno della struct C++17 `AclMessage`:
   ```cpp
   struct AclMessage {
       Performative performative; // INFORM, REQUEST, ACHIEVE, etc.
       std::string sender;
       std::string receiver;
       Term content;
       std::string conversation_id;
       std::string in_reply_to;
   };
   ```
2. **Integrazione Trasparente con la Mailbox e gli Eventi:**
   Quando un messaggio FIPA arriva alla mailbox di un agente, il runtime *VESNAPRO* lo elabora traducendolo in un evento mentale conforme ad AgentSpeak:
   - Un `inform(fact)` genera l'evento `+fact[source(sender)]`;
   - Un `achieve(goal)` genera l'evento `+!goal[source(sender)]`.
   Questo consente agli agenti NPC in Godot 4 di cooperare e coordinare manovre tattiche rispettando lo standard FIPA internazionale.
