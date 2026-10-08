# Unification Theory

**Autori:** Franz Baader e Wayne Snyder  
**Anno:** 2001  
**Capitolo in:** *Handbook of Automated Reasoning*, Vol. 1, pp. 445–532, Elsevier e MIT Press  
**File Associato:** `Unification_Theory_Baader_Snyder.pdf`

---

## 1. Obiettivo e Tesi Principale
Questo monumentale capitolo dell'*Handbook of Automated Reasoning* (curato da Alan Robinson e Andrei Voronkov) è il trattato moderno definitivo e matematicamente più esaustivo sulla **Teoria dell'Unificazione**. Baader e Snyder offrono una formalizzazione unificata e rigorosa di tutti gli aspetti algebrici, logici e computazionali dell'unificazione: dai problemi sintattici del primo ordine, all'unificazione equazionale ($E$-unification), all'unificazione di ordine superiore, fornendo dimostrazioni formali di correttezza, completezza e complessità.

---

## 2. Architettura e Concetti Chiave

### 2.1 Formalizzazione Algebrica
- **Term Algebra $T(\Sigma, V)$:** Termini costruiti su una segnatura $\Sigma$ e un insieme numerabile di variabili $V$.
- **Pre-ordine di Sostituzione ($\le$):** Una sostituzione $\sigma$ è più generale di $\theta$ ($\sigma \le \theta$) se esiste una sostituzione $\lambda$ tale che $\theta = \lambda \circ \sigma$.
- **Complete Set of Unifiers (CSU):** Per una teoria equazionale $E$, un insieme $S$ di unificatori è completo se ogni unificatore è istanza di un elemento di $S$.
- **Classificazione delle Teorie:** Unitaria (primo ordine sintattico: $|CSU| = 1$), Finita (es. $C$-unification), Infinita (es. $A$-unification), Nullaria (senza unificatori minimi).

### 2.2 Sistema di Regole di Riscrittura per l'Unificazione Sintattica
Baader e Snyder formalizzano l'unificazione sintattica del primo ordine come un sistema di transizione a 6 regole operante su insiemi di equazioni:
- `Delete`: $\{x \approx x\} \cup P \to P$
- `Decompose`: $\{f(s_1, \dots, s_n) \approx f(t_1, \dots, t_n)\} \cup P \to \{s_1 \approx t_1, \dots, s_n \approx t_n\} \cup P$
- `Clash`: $\{f(\dots) \approx g(\dots)\} \cup P \to \bot$ se $f \neq g$
- `Orient`: $\{t \approx x\} \cup P \to \{x \approx t\} \cup P$ se $t \notin V, x \in V$
- `Eliminate`: $\{x \approx t\} \cup P \to \{x \approx t\} \cup P[x \mapsto t]$ se $x \in V, x \notin \text{vars}(t), x \in \text{vars}(P)$
- `Occur-Check`: $\{x \approx t\} \cup P \to \bot$ se $x \in \text{vars}(t)$ e $x \neq t$

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Fondamento Formale dell'Engine C++:** Le 6 regole di trasformazione di Baader e Snyder costituiscono la base matematica formale su cui è stato sviluppato e validato l'algoritmo di unificazione in *VESNAPRO C++*.
2. **Dimostrazione di Terminazione e Correttezza:** La tesi fa perno sulle dimostrazioni di noetherianità (terminazione garantita) e confluenza del sistema di riscrittura di Baader e Snyder per provare che il matching dei trigger dei piani di *VESNAPRO* termina sempre e trova deterministicamente l'MGU.
