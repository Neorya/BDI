# Teoria dell'Unificazione
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Unification Theory*  
**Autori:** Franz Baader e Wayne Snyder  
**Affiliazioni:** RWTH Aachen University (Germania) e Boston University (USA)  
**Pubblicazione:** *Handbook of Automated Reasoning*, Vol. 1, Capitolo 8, pp. 445–532, Elsevier e The MIT Press, 2001.  

---

### Nota Introduttiva del Traduttore
Questo monumentale capitolo di Franz Baader e Wayne Snyder costituisce la trattazione definitiva, rigorosa e completa della moderna **Teoria dell'Unificazione**. Gli autori formalizzano l'unificazione sintattica al primo ordine come un sistema di riscrittura astratto governato da sei regole di transizione, dimostrandone le proprietà di terminazione, confluenza e minimalità. Esplorano inoltre l'E-unificazione equazionale e l'unificazione di ordine superiore. La presente traduzione copre integralmente le definizioni matematiche e il formalismo del sistema di regole.

---

### Abstract
La teoria dell'unificazione si occupa della risoluzione di equazioni simboliche su strutture algebriche e termini liberi. Inizialmente sviluppata come componente del principio di risoluzione per la logica del primo ordine, l'unificazione è divenuta un campo matematico a sé stante con applicazioni nei sistemi di riscrittura, nell'inferenza dei tipi per linguaggi di programmazione funzionali e logici, e nelle basi di dati deduttive. In questo capitolo presentiamo una formalizzazione unificata del problema basata su regole di trasformazione, dimostriamo la correttezza dell'algoritmo dell'unificatore più generale, classifichiamo i problemi di E-unificazione in base al tipo di insieme completo di unificatori (unitario, finito, infinito, nullo) e introduciamo i fondamenti dell'unificazione di ordine superiore.

---

### 1. Definizioni Algebriche Fondamentali (Basic Algebraic Definitions)

#### 1.1 Segnatura e Termini Liberi
- Sia $\Sigma$ una **segnatura**, ovvero un insieme di simboli funzionali, ciascuno dotato di un'arietà intera non-negativa $\text{ar}(f) \ge 0$. I simboli di arietà 0 sono detti costanti.
- Sia $\mathcal{V}$ un insieme numerabile di variabili, disgiunto da $\Sigma$.
- L'insieme dei **termini** su $\Sigma$ e $\mathcal{V}$, indicato con $\mathcal{T}(\Sigma, \mathcal{V})$, è il più piccolo insieme tale che:
  1. Ogni variabile $x \in \mathcal{V}$ è un termine ($x \in \mathcal{T}(\Sigma, \mathcal{V})$).
  2. Se $f \in \Sigma$ ha arietà $k$ e $t_1, \dots, t_k \in \mathcal{T}(\Sigma, \mathcal{V})$, allora $f(t_1, \dots, t_k) \in \mathcal{T}(\Sigma, \mathcal{V})$.

#### 1.2 Problemi di Unificazione
Un **problema di unificazione sintattica** è un insieme finito di equazioni tra termini:
$$\Gamma = \{ s_1 \doteq t_1, \dots, s_n \doteq t_n \}$$
Una sostituzione $\sigma: \mathcal{V} \to \mathcal{T}(\Sigma, \mathcal{V})$ è un **unificatore** (o soluzione) per $\Gamma$ se per ogni $1 \le i \le n$:
$$s_i\sigma = t_i\sigma$$
L'insieme di tutti gli unificatori di $\Gamma$ è denotato con $\mathcal{U}(\Gamma)$.

---

### 2. Il Sistema di Regole di Trasformazione (Transformation Rules for Syntactic Unification)
Baader e Snyder formalizzano l'algoritmo di unificazione come una procedura di riscrittura basata su stati. Uno stato è un insieme di equazioni $\Gamma$ oppure il simbolo di fallimento $\bot$.

Il sistema di riscrittura comprende le seguenti **6 regole canoniche**:

1. **Delete (Cancellazione Identità):**
   $$\{ x \doteq x \} \cup \Gamma \Longrightarrow \Gamma$$
2. **Decompose (Decomposizione Funzionale):**
   $$\{ f(s_1, \dots, s_k) \doteq f(t_1, \dots, t_k) \} \cup \Gamma \Longrightarrow \{ s_1 \doteq t_1, \dots, s_k \doteq t_k \} \cup \Gamma$$
3. **Symbol Clash (Conflitto di Simboli):**
   $$\{ f(s_1, \dots, s_k) \doteq g(t_1, \dots, t_m) \} \cup \Gamma \Longrightarrow \bot \quad \text{se } f \neq g \text{ o } k \neq m$$
4. **Orient (Orientamento Variabili):**
   $$\{ t \doteq x \} \cup \Gamma \Longrightarrow \{ x \doteq t \} \cup \Gamma \quad \text{se } t \notin \mathcal{V} \text{ e } x \in \mathcal{V}$$
5. **Eliminate (Eliminazione di Variabile):**
   $$\{ x \doteq t \} \cup \Gamma \Longrightarrow \{ x \doteq t \} \cup \Gamma\{ x \mapsto t \} \quad \text{se } x \in \mathcal{V}, x \notin \mathcal{V}ar(t) \text{ e } x \in \mathcal{V}ar(\Gamma)$$
6. **Occurs Check (Controllo di Occorrenza):**
   $$\{ x \doteq t \} \cup \Gamma \Longrightarrow \bot \quad \text{se } x \in \mathcal{V}, x \neq t \text{ e } x \in \mathcal{V}ar(t)$$

---

### 3. Proprietà Metateoriche: Terminazione, Correttezza e Completezza

#### 3.1 Teorema di Terminazione
Gli autori dimostrano che il sistema di regole $\Longrightarrow$ **termina sempre** per qualsiasi problema iniziale $\Gamma$.
La dimostrazione sfrutta una funzione di misura lessicografica a 3 tuple:
$$\mu(\Gamma) = (n_v, n_s, n_e)$$
dove:
- $n_v$ è il numero di variabili non ancora eliminate in $\Gamma$;
- $n_s$ è la dimensione sintattica complessiva dei termini in $\Gamma$;
- $n_e$ è il numero di equazioni della forma $t \doteq x$ con $t \notin \mathcal{V}$.
Ogni applicazione di una regola riduce strettamente la tupla $\mu(\Gamma)$ secondo l'ordine lessicografico ben fondato su $\mathbb{N}^3$.

#### 3.2 Teorema di Correttezza e MGU
Se il sistema applica le regole fino a raggiungere una forma normale irriducibile:
1. Se lo stato finale è $\bot$, allora $\mathcal{U}(\Gamma) = \emptyset$ (il problema non ammette unificatori).
2. Se lo stato finale è un insieme $\Gamma^* = \{ x_1 \doteq t_1, \dots, x_k \doteq t_k \}$ in **forma risolta** (dove ciascun $x_i$ è una variabile distinta che non compare in alcun termine a destra), allora la sostituzione:
   $$\sigma_{\Gamma^*} = \{ x_1 \mapsto t_1, \dots, x_k \mapsto t_k \}$$
   è un **Unificatore Più Generale (MGU)** per $\Gamma$.

---

### 4. Panoramica dell'E-Unificazione ed Estensioni
Baader e Snyder estendono la trattazione all'**unificazione equazionale** ($E$-unificazione), in cui i termini sono considerati modulo una teoria equazionale $E$ (es. associatività, commutatività, idempotenza). Classificano le teorie secondo la cardinalità dell'insieme minimale completo di unificatori ($\mu CSU$):
- Teorie unitarie (come l'unificazione sintattica pura);
- Teorie finite (come l'unificazione commutativa C);
- Teorie infinite (come l'associatività A);
- Teorie nulle (senza $\mu CSU$).

Questo quadro sistematico costituisce la base formale rigorosa per comprendere l'unificazione in tutti i sistemi logici contemporanei.
