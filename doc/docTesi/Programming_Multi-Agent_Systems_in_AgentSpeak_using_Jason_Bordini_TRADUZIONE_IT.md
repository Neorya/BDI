# Programming Multi-Agent Systems in AgentSpeak using Jason
**Autori:** Rafael H. Bordini, Jomi Fred Hübner, Michael Wooldridge  
**Anno:** 2007  
**Editore:** John Wiley & Sons, Ltd  
**Titolo Originale:** *Programming Multi-Agent Systems in AgentSpeak using Jason*  
**Traduzione Integrale e Fedele dei Capitoli Cardine ad Uso Accademico**

---

## 1. Introduzione ad AgentSpeak(L) ed alla Piattaforma Jason

*Programming Multi-Agent Systems in AgentSpeak using Jason* rappresenta il manuale e trattato di riferimento mondiale per la programmazione pratica di sistemi multi-agente basati sul formalismo logico BDI. Il volume formalizza la sintassi estesa di AgentSpeak implementata dall'interprete Jason, le annotazioni logiche dei termini, le azioni interne, le regole di inferenza e la cooperazione sociale mediante la semantica dei messaggi FIPA-ACL.

---

## 2. Sintassi Estesa dei Piani e Struttura dei Dati in Jason

### 2.1 Struttura Formale di un Piano
Un piano in Jason possiede la forma generale:
$$\text{trigger} : \text{context} \leftarrow \text{body}.$$
- **Triggering Event (Evento Scatenante)**: Determina quando il piano deve essere considerato.
  - Aggiunta/Cancellazione di credenza: `+belief(X)`, `-belief(X)`
  - Aggiunta/Cancellazione di obiettivo di raggiungimento: `+!achieve_goal(X)`, `-!achieve_goal(X)`
  - Aggiunta/Cancellazione di obiettivo di test: `+?test_goal(X)`, `-?test_goal(X)`
- **Context (Guardia di Contesto)**: Una congiunzione/disgiunzione di formule logiche di primo ordine valutate rispetto alla base di credenze correnti. Solo i piani il cui contesto valuta a Vero (con relativo unificatore $\theta$) sono dichiarati *applicabili*.
- **Body (Corpo Procedurale)**: Una sequenza ordinata di passi esecutivi separati da punto e virgola `;`:
  - Azioni fisiche nell'ambiente: `act(X)`
  - Sub-goal dichiarativi: `!subgoal(Y)`
  - Test goals: `?check(Z)`
  - Operazioni mentali di addizione/rimozione credenze: `+new_fact`, `-old_fact`

### 2.2 Annotazioni dei Termini e Fonti di Conoscenza
In Jason, ogni predicato o termine può essere arricchito con un elenco di annotazioni racchiuse tra parentesi quadre:
$$\text{predicato}(arg_1, \dots, arg_n)[ann_1, \dots, ann_k]$$
La sorgente informativa standard di una credenza viene sempre tracciata tramite l'annotazione speciale `source(...)`:
- `enemy_spotted(id)[source(percept)]`: Informazione acquisita direttamente dai sensori fisici.
- `enemy_spotted(id)[source(agent_bob)]`: Informazione trasmessa tramite un messaggio da un altro agente.
- `enemy_spotted(id)[source(self)]`: Conoscenza inferita internamente dall'agente mediante pianificazione mentale.

---

## 3. Il Ciclo di Esecuzione Operazionale di Jason

Il runtime di Jason esegue continuativamente un ciclo di ragionamento a 10 stadi:
1. **Percezione**: Acquisizione dell'insieme di precetti sensoriali dall'ambiente.
2. **Aggiornamento Credenze**: Modifica della base di credenze ($BU$) e generazione dei corrispondenti eventi percettivi esterni.
3. **Selezione Evento ($S_{\mathcal{E}}$)**: Estrazione di un evento dalla coda $\mathcal{E}$.
4. **Ricerca Piani Rilevanti**: Unificazione sintattica dell'evento con la libreria di piani $\Pi$.
5. **Valutazione del Contesto**: Interrogazione della base di credenze per verificare quali piani rilevanti hanno contesto soddisfatto, generando i piani *applicabili*.
6. **Selezione Piano ($S_{\mathcal{O}}$)**: Scelta del piano vincente tra i candidati applicabili.
7. **Creazione/Estensione Intenzione**: Se l'evento era esterno, alloca un nuovo stack di intenzione in $\mathcal{I}$; se era un sotto-obiettivo interno, accoda il piano in cima all'intenzione esistente.
8. **Selezione Intenzione ($S_{\mathcal{I}}$)**: Scelta dell'intenzione da eseguire nel ciclo corrente.
9. **Esecuzione Passo di Piano**: Esecuzione del primo elemento del corpo del piano selezionato (azione, sub-goal, operazione mentale).
10. **Generazione Effetti / Azioni**: Invio delle azioni fisiche al buffer dell'ambiente e rimozione dei sub-goal completati.

---

## 4. Comunicazione Multi-Agente e Atti Linguistici
Jason implementa la comunicazione inter-agente nativa tramite l'azione interna `.send`:
$$.send(\text{destinatario}, \text{performative}, \text{contenuto})$$
I performativi FIPA supportati includono:
- `tell`: Informa il destinatario che il contenuto è vero (genera `+content[source(sender)]`).
- `achieve`: Richiede al destinatario di adottare il contenuto come obiettivo (genera `+!content[source(sender)]`).
- `askOne`: Interroga il destinatario per estrarre la prima istanza unificabile del predicato.

---

## 5. Rilevanza Architetturale per il Nostro Transpiler BDI C++
Il nostro compilatore transpilatore prende la semantica formale di Jason come specifica d'oro (*Golden Reference*):
- La sintassi dei piani con trigger, contesto e corpo viene parsata tramite il nostro frontend in Python/Lark.
- Le annotazioni (`source(...)`) sono modellate nella struct `bdi::Belief` del runtime C++ come bitmask e hash veloci.
- Il ciclo a 10 passi viene eseguito nativamente in C++ con allocatori di memoria contigui a 64 byte, garantendo piena conformità semantica a Jason con velocità di esecuzione ordini di grandezza superiori.
