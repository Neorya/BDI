# FIPA ACL Message Structure Specification

**Autore:** Foundation for Intelligent Physical Agents (FIPA)  
**Anno:** 2002  
**Standard Tecnico:** FIPA Standard Document SC00061E  
**File Associato:** `FIPA_ACL_Message_Structure_Specification.pdf`

---

## 1. Obiettivo e Tesi Principale
Questa specifica definisce lo standard architetturale internazionale per la struttura dei messaggi scambiati tra agenti software autonomi tramite il linguaggio **FIPA ACL** (*Agent Communication Language*). Fondato sulla teoria filosofica e linguistica degli atti linguistici (*Speech Acts* di Austin e Searle), lo standard prescrive che ogni messaggio multi-agente debba possedere una forma esplicita, strutturata e dichiarativa che ne dichiari inequivocabilmente l'intento comunicativo (*performative*).

---

## 2. Architettura e Concetti Chiave

### 2.1 I Campi Obbligatori e Opzionali del Messaggio
La specifica stabilisce i parametri costitutivi di un messaggio FIPA ACL:
- **`performative` (Tipo di Atto Linguistico):** Identificatore semantico dell'azione (es. `inform`, `request`, `agree`, `refuse`, `failure`, `cfp`, `propose`).
- **`sender`:** L'identificatore univoco (AID) dell'agente mittente.
- **`receiver`:** Lista di identificatori (AID) dei destinatari.
- **`content`:** Il carico utile (*payload*) del messaggio, espresso in un linguaggio di contenuto (es. formule logiche, predicati o stringhe strutturate).
- **`language`:** Specifica del linguaggio di codifica del contenuto (es. `prolog`, `agentspeak`, `fipa-sl`).
- **`ontology`:** Vocabolario semantico condiviso per interpretare i concetti contenuti nel messaggio.
- **`conversation-id`:** Identificatore di sessione per correlare messaggi correlati in un protocollo multi-passo.
- **`reply-with` / `in-reply-to`:** Token di tracciamento per sincronizzare risposte e richieste asincrone.

### 2.2 Semantica Pragmatica degli Atti Comunicativi
Un messaggio non è un semplice pacchetto di rete, ma una transizione epistemica:
- Un messaggio con performativa `inform` comunica al destinatario che il mittente crede nella proposizione del contenuto.
- Un messaggio `request` sollecita il destinatario a impegnarsi nel perseguire un'azione o un obiettivo.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Modulo di Comunicazione Inter-Agente:** Il runtime C++ di *VESNAPRO* implementa una struct compatta `AclMessage` conforme allo standard FIPA:
   ```cpp
   struct AclMessage {
       Performative type; // INFORM, REQUEST, ACHIEVE, etc.
       std::string sender;
       std::string receiver;
       Term content;
       std::string conversation_id;
   };
   ```
2. **Generazione di Eventi Mentali:** Quando un messaggio viene recapitato alla mailbox di un agente, il runtime lo converte deterministicamente in un evento AgentSpeak (es. `+!goal[source(sender)]` o `+belief[source(sender)]`), integrando la comunicazione multi-agente nel ciclo di selezione dei piani.
