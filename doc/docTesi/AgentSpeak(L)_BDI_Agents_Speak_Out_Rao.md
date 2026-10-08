# AgentSpeak(L): BDI Agents Speak Out in a Logical Computable Language

**Autore:** Anand S. Rao  
**Anno:** 1996  
**Pubblicazione:** *European Workshop on Modelling Autonomous Agents in a Multi-Agent World (MAAMAW'96)*, Lecture Notes in Artificial Intelligence (LNAI), Vol. 1038, pp. 42–55, Springer  
**DOI / Link:** [10.1007/BFb0031845](https://doi.org/10.1007/BFb0031845)  
**File Associato:** `AgentSpeak(L)_BDI_Agents_Speak_Out_Rao.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel panorama dei sistemi multi-agente della metà degli anni '90 esisteva una profonda frattura epistemologica: da un lato, le logiche formali per agenti BDI (basate su logiche multi-modali temporali come $BDI_{CTL^*}$) offrivano definizioni assiomatiche rigorose ma soffrivano di complessità computazionale intrattabile per la deduzione automatica; dall'altro, sistemi implementativi di successo industriale come il *Procedural Reasoning System* (PRS) e *dMARS* gestivano compiti critici in tempo reale manipolando credenze, desideri e intenzioni come strutture dati imperative prive di una semantica logico-operazionale unificata.

Anand S. Rao colma questa frattura introducendo **AgentSpeak(L)**: un linguaggio di programmazione formale basato su clausole di Horn con azioni ed eventi, concepito come una formalizzazione testuale ed elegante di PRS/dMARS dotata di semantica operazionale e teoria della dimostrazione esplicita.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction
- **Il Divario Teoria/Pratica:** Rao analizza l'evoluzione delle logiche BDI (Cohen-Levesque, Rao-Georgeff, Wooldridge) e mette in risalto come la complessità del theorem-proving abbia impedito l'adozione diretta di tali logiche nei sistemi reali.
- **Assegnazione di Stati Mentali dall'Esterno (Stance Intentional):** Invece di richiedere all'agente di dimostrare formule modali internamente, AgentSpeak(L) adotta una prospettiva ingegneristica: l'agente esegue programmi logico-reattivi; l'osservatore o progettista esterno attribuisce (*ascribes*) gli atteggiamenti di credenza (lo stato attuale del database), desiderio (gli stimoli/obiettivi da raggiungere) e intenzione (i piani adottati in esecuzione).
- **Rapporto con PRS/dMARS:** AgentSpeak(L) viene formalizzato come una versione essenziale, pulita e priva di sovrastrutture grafiche di PRS e dMARS.

### Sezione 2: Agent Programs (Sintassi Formale)
La sezione introduce l'alfabeto, la grammatica e le definizioni formali del linguaggio:
- **Alfabeto:** Costanti, variabili (in maiuscolo), simboli di funzione, simboli di predicato, simboli di azione, connettivi logici ($\wedge$, $\neg$), l'operatore di achievement (`!`), il test operator (`?`), il sequenziatore (`;`) e l'implicazione di piano (`<-`).
- **Definizione 1 (Credenze):**
  - Un atomo di credenza è $b(t_1, \dots, t_n)$ con $b$ predicato e $t_i$ termini.
  - Una credenza è un atomo o una negazione ($\neg b$). Un atomo di credenza *ground* (senza variabili libere) è definito **base belief**.
- **Definizione 2 (Obiettivi):**
  - **Achievement Goal (`!g(t)`):** L'agente desidera raggiungere uno stato in cui $g(t)$ è una credenza vera.
  - **Test Goal (`?g(t)`):** L'agente interroga la base di credenze per verificare se $g(t)$ vale, con eventuale binding di variabili tramite unificazione.
- **Definizione 3 (Triggering Events):**
  - Eventi di aggiornamento credenze: addizione (`+b(t)`) e cancellazione (`-b(t)`).
  - Eventi di obiettivo: invocazione di achievement goal (`+!g(t)`), cancellazione/fallimento di goal (`-!g(t)`), e test goal (`+?g(t)`, `-?g(t)`).
- **Definizione 4 (Piani):**
  Un piano ha la struttura canonica:
  $$te : ct \leftarrow h_1 ; \dots ; h_n$$
  dove $te$ è il *triggering event*, $ct$ è il *context* (congiunzione di letterali di credenza che funge da guardia di applicabilità), e $h_1 ; \dots ; h_n$ è il *body*, composto da azioni fisiche atomiche $a(t)$, achievement goals $!g(t)$ o test goals $?g(t)$.
- **Esempio del Traffic-World:** Rao illustra la sintassi con l'esempio di un robot spazzino che deve raccogliere rifiuti su corsie stradali trafficate senza farsi investire dalle automobili, mostrando la scomposizione gerarchica dei piani.

### Sezione 3: Operational Semantics
Rao formalizza la macchina astratta di AgentSpeak(L) attraverso configurazioni di runtime e funzioni di selezione:
- **Configurazione dell'Agente:** Una tupla $\langle B, P, E, I, A, \mathcal{S}_E, \mathcal{S}_O, \mathcal{S}_I \rangle$:
  - $B$: Insieme delle credenze di base (*Belief Base*).
  - $P$: Insieme dei piani definiti dall'utente (*Plan Library*).
  - $E$: Insieme degli eventi pendenti, partizionato in eventi esterni ($E_{ext}$, derivanti dall'ambiente) ed eventi interni ($E_{int}$, generati dall'esecuzione di sotto-obiettivi).
  - $I$: Insieme delle intenzioni correnti. Ogni intenzione $i \in I$ è uno stack di sequenze di piani parzialmente istanziati: $[p_1 \ddagger \dots \ddagger p_k]$.
  - $A$: L'azione atomica correntemente selezionata per l'esecuzione fisica.
- **Funzioni di Selezione:**
  - $\mathcal{S}_E(E)$: Seleziona un evento $e$ dalla coda degli eventi pendenti.
  - $\mathcal{S}_O(T_c)$: Tra l'insieme dei piani applicabili $T_c$ (piani rilevanti il cui contesto unifica con $B$ con MGU $\theta$), seleziona il piano preferito da istanziare.
  - $\mathcal{S}_I(I)$: Seleziona l'intenzione attiva $i$ a cui dedicare il quanto di computazione corrente.
- **Algoritmo dell'Interprete (Ciclo di Ragionamento):**
  1. Ricezione percezioni ambientali e accodamento eventi in $E$;
  2. Selezione dell'evento $e = \mathcal{S}_E(E)$;
  3. Calcolo dei piani rilevanti $T_r$ (il cui trigger unifica con $e$);
  4. Calcolo dei piani applicabili $T_c$ interrogando $B$;
  5. Selezione del piano $p = \mathcal{S}_O(T_c)$;
  6. Aggiornamento delle intenzioni: se $e$ è esterno, crea un nuovo stack $i = [p]$; se $e$ è interno, spinge $p$ in cima allo stack dell'intenzione generatrice;
  7. Selezione dell'intenzione attiva $i = \mathcal{S}_I(I)$;
  8. Esecuzione del passo in cima all'intenzione: se è un'azione fisica, viene eseguita; se è un sub-goal `!g`, genera un evento interno in $E_{int}$; se è un test goal `?g`, unifica con $B$.

### Sezione 4: Proof Theory (Teoria della Dimostrazione)
- **Sistema di Transizione Etichettato:** Rao formalizza le regole di transizione $\langle B, E, I, A \rangle \longrightarrow \langle B', E', I', A' \rangle$.
- **Regole di Derivazione:**
  - *Regola Evento Esterno:* Inserimento di un nuovo piano come intenzione indipendente;
  - *Regola Sub-Goal Interno:* Sospensione del piano corrente ed espansione dello stack gerarchico;
  - *Regola Azione Fisica:* Emissione dell'azione verso l'attuatore e rimozione del comando dal corpo del piano;
  - *Regola Test Goal:* Verifica immediata contro le credenze con propagazione delle sostituzioni $\theta$ sui passi successivi.
- **Corrispondenza con la Risoluzione SLD:** Viene dimostrata l'analogia tra l'espansione dei sotto-obiettivi nei piani e la risoluzione SLD dei linguaggi logici, con la fondamentale differenza che AgentSpeak(L) non fa backtracking esaustivo ma adotta una semantica *committed-choice* adatta alla reattività dinamica.

### Sezione 5: Comparisons and Conclusion
- **Confronto con altri linguaggi per agenti:**
  - *AGENT0 (Shoham):* AGENT0 opera su regole condizionali a passo singolo senza decomposizione gerarchica di piani.
  - *PLACA (Thomas):* Estende AGENT0 con capacità di pianificazione ma manca di una semantica operazionale compatta basata su unificazione.
  - *CONGOLOG (Lespérance et al.):* Basato sul Situation Calculus di Reiter; altamente espressivo ma computazionalmente troppo oneroso per sistemi reattivi.
  - *PRS e dMARS:* AgentSpeak(L) formalizza il nucleo concettuale di PRS eliminando le dipendenze da codice Lisp/C arbitrario.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Specifiche Implementative del Transpiler:**
   Il transpiler Python (`bdi_transpiler.py`) implementa la grammatica esatta definita nella Sezione 2:
   - Parsing di atomi di credenza, achievement goal (`!`), test goal (`?`), e piani con forma canonica `Trigger : Context <- Body`.
   - Generazione di classi C++ specializzate per ciascun piano, eliminando l'interpretazione a runtime delle stringhe.
2. **Deterministic Scheduling a 60 FPS:**
   Le funzioni astratte di selezione ($\mathcal{S}_E, \mathcal{S}_O, \mathcal{S}_I$) della Sezione 3 sono implementate in C++ tramite strutture dati deterministiche a zero allocazione:
   - Coda circolare thread-safe per $E$;
   - Lookup vettoriale con indicizzazione hash per i piani rilevanti;
   - Round-robin scheduler per l'insieme delle intenzioni $I$, garantendo che ogni NPC rispetti il budget temporale (< 0.1 ms) per frame.
