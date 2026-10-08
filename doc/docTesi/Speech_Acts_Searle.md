# Speech Acts: An Essay in the Philosophy of Language

**Autore:** John R. Searle (University of California, Berkeley)  
**Anno:** 1969  
**Editore:** Cambridge University Press, Cambridge, UK  
**ISBN:** 978-0-521-09626-3  
**File Associato:** `Speech_Acts_Searle.md`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 1969, il filosofo analitico John R. Searle pubblica la sua opera più celebre e rivoluzionaria, espandendo e sistematizzando le lezioni tenute a Harvard nel 1955 dal suo maestro J. L. Austin (*How to Do Things with Words*). Searle demolisce il dogma positivista secondo cui il linguaggio umano ha come unico scopo descrivere stati di fatto del mondo valutabili come veri o falsi (*fallacia descrittiva*). Searle dimostra che **parlare una lingua significa compiere azioni nel mondo regolate da norme condivise** (*Speaking a language is engaging in a rule-governed form of behavior*). Questa teoria costituisce la base filosofica e matematica su cui poggia l'intera comunicazione tra agenti software (FIPA-ACL, KQML, AgentSpeak).

---

## 2. Struttura e Analisi Dettagliata per Capitoli dell'Opera

### Chapter 1: Methods and Scope of the Philosophy of Language
- Definizione dell'oggetto d'indagine: la teoria degli atti linguistici come parte della teoria generale dell'azione.
- La distinzione cardinale tra:
  - **Regole Regolative (Regulative Rules):** Regole che disciplinano attività la cui esistenza è indipendente dalla regola stessa (es. guidare sul lato destro della strada);
  - **Regole Costitutive (Constitutive Rules):** Regole che definiscono e creano la possibilità stessa dell'attività (es. le regole degli scacchi o del matrimonio: violare le regole non significa "giocare male", significa cessare di giocare a scacchi). Il linguaggio è interamente fondato su regole costitutive.

### Chapter 2: Expressions, Meaning, and Speech Acts
- Searle scompone ogni emissione linguistica in quattro livelli di atto distinti:
  1. *Utterance Act:* L'emissione fisica di suoni, parole o caratteri;
  2. *Propositional Act:* L'atto di fare riferimento ad oggetti e predicare proprietà ($P$);
  3. *Illocutionary Act (L'Atto Illocutorio):* L'azione pragmatica compiuta nel dire qualcosa (asserire, ordinare, promettere, scusarsi, minacciare);
  4. *Perlocutionary Act (L'Atto Perlocutorio):* L'effetto psicologico o pratico prodotto sull'ascoltatore (convincere, intimorire, persuadere).

### Chapter 3: The Structure of Illocutionary Acts (La Formula $F(P)$)
- Searle formalizza la struttura universale di qualsiasi enunciato nella celebre formula:
  $$\mathbf{Illocutionary Act} = F(P)$$
  dove $P$ è il **Contenuto Proposizionale** (*Propositional Content*, la descrizione logica del fatto o dell'azione) e $F$ è il **Dispositivo Indicatore della Forza Illocutoria** (*Illocutionary Force Indicating Device*, IFID), che specifica se la proposizione è un'affermazione, un ordine, una richiesta o una promessa.
- Esempio formale di Searle: Data la proposizione $P = \text{"Sam lascia la stanza"}$:
  - Asserzione: $\vdash(P)$ (*"Sam lascerà la stanza"*);
  - Ordine: $!(P)$ (*"Sam, lascia la stanza!"*);
  - Domanda: $?(P)$ (*"Sam lascerà la stanza?"*);
  - Promessa: $Pr(P)$ (*"Prometto che Sam lascerà la stanza"*).
  Il contenuto logico $P$ è identico in tutti e quattro i casi; ciò che cambia radicalmente è la forza illocutoria $F$.

### Chapter 3 & 4: Analysis of Speech Acts (Le 4 Condizioni Necessarie e Sufficienti)
Searle viviseziona l'atto del promettere (*Promising*), stabilendo le quattro condizioni costitutive universali per qualsiasi atto illocutorio:
1. **Propositional Content Condition (Condizione di Contenuto Proposizionale):** Specifica la natura della proposizione $P$ (es. per una promessa, $P$ deve riguardare un'azione futura compiuta dal parlante);
2. **Preparatory Conditions (Condizioni Preparatorie):** Le credenze del parlante sulle capacità e preferenze dell'ascoltatore (es. il parlante crede che l'ascoltatore preferisca che l'azione venga compiuta);
3. **Sincerity Condition (Condizione di Sincerità):** Lo stato psicologico/epistemico del parlante (es. per una promessa, il parlante ha l'intenzione sincera di compiere l'azione; per un'asserzione, crede che la proposizione sia vera);
4. **Essential Condition (Condizione Essenziale):** La regola costitutiva che definisce l'atto: l'emissione dell'enunciato impegna il parlante a compiere l'azione designata.

### Chapter 5: Taxonomy of Illocutionary Acts (Le 5 Classi di Searle)
Searle classifica tutti i possibili atti linguistici in cinque categorie esaustive:
- **Assertives (Assertivi):** Impegnano il parlante alla verità della proposizione (asserire, descrivere, concludere). Direzione di adattamento: *Parole a Mondo* ($\downarrow$);
- **Directives (Direttivi):** Tentativi di far compiere un'azione all'ascoltatore (ordinare, richiedere, supplicare). Direzione di adattamento: *Mondo a Parole* ($\uparrow$);
- **Commissives (Commissivi):** Impegnano il parlante a un'azione futura (promettere, giurare, minacciare). Direzione di adattamento: *Mondo a Parole* ($\uparrow$);
- **Expressives (Espressivi):** Esprimono uno stato d'animo psicologico (ringraziare, scusarsi, congratularsi);
- **Declarations (Dichiarativi):** Mutano istantaneamente la realtà istituzionale per il fatto stesso di essere pronunciati (nominare, dichiarare guerra, battezzare). Direzione di adattamento: *Doppia* ($\updownarrow$).

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Fondamento Filosofico di FIPA-ACL e AgentSpeak:**
   Tutta la messaggistica multi-agente in *VESNAPRO C++* poggia direttamente sulla formula $F(P)$ e sulle cinque categorie di Searle:
   - La performativa `tell` di AgentSpeak è un atto **Assertivo** $\vdash(P)$;
   - La performativa `achieve` è un atto **Direttivo** $!(P)$;
   - La risposta `agree` è un atto **Commissivo** $Pr(P)$.
2. **Implementazione nel Runtime C++:**
   La struct `AclMessage` di *VESNAPRO* scompone il pacchetto esattamente secondo Searle: il campo `performative` memorizza la forza illocutoria $F$, mentre il campo `content` memorizza il termine proposizionale $P$. Al momento della ricezione, il runtime usa la semantica di Searle per mappare la forza illocutoria sul corrispondente aggiornamento epistemico (aggiunta di credenze o adozione di obiettivi).
