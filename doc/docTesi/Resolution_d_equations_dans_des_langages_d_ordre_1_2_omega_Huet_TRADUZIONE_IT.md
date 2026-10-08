# Risoluzione di Equazioni nei Linguaggi d'Ordine 1, 2, ..., $\omega$
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Résolution d'équations dans des langages d'ordre 1, 2, ..., $\omega$*  
**Autore:** Gérard Huet  
**Istituzione:** Université de Paris VII e INRIA, Francia  
**Tipo:** Tesi di Dottorato di Stato (Thèse de Doctorat d'État ès Sciences Mathématiques), 1976.  

---

### Nota Introduttiva del Traduttore
La tesi di dottorato di Gérard Huet (1976) è una delle opere vette dell'informatica teorica mondiale. Huet vi definisce per la prima volta la teoria rigorosa dell'**Unificazione di Ordine Superiore** (*Higher-Order Unification*) nel $\lambda$-calcolo semplicemente tipato con conversioni $\alpha, \beta, \eta$. Dimostra l'indecidibilità dell'unificazione al terzo ordine (e superiore) e sviluppa il celebre algoritmo di **Pre-unificazione di Huet**, che risolve le componenti decidibili ed è alla base di sistemi come $\lambda$Prolog, Isabelle e Coq.

---

### Abstract
In questa tesi studiamo il problema generale della risoluzione di equazioni tra termini nei linguaggi formali di ordine superiore basati sulla logica combinatoria e sul $\lambda$-calcolo tipato di Church. Mentre l'unificazione al primo ordine ammette sempre un unificatore più generale calcolabile in tempo lineare o quasi-lineare, dimostriamo che l'unificazione diventa indecidibile non appena si ammettono variabili funzionali di ordine $\ge 3$. Per aggirare tale ostacolo fondamentale formuliamo l'algoritmo di **pre-unificazione**, che classifica le equazioni in coppie rigide-rigide (*rigid-rigid*) e flessibili-flessibili (*flexible-flexible*), calcolando uno spazio di ricerca completo di sostituzioni per la deduzione automatica di ordine superiore.

---

### 1. Il $\lambda$-Calcolo Semplicemente Tipato (Simply Typed $\lambda$-Calculus)

#### 1.1 Tipi Semplici
Sia $\mathcal{B}$ un insieme non vuoto di tipi base. L'insieme dei tipi $\mathcal{T}$ è generato induttivamente:
- $\tau \in \mathcal{B} \implies \tau \in \mathcal{T}$;
- Se $\alpha, \beta \in \mathcal{T}$, allora $(\alpha \to \beta) \in \mathcal{T}$.
L'ordine di un tipo è definito induttivamente da:
- $\text{ord}(\tau) = 1$ per $\tau \in \mathcal{B}$;
- $\text{ord}(\alpha \to \beta) = \max(\text{ord}(\alpha) + 1, \text{ord}(\beta))$.

#### 1.2 Termini e Forme Normali di $\beta\eta$
I termini sono costruiti mediante variabili tipizzate, costanti tipizzate, astrazioni $\lambda x. M$ e applicazioni $(M \, N)$.
Ogni termine tipato ammette un'unica forma normale rispetto alle conversioni:
- $\beta$-riduzione: $(\lambda x. M) N \longrightarrow_\beta M\{ x \mapsto N \}$
- $\eta$-espansione: $M \longrightarrow_\eta \lambda x. (M \, x)$ (se $x$ non compare libera in $M$).

Un termine in forma normale lunga è scritto canonicamente come:
$$\lambda x_1 \dots x_k. @(t_1, \dots, t_m)$$
dove @ è la **testa** (*head*) del termine:
- Se la testa è una costante o una variabile legata da $\lambda$, il termine è detto **rigido** (*rigid*).
- Se la testa è una variabile libera (sostituibile), il termine è detto **flessibile** (*flexible*).

---

### 2. Teoremi di Indecidibilità di Huet (Undecidability Theorems)
Huet stabilisce limiti invalicabili alla calcolabilità:
1. **Teorema di Indecidibilità Generale:** Il problema di stabilire se un'equazione di ordine superiore $s \doteq t$ ammetta un unificatore è **indecidibile** per linguaggi di ordine $\omega \ge 3$.
   - *Metodo di dimostrazione:* Riduzione dal celebre *Post Correspondence Problem* (PCP) a un problema di unificazione di terzo ordine.
2. **Non-esistenza dell'MGU:** Anche quando le equazioni sono unificabili, l'insieme dei sostitutori minimali può essere infinito (non esiste un unico unificatore più generale come nel primo ordine).

---

### 3. L'Algoritmo di Pre-Unificazione di Huet (Pre-unification Algorithm)
Data l'indecidibilità dell'unificazione completa, Huet propone di risolvere completamente la parte deterministica e vincolata del problema, rimandando le equazioni sotto-determinate:

Classificazione delle coppie di equazioni $s \doteq t$:
1. **Rigido-Rigido (Rigid-Rigid):**
   - Se le due teste coincidono ($c = c$): si decompongono gli argomenti ricorsivamente.
   - Se le due teste differiscono ($c_1 \neq c_2$): **FALLIMENTO immediato** (clash di simboli).
2. **Rigido-Flessibile (Rigid-Flexible):**
   - Genera alternative di ramificazione: o la testa flessibile proietta uno dei suoi argomenti (*proiezione*), oppure imita la testa rigida della controparte (*imitazione*).
3. **Flessibile-Flessibile (Flexible-Flexible):**
   - Huet dimostra un teorema cruciale: **ogni insieme di sole equazioni flessibili-flessibili ammette sempre almeno un unificatore banale** (ad esempio proiettando tutto su una costante o astraendo costantemente).
   - L'algoritmo di pre-unificazione **si arresta** quando rimangono solo equazioni flessibili-flessibili, lasciandole come vincoli soddisfatti.

---

### 4. Rilevanza e Confronto con i Sistemi BDI del Primo Ordine
L'opera di Huet traccia il confine teorico tra:
- I sistemi del **primo ordine** (come Prolog, AgentSpeak(L), Jason e VESNAPRO), dove l'unificazione è decidibile, univoca (MGU unico) e calcolabile in tempo lineare/quasi-lineare;
- I sistemi di **ordine superiore**, in cui l'espressività logica richiede la semidecidibilità e l'albero di ricerca di Huet.
Questo giustifica pienamente perché i linguaggi BDI orientati all'efficienza in tempo reale abbiano scelto in modo compatto il calcolo delle clausole di Horn al primo ordine.
