# Contributions to the Theory of Logic Programming

**Autori:** Krzysztof R. Apt e Maarten H. van Emden  
**Anno:** 1982  
**Rivista:** *Journal of the ACM (JACM)*, Vol. 29, Fascicolo 3, pp. 841–862  
**DOI / Link:** [10.1145/322326.322339](https://doi.org/10.1145/322326.322339)  
**File Associato:** `Contributions_to_the_Theory_of_Logic_Programming_Apt_vanEmden.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 1982, Krzysztof R. Apt e Maarten H. van Emden consolidano, estendono e perfezionano l'apparato teorico della programmazione logica aperto dal lavoro di van Emden e Kowalski del 1976. L'articolo approfondisce questioni matematiche aperte cruciali: la semantica della **negazione come fallimento** (*Negation as Failure*), il comportamento degli alberi di derivazione infiniti, la nozione di fallimento finito (*Finite Failure*), e la caratterizzazione del **massimo punto fisso** ($\text{gfp}(T_P)$) dell'operatore di conseguenza immediata.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction and Mathematical Preliminaries
- Estensione della teoria della programmazione logica attraverso la teoria dei reticoli completi (*Complete Lattices*), operatori di chiusura e punti fissi di funzioni monotone e continue.
- Definizione dell'insieme delle interpretazioni di Herbrand come il reticolo booleano completo $\langle \mathcal{P}(B_P), \subseteq, \cup, \cap, \emptyset, B_P \rangle$.

### Sezione 2: The Immediate Consequence Operator $T_P$ Revisited
- Studio approfondito della continuità dell'operatore $T_P$:
  - $T_P$ preserva i limiti di catene dirette di interpretazioni;
  - Calcolo delle potenze transfinite di $T_P$ verso l'alto ($T_P \uparrow \alpha$) e verso il basso ($T_P \downarrow \alpha$).
- Dimostrazione che per programmi a clausole definite ordinarie, il minimo punto fisso è raggiunto esattamente all'ordinale $\omega$:
  $$\text{lfp}(T_P) = T_P \uparrow \omega$$

### Sezione 3: Finite Failure and the Greatest Fixpoint ($gfp(T_P)$)
Questa è una delle sezioni più innovative del paper:
- **Il Concetto di Finite Failure:** Un goal $\leftarrow G$ fallisce finitamente se l'albero di ricerca SLD associato è finito e tutti i suoi rami terminano con un fallimento (nessuna foglia di successo).
- **Il Massimo Punto Fisso:** Apt e van Emden studiano la sequenza decrescente a partire dalla base totale:
  $$T_P \downarrow 0 = B_P, \quad T_P \downarrow (n+1) = T_P(T_P \downarrow n)$$
  e ne definiscono il limite:
  $$T_P \downarrow \omega = \bigcap_{n=0}^{\infty} T_P \downarrow n$$
- **Teorema sul Fallimento Finito:** Gli autori dimostrano che l'insieme degli atomi ground per cui esiste un albero SLD che fallisce finitamente è strettamente correlato al complemento di $T_P \downarrow \omega$, ponendo le basi teoriche per la correttezza della regola di *Negation as Failure* (Clark, 1978).

### Sezione 4: Complete Characterization of SLD-Derivations
- Classificazione rigorosa dei quattro possibili esiti di una computazione SLD:
  1. *Successo Finito:* Derivazione della clausola vuota $\Box$;
  2. *Fallimento Finito:* Albero finito senza rami di successo;
  3. *Computazione Infinita:* Rami infiniti che non terminano mai;
  4. *Fallimento Infinito:* Albero infinito che non produce mai la clausola vuota.
- Corrispondenza biunivoca tra queste classi e le proprietà algebriche delle iterazioni di $T_P$.

### Sezione 5: Soundness and Completeness Theorems
- Formulazione definitiva dei teoremi di correttezza e completezza forte per la programmazione logica definita, provando che la risposta calcolata tramite risoluzione SLD è l'unificatore più generale corretto rispetto al modello minimo di Herbrand.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Semantica della Negazione nei Contesti dei Piani:**
   In AgentSpeak(L), i contesti dei piani supportano letterali negati (es. `: not danger(X)`). L'analisi di Apt e van Emden sul *Finite Failure* giustifica la semantica operativa adottata in *VESNAPRO C++*: una credenza negata `not b` è valutata vera se e solo se la ricerca logica di `b` nella base di credenze fallisce finitamente in tempo immediato.
2. **Garanzia di Terminazione nei Tick a 60 FPS:**
   La teoria di Apt e van Emden dimostra che confinando le credenze a clausole ground o a regole non mutuamente ricorsive, la valutazione del contesto è sempre garantita terminare per fallimento finito o successo, prevenendo loop infiniti che bloccherebbero il loop grafico del videogioco.
