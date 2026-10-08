# A Machine-Oriented Logic Based on the Resolution Principle

**Autore:** J. Alan Robinson  
**Anno:** 1965  
**Rivista:** *Journal of the ACM (JACM)*, Vol. 12, Fascicolo 1, pp. 23–41  
**DOI / Link:** [10.1145/321250.321253](https://doi.org/10.1145/321250.321253)  
**File Associato:** `A_Machine-Oriented_Logic_Based_on_the_Resolution_Principle_Robinson.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 1965, J. Alan Robinson pubblica questo straordinario capolavoro fondativo dell'informatica teorica e del ragionamento automatico. Prima di questo lavoro, i tentativi di automatizzare la dimostrazione di teoremi nella logica dei predicati del primo ordine (come i metodi basati sul teorema di Herbrand e le procedure di Gilmore o Davis-Putnam) soffrivano di una paralisi combinatoria intrattabile: generavano un numero esponenziale di istanze proposizionali ground prima di verificare l'insoddisfacibilità. Robinson supera radicalmente questo limite introducendo una singola regola di inferenza automatizzabile: il **Principio di Risoluzione**, congiunto al primo algoritmo formale per calcolare l'**Unificatore Più Generale (MGU)**.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction
- **La Crisi delle Tecniche di Herbrand Precedenti:** Robinson ripercorre i limiti delle tecniche di espansione dell'universo di Herbrand: l'esplosione combinatoria delle istanze *ground* rendeva impossibile dimostrare teoremi anche banali.
- **La Visione Machine-Oriented:** L'obiettivo dichiarato è definire una logica specificamente progettata per essere eseguita da calcolatori elettronici, priva di assiomi complessi e basata su un'unica regola di inferenza uniforme operante direttamente su formule con variabili quantificate.

### Sezione 2: Formal Preliminaries
- **Sintassi Clausale:** Definizione di costanti, variabili, funzioni, predicati e letterali (atomi o atomi negati).
- **Forma Normale a Clausole (Clausal Form):** Una clausola è una disgiunzione finita di letterali ($L_1 \lor \dots \lor L_k$). Un insieme di clausole $S$ rappresenta la loro congiunzione logica (Forma Normale Congiuntiva skolemizzata, CNF).
- **Sostituzioni ($\theta$):** Un insieme finito di coppie variabile-termine $\theta = \{v_1 \mapsto t_1, \dots, v_n \mapsto t_n\}$ dove nessuna variabile $v_i$ compare nei rispettivi termini $t_i$.
- **Composizione di Sostituzioni:** Definizione algebrica dell'operatore associativo di composizione $\theta \circ \lambda$.

### Sezione 3: Saturation Procedures
- Analisi delle procedure classiche che enumerano l'universo di Herbrand per saturazione progressiva di insiemi proposizionali.
- Dimostrazione che la complessità cresce come torre di esponenziali, motivando la necessità di istanziare variabili solo "al bisogno" (*on demand*) mediante accoppiamento guidato dai letterali.

### Sezione 4: The Resolution Theorems and the Basic Lemma
- **Risoluzione Proposizionale:** Dati due clausole $C_1 = A \lor L$ e $C_2 = B \lor \neg L$, la regola di risoluzione cancella il letterale complementare e genera il **risolvente**:
  $$R(C_1, C_2) = A \lor B$$
- **The Basic Lemma:** Robinson prova la correttezza (*soundness*) della risoluzione: qualsiasi modello che soddisfa simultaneamente $C_1$ e $C_2$ soddisfa necessariamente il risolvente $R(C_1, C_2)$.
- **Correttezza e Completezza Proposizionale:** Se un insieme di clausole proposizionali è insoddisfacibile, è sempre possibile derivare la clausola vuota ($\Box$) mediante un numero finito di passi di risoluzione.

### Sezione 5: Substitution, Unification, and Resolution
Questa è la sezione centrale e storicamente rivoluzionaria dell'opera:
- **Definizione di Unificatore:** Dati due termini o letterali $E_1$ e $E_2$, una sostituzione $\sigma$ è un unificatore se $E_1\sigma = E_2\sigma$.
- **Most General Unifier (MGU):** $\sigma$ è un MGU se per ogni altro unificatore $\theta$ esiste una sostituzione $\gamma$ tale che $\theta = \sigma \circ \gamma$.
- **L'Algoritmo di Unificazione di Robinson:**
  1. Inizializza $\sigma_0 = \emptyset$ e $k = 0$;
  2. Se $E_1\sigma_k = E_2\sigma_k$, restituisci $\sigma_k$ (MGU trovato);
  3. Altrimenti, individua il **Disagreement Set** $D_k$ (la prima posizione di disaccordo sintattico scandendo le espressioni da sinistra a destra);
  4. Se in $D_k$ esistono una variabile $v$ e un termine $t$ tale che $v$ non compaia in $t$ (**Occur-Check**):
     - Poni $\sigma_{k+1} = \sigma_k \circ \{v \mapsto t\}$, incrementa $k$ e torna al passo 2;
  5. Altrimenti, l'unificazione fallisce: i termini non sono unificabili.
- **Teorema di Unificazione di Robinson:** Dimostrazione formale che l'algoritmo termina sempre e, se le espressioni sono unificabili, trova un MGU unico a meno di ridenominazione di variabili.

### Sezione 6: The Resolution Principle: Refutations
- **La Regola di Risoluzione del Primo Ordine:**
  Date due clausole $C_1 = A \lor L_1$ e $C_2 = B \lor L_2$, se esiste un MGU $\sigma$ per $L_1$ e $\neg L_2$ (cioè $L_1\sigma = \neg L_2\sigma$), allora il risolvente del primo ordine è:
  $$R(C_1, C_2) = (A \lor B)\sigma$$
- **Teorema di Completezza per Confutazione (Refutation Completeness):** Un insieme di clausole del primo ordine $S$ è insoddisfacibile se e solo se esiste una deduzione per risoluzione della clausola vuota $\Box$ da $S$.

### Sezione 7: Refutation Procedures and Search Principles
- Esame delle strategie di controllo per esplorare lo spazio delle deduzioni: risoluzione per livelli (*breadth-first*), strategie di cancellazione delle clausole ridondanti (tautologie e clausole sussunte).

### Sezione 8: Summary and Extensions
- Sintesi dei risultati e prospettive di estensione all'uguaglianza e a teorie con simboli vincolati.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Cuore dell'Inferenza Logica:** L'algoritmo di unificazione di Robinson è l'antenato diretto del pattern matching di *VESNAPRO C++*. Quando un evento (`+!navigate(target)`) deve attivare un piano (`+!navigate(Dest) : is_valid(Dest) <- ...`), il runtime deve risolvere un problema di unificazione calcolando l'MGU.
2. **Superamento dell'Occur-Check Esponenziale:** Robinson descrive un algoritmo che copia e riscrive le stringhe per intero, con complessità nel caso pessimo esponenziale. Nel nostro motore C++, l'algoritmo di Robinson viene sostituito da un risolutore su grafi ad array contigui e Disjoint-Set (Tarjan), che abbatte la complessità a tempo quasi-lineare senza riscritture distruttive della memoria.
