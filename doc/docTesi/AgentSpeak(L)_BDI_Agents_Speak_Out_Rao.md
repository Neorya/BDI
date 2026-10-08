# AgentSpeak(L): BDI Agents Speak Out in a Logical Computable Language

**Autore:** Anand S. Rao  
**Anno:** 1996  
**Atti di Conferenza:** *European Workshop on Modelling Autonomous Agents in a Multi-Agent World (MAAMAW'96)*, LNCS Vol. 1038, pp. 42–55, Springer  
**DOI / Link:** [10.1007/BFb0031845](https://doi.org/10.1007/BFb0031845)  
**File Associato:** `AgentSpeak(L)_BDI_Agents_Speak_Out_Rao.pdf`

---

## 1. Obiettivo e Tesi Principale
In questo celebre paper, Anand S. Rao colma la discrepanza fondamentale tra la teoria modale BDI (basata su logiche temporali complesse come BDI CTL*) e i sistemi implementativi pratici (quali PRS e dMARS). Rao definisce **AgentSpeak(L)**: un linguaggio logico formale, con sintassi ispirata alla programmazione logica (Prolog) e semantica operazionale esplicita, direttamente traducibile in un motore di inferenza eseguibile per agenti razionali situati.

---

## 2. Architettura e Concetti Chiave

### 2.1 Struttura Sintattica di AgentSpeak(L)
- **Credenze ($B$):** Formule atomiche senza variabili libere al momento della memorizzazione (ground o indicizzate).
- **Obiettivi ($G$):**
  - *Achievement Goals* (`!g`): L'agente vuole raggiungere uno stato in cui $g$ è vero.
  - *Test Goals* (`?g`): L'agente interroga la base di credenze per verificare se $g$ vale (con eventuale binding di variabili).
- **Piani ($P$):** Regole della forma:
  $$\text{TriggerEvent} : \text{Context} \leftarrow \text{Body}$$
  - **Triggering Event ($te$):** Addizione o cancellazione di credenze (`+b`, `-b`) o di obiettivi (`+!g`, `-!g`).
  - **Context:** Congiunzione di letterali logici valutati contro la base di credenze $B$.
  - **Body:** Sequenza di azioni di base, sub-obiettivi (`!g`, `?g`) o aggiornamenti mentali.

### 2.2 Semantica Operazionale e Funzioni di Selezione
Lo stato di configurazione di un agente AgentSpeak(L) è una tupla:
$$\langle B, E, I, A, \mathcal{S}_E, \mathcal{S}_O, \mathcal{S}_I \rangle$$
dove:
- $E$: Insieme degli eventi pendenti (interni ed esterni).
- $I$: Insieme delle intenzioni correnti (stack di piani parzialmente eseguiti).
- $A$: Azione fisica corrente inviata all'attuatore.
- **$\mathcal{S}_E$ (Event Selection Function):** Seleziona quale evento prelevare dalla coda degli eventi.
- **$\mathcal{S}_O$ (Option/Plan Selection Function):** Tra i piani applicabili il cui contesto unifica con le credenze, seleziona il piano candidato da istanziare.
- **$\mathcal{S}_I$ (Intention Selection Function):** Seleziona quale intenzione attiva eseguire nel ciclo computazionale corrente.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Specifiche Core del Transpiler:** *VESNAPRO C++* traspila precisamente i costrutti formali definiti da Rao: trigger events (`+!`, `+`, `-`), contesti valutati tramite unificazione logica e body strutturati in passi sequenziali.
2. **Deterministic Engine in C++:** Le tre funzioni di selezione ($\mathcal{S}_E, \mathcal{S}_O, \mathcal{S}_I$), che nel paper di Rao sono astratte, in *VESNAPRO C++* sono rese deterministiche, scalabili e prive di jitter temporale attraverso code circolari thread-safe e round-robin scheduler a tick costante.
