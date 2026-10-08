# Unification Theory

**Autori:** Franz Baader e Wayne Snyder  
**Anno:** 2001  
**Pubblicazione:** *Handbook of Automated Reasoning*, Vol. 1, Capitolo 8, pp. 445–532, Elsevier e MIT Press  
**File Associato:** `Unification_Theory_Baader_Snyder.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Curato all'interno dell'*Handbook of Automated Reasoning* (curato da J. A. Robinson e A. Voronkov), questo monumentale trattato di quasi 90 pagine è la summa enciclopedica e il testo di riferimento definitivo sulla **Teoria dell'Unificazione**. Franz Baader (TU Dresden) e Wayne Snyder (Boston University) offrono una sistematizzazione matematica unificata e impeccabile che copre l'intero dominio: dall'unificazione sintattica del primo ordine, all'unificazione equazionale ($E$-unification modulo teorie algebriche come $AC$), fino all'unificazione di ordine superiore.

---

## 2. Struttura e Analisi Dettagliata per Sezioni dell'Opera

### Sezione 1: Introduction and Historical Perspective
- **L'Unificazione come Equazione su Termini:** Definizione del problema centrale: data un'algebra di termini e una teoria equazionale $E$, trovare sostituzioni che rendano identici o equivalenti modulo $E$ due o più termini.
- **Campi di Applicazione:** Dimostrazione automatica di teoremi, programmazione logica (Prolog, CLP), sistemi di riscrittura, inferenza di tipi funzionali, elaborazione del linguaggio naturale e verifica formale.

### Sezione 2: Syntactic First-Order Unification
Trattazione rigorosa dell'unificazione sintattica pura (dove la teoria equazionale è l'uguaglianza sintattica vuota $E = \emptyset$):
- **2.1 Termini e Sostituzioni:**
  - Segnatura $\Sigma$ di simboli di funzione con arità fissa, insieme di variabili $V$. Algebra dei termini $T(\Sigma, V)$.
  - Sostituzioni come endomorfismi dell'algebra dei termini. Supporto (*domain*) $Dom(\sigma)$ e variabili introdotte $VRan(\sigma)$.
  - Pre-ordine di generalità ($\sigma \le \theta \iff \exists \lambda . \theta = \lambda \circ \sigma$).
- **2.2 Problemi di Unificazione come Sistemi di Equazioni:**
  Un problema è rappresentato come un insieme finito di equazioni multiset: $\Gamma = \{s_1 \approx t_1, \dots, s_n \approx t_n\}$.
- **2.3 Il Sistema di Regole di Riscrittura:**
  Baader e Snyder formalizzano l'unificazione come il sistema di riscrittura deterministico a 6 regole:
  - $\text{Delete}: \{x \approx x\} \cup \Gamma \implies \Gamma$
  - $\text{Decompose}: \{f(s_1, \dots, s_n) \approx f(t_1, \dots, t_n)\} \cup \Gamma \implies \{s_1 \approx t_1, \dots, s_n \approx t_n\} \cup \Gamma$
  - $\text{Clash}: \{f(s_1, \dots, s_n) \approx g(t_1, \dots, t_m)\} \cup \Gamma \implies \bot \quad (f \neq g \lor n \neq m)$
  - $\text{Orient}: \{t \approx x\} \cup \Gamma \implies \{x \approx t\} \cup \Gamma \quad (t \notin V, x \in V)$
  - $\text{Eliminate}: \{x \approx t\} \cup \Gamma \implies \{x \approx t\} \cup \Gamma\{x \mapsto t\} \quad (x \in V, x \notin \text{vars}(t), x \in \text{vars}(\Gamma))$
  - $\text{Occur-Check}: \{x \approx t\} \cup \Gamma \implies \bot \quad (x \in \text{vars}(t), x \neq t)$
- **2.4 Proprietà Formali:** Dimostrazione rigorosa di noetherianità (terminazione garantita) e confluenza del sistema. Se il sistema si arresta su una forma risolta, essa rappresenta l'MGU unico.

### Sezione 3: Equational Unification (E-Unification)
- **3.1 Quadro Algebrico:** Unificazione modulo un insieme di assiomi equazionali $E$ ($s =_E t$).
- **3.2 Insiemi Completi di Unificatori (CSU):** Per una teoria $E$, un insieme di sostituzioni $\mu U_E(\Gamma)$ è un CSU se tutti i suoi elementi sono unificatori di $\Gamma$ e ogni unificatore è un'istanza di almeno un elemento del set.
- **3.3 La Classificazione delle Teorie Equazionali:**
  - *Unitarie:* $|CSU| \le 1$ sempre (es. teoria vuota, primo ordine standard).
  - *Finite:* Il CSU è sempre finito (es. commutatività $C$, associatività-commutatività $AC$).
  - *Infinite:* Il CSU può essere infinito (es. associatività pura $A$).
  - *Nullarie:* Esistono problemi senza unificatori minimali (es. associatività con idempotenza).
- **3.4 Algoritmi di E-Unificazione:** Tecniche basate su restringimento (*narrowing*), completamento di Knuth-Bendix e basi di Gröbner.

### Sezione 4: Higher-Order Unification
- **4.1 Lambda Calcolo Semplicemente Tipizzato:** Unificazione di termini che contengono astrazioni funzionali e applicazioni.
- **4.2 Indecidibilità del Secondo Ordine:** Teorema di Lucchesi e Goldfarb: l'unificazione di ordine superiore è indecidibile in generale.
- **4.3 Pre-Unificazione di Huet e Higher-Order Patterns di Miller:** Sottoinsiemi decidibili in cui l'unificazione torna trattabile ed è implementata in moderni dimostratori interattivi (Isabelle, Coq).

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Fondamento Assiomatico dell'Inferenza:**
   Le 6 regole di trasformazione della Sezione 2 costituiscono il modello formale con cui la tesi valida l'algoritmo di unificazione in *VESNAPRO C++*.
2. **Scelta della Teoria Unitaria Sintattica:**
   La classificazione di Baader e Snyder dimostra matematicamente che l'unificazione sintattica pura di primo ordine è l'unica a garantire che l'MGU sia **unico e computabile in tempo lineare/quasi-lineare**. La scelta di AgentSpeak(L) di rimanere confinato alla logica di primo ordine senza assiomi equazionali complessi assicura che il motore C++ possa valutare i trigger dei piani a 60 FPS con totale determinismo.
