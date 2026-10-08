# Speech Acts: An Essay in the Philosophy of Language

**Autore:** John R. Searle  
**Anno:** 1969  
**Editore:** Cambridge University Press  
**ISBN:** 978-0-521-09626-3

---

## 1. Obiettivo e Tesi Principale
In quest'opera monumentale della filosofia analitica e del linguaggio, John R. Searle formalizza ed espande la teoria degli **Atti Linguistici** (*Speech Acts*) inaugurata da J. L. Austin (*How to Do Things with Words*). Searle sostiene che parlare una lingua significa compiere atti governati da regole (*speech acts as rule-governed behavior*). La comunicazione umana non consiste semplicemente nel trasmettere informazioni vere o false, ma nel compiere azioni nel mondo (promettere, ordinare, asserire, ringraziare) che alterano lo stato sociale ed epistemico degli interlocutori.

---

## 2. Architettura e Concetti Chiave

### 2.1 I Quattro Livelli dell'Atto Linguistico
Searle scompone ogni enunciato in quattro dimensioni costitutive:
1. **Atto Fonetico / Utterance Act:** L'atto fisico di emettere suoni, parole o scrivere caratteri;
2. **Atto Proposizionale:** L'atto di fare riferimento a entità e predicare proprietà su di esse ($P$);
3. **Atto Illocutorio (Illocutionary Act):** La forza pragmatica dell'enunciato (es. asserire, comandare, domandare, promettere). Ha la forma $F(P)$, dove $F$ è la forza illocutoria e $P$ il contenuto proposizionale;
4. **Atto Perlocutorio (Perlocutionary Act):** L'effetto psicologico o comportamentale causato sull'ascoltatore (es. convincere, spaventare, persuadere).

### 2.2 Tassonomia degli Atti Illocutori
Searle categorizza gli atti illocutori in cinque classi fondamentali:
- **Assertivi (Assertives):** Impegnano il parlante alla verità della proposizione (es. asserire, dichiarare);
- **Direttivi (Directives):** Tentativi del parlante di far compiere un'azione all'ascoltatore (es. ordinare, richiedere);
- **Commissivi (Commissives):** Impegnano il parlante a un'azione futura (es. promettere, garantire);
- **Espressivi (Expressives):** Esprimono uno stato psicologico (es. ringraziare, scusarsi);
- **Dichiarativi (Declarations):** Alterano istantaneamente lo stato istituzionale del mondo per il solo fatto di essere pronunciati (es. battezzare, dichiarare guerra, nominare).

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Il Fondamento Filosofico di FIPA-ACL e Jason:** L'intero standard di comunicazione multi-agente FIPA-ACL e i messaggi AgentSpeak derivano direttamente dalla tassonomia $F(P)$ di Searle:
   - `inform(content)` è un atto Assertivo;
   - `request(action)` e `achieve(goal)` sono atti Direttivi;
   - `agree` e `propose` sono atti Commissivi.
2. **Implementazione nel Runtime VESNAPRO C++:** La classificazione di Searle è alla base della gestione dei messaggi in *VESNAPRO*: ogni messaggio ricevuto genera un evento mentale proporzionale alla sua forza illocutoria, integrando la filosofia del linguaggio direttamente nel loop computazionale C++.
