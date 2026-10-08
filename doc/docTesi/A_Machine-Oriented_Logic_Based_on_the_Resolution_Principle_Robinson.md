# A Machine-Oriented Logic Based on the Resolution Principle

**Autore:** J. Alan Robinson  
**Anno:** 1965  
**Rivista:** *Journal of the ACM (JACM)*, Vol. 12, Fascicolo 1, pp. 23–41  
**DOI / Link:** [10.1145/321250.321253](https://doi.org/10.1145/321250.321253)  
**File Associato:** `A_Machine-Oriented_Logic_Based_on_the_Resolution_Principle_Robinson.pdf`

---

## 1. Obiettivo e Tesi Principale
Questo è il paper seminale che ha fondato la logica computazionale e il ragionamento automatico moderno. J. Alan Robinson introduce il **Principio di Risoluzione** (*Resolution Principle*) insieme all'**Algoritmo di Unificazione Più Generale** (*Most General Unifier*, MGU), dimostrando che il problema della deduzione automatica nella logica del primo ordine può essere ridotto a una singola regola di inferenza operante su formule in forma a clausole (*Clausal Normal Form*).

---

## 2. Architettura e Concetti Chiave

### 2.1 Il Principio di Risoluzione per la Logica Proposizionale e del Primo Ordine
Data una coppia di clausole $C_1 = L_1 \lor A$ e $C_2 = L_2 \lor B$, dove $L_1$ e $L_2$ sono letterali complementari ($L_1 = \neg L_2$), la regola di risoluzione proposizionale deduce il risolvente:
$$\frac{L_1 \lor A, \quad \neg L_1 \lor B}{A \lor B}$$
Nel primo ordine, i letterali non devono essere identici a priori, ma unificabili tramite una sostituzione $\theta$:
$$\frac{L_1 \lor A, \quad L_2 \lor B}{(A \lor B)\theta} \quad \text{dove } L_1\theta = \neg L_2\theta$$

### 2.2 Algoritmo di Unificazione Più Generale (MGU)
Robinson definisce formalmente:
- **Sostituzione ($\theta$):** Mappatura finita da variabili a termini $\{x_1 \mapsto t_1, \dots, x_n \mapsto t_n\}$.
- **Unificatore:** Una sostituzione $\theta$ tale che $t_1\theta = t_2\theta$.
- **MGU (Most General Unifier):** Un unificatore $\sigma$ tale che ogni altro unificatore $\theta$ può essere fattorizzato come $\theta = \sigma \circ \gamma$ per qualche sostituzione $\gamma$.
- **Disagreement Set (Insieme di Disaccordo):** La prima posizione di sotto-termine in cui due espressioni differiscono durante la scansione sintattica.

### 2.3 Occur-Check e Complessità Esponenziale
L'algoritmo di Robinson include il celebre **occur-check**: prima di legare una variabile $x$ a un termine $t$, verifica che $x$ non compaia all'interno di $t$ (per evitare termini ciclici infiniti come $x = f(x)$). Poiché l'algoritmo opera per sostituzione sintattica ripetuta su stringhe/alberi senza condivisione di memoria, la sua complessità computazionale nel caso pessimo è **esponenziale** sia in tempo che in spazio.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Origine Teorica del Pattern Matching:** L'unificazione di termini in AgentSpeak(L) è l'erede diretta dell'algoritmo di unificazione di Robinson. Ogni trigger di piano (`+!goal(X, Y) : belief(X) <- ...`) richiede di trovare l'MGU tra l'evento in ingresso e il trigger del piano.
2. **Superamento dei Limiti Esponenziali:** Nel motore C++ di *VESNAPRO*, non usiamo l'algoritmo sintattico ingenuo di Robinson (troppo lento e frammentante per il calcolo real-time a 60 FPS), bensì un unificatore lineare/quasi-lineare basato su grafi Disjoint-Set (Union-Find di Tarjan) e arena allocation, evitando le copie profonde di alberi di termini descritte da Robinson.
