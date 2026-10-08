# Contributi alla Teoria della Programmazione Logica
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Contributions to the Theory of Logic Programming*  
**Autori:** Krzysztof R. Apt e Maarten H. van Emden  
**Affiliazioni:** Erasmus University Rotterdam (Paesi Bassi) e University of Waterloo (Canada)  
**Pubblicazione:** *Journal of the ACM (JACM)*, Vol. 29, No. 3, pp. 841–862, Luglio 1982.  
**DOI:** 10.1145/322326.322339  

---

### Nota Introduttiva del Traduttore
Questo fondamentale articolo di Krzysztof Apt e Maarten van Emden estende e completa l'analisi semantica introdotta da van Emden e Kowalski nel 1976. Apt e van Emden studiano in profondità il comportamento dei programmi logici rispetto al **fallimento finito** (*finite failure*) e alla **negazione come fallimento** (NAF - *Negation as Failure*), analizzando le potenze transfinite dell'operatore $T_P$, il Massimo Punto Fisso ($\text{gfp}(T_P)$) e la completezza delle computazioni che non terminano o falliscono.

---

### Abstract
La teoria della programmazione logica ha tradizionalmente caratterizzato il successo dei programmi mediante il minimo punto fisso dell'operatore $T_P$. Tuttavia, la comprensione del fallimento finito e dell'assunzione di mondo chiuso (*Closed World Assumption*, CWA) richiede uno studio approfondito della teoria dei punti fissi oltre l'ordinale $\omega$. In questo articolo estendiamo la teoria di van Emden-Kowalski definendo le iterazioni discendenti di $T_P$, dimostriamo che $T_P \downarrow \omega$ può differire strettamente dal massimo punto fisso $\text{gfp}(T_P)$ e caratterizziamo l'insieme di fallimento finito (*finite failure set*) come il complemento esatto di $T_P \downarrow \omega$.

---

### 1. Introduzione e Motivazione (Introduction)
Nei sistemi reali di programmazione logica e nei motori inferenziali per basi di conoscenza ed agenti BDI, non è sufficiente sapere quali fatti possono essere dimostrati veri; è essenziale sapere come interpretare una dimostrazione che **fallisce**:
- Se un obiettivo $\leftarrow G$ fallisce esaurendo tutte le possibili ramificazioni dell'albero di ricerca in un numero finito di passi, possiamo concludere che $\neg G$ è vero?
Questa regola procedurale, introdotta euristicamente da Clark (1978) con il nome di *Negation as Failure*, richiede una rigorosa controparte algebrica e modellistica. Apt e van Emden si prefiggono di fornire tale fondamento attraverso l'analisi dei punti fissi massimi e delle iterazioni ordinali.

---

### 2. Le Iterazioni Transfinite dell'Operatore $T_P$
Sia $T_P: \mathcal{P}(B_P) \to \mathcal{P}(B_P)$ l'operatore di conseguenza immediata. Apt e van Emden formalizzano la doppia gerarchia di potenze dell'operatore:

#### 2.1 Iterazione Ascendente (Dall'Insieme Vuoto)
$$T_P \uparrow 0 = \emptyset$$
$$T_P \uparrow (\alpha + 1) = T_P(T_P \uparrow \alpha)$$
$$T_P \uparrow \lambda = \bigcup_{\alpha < \lambda} T_P \uparrow \alpha \quad (\text{per ordinali limite } \lambda)$$
Poiché $T_P$ è continuo, l'iterazione ascendente raggiunge il suo minimo punto fisso all'ordinale $\omega$:
$$\text{lfp}(T_P) = T_P \uparrow \omega$$

#### 2.2 Iterazione Discendente (Dalla Base di Herbrand Totale)
$$T_P \downarrow 0 = B_P$$
$$T_P \downarrow (\alpha + 1) = T_P(T_P \downarrow \alpha)$$
$$T_P \downarrow \lambda = \bigcap_{\alpha < \lambda} T_P \downarrow \alpha \quad (\text{per ordinali limite } \lambda)$$

---

### 3. La Discrepanza tra $T_P \downarrow \omega$ e $\text{gfp}(T_P)$
Apt e van Emden evidenziano una fondamentale asimmetria topologica:
- Mentre $T_P$ è sempre continuo rispetto all'unione di catene crescenti (continuità di Scott), esso **non è in generale continuo rispetto all'intersezione di catene decrescenti**.
- Di conseguenza, l'intersezione finita $T_P \downarrow \omega = \bigcap_{n < \omega} T_P \downarrow n$ **non coincide necessariamente** con il massimo punto fisso $\text{gfp}(T_P)$.
- Gli autori presentano eleganti controesempi formali in cui la catena decrescente continua a restringersi strettamente per ordinali transfiniti superiori ($\omega + 1, \dots$), stabilizzandosi solo a $\omega^2$ o oltre.

---

### 4. Il Set di Fallimento Finito (Finite Failure Set)
Apt e van Emden collegano questa proprietà algebrica alla semantica procedurale:
- Definiamo l'**Insieme di Fallimento Finito** $\mathcal{F}_P$ come l'insieme degli atomi ground $A \in B_P$ per cui esiste un albero SLD completo per la query $\leftarrow A$ che è **finito** e non contiene alcun ramo di successo (tutti i rami terminano con fallimento per unificazione impossibile).
- **Teorema di Correttezza e Completezza del Fallimento Finito:**
  $$\mathcal{F}_P = B_P \setminus (T_P \downarrow \omega)$$
  Un atomo appartiene all'insieme di fallimento finito se e solo se viene escluso dopo un numero finito $k$ di iterazioni discendenti di $T_P$.

---

### 5. Rilevanza per i Sistemi ad Agenti BDI
Questo risultato stabilisce i limiti teorici della negazione logica utilizzata nei linguaggi BDI come AgentSpeak(L) e Jason:
- Quando un agente verifica una precondizione di contesto negata `not bel(...)`, la semantica si basa sull'ipotesi di mondo chiuso e sul fallimento finito.
- Il teorema di Apt e van Emden assicura che se la base di credenze non cicla all'infinito su clausole ricorsive non protette, la verifica del fallimento di una credenza è logicamente corretta e decidibile in un tempo finito.
