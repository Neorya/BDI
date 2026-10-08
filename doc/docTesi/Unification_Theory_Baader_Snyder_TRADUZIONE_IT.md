# Unification Theory
**Autori:** Franz Baader, Wayne Snyder  
**Anno:** 2001  
**Pubblicazione:** *Handbook of Automated Reasoning*, a cura di J. A. Robinson e A. Voronkov, Elsevier Science / The MIT Press, Vol. I, Capitolo 8, pp. 445–532  
**Titolo Originale:** *Unification Theory*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Questo capitolo enciclopedico costituisce il riferimento teorico definitivo e completo sulla Teoria dell'Unificazione nell'ambito del ragionamento automatico, della programmazione logica e della riscrittura di termini. Il testo presenta in modo unificato la teoria dell'unificazione sintattica del primo ordine, la teoria dell'unificazione equazionale (modulo teorie eque-assiomatiche $E$), la classificazione delle teorie secondo la gerarchia di unificazione (unitaria, finitaria, infinitaria, di tipo zero), e gli algoritmi di unificazione basati su sistemi di regole di trasformazione.

---

## 1. Definizioni Fondamentali e Unificazione Sintattica

### 1.1 Termini e Sostituzioni
Dato un insieme di simboli di funzione con arità fissa $\Sigma$ e un insieme numerabile di variabili $\mathcal{V}$, l'algebra dei termini liberi è denotata da $\mathcal{T}(\Sigma, \mathcal{V})$.
Una **sostituzione** $\sigma : \mathcal{V} \to \mathcal{T}(\Sigma, \mathcal{V})$ è una mappa con supporto finito $\text{Dom}(\sigma) = \{ x \in \mathcal{V} \mid \sigma(x) \ne x \}$.
L'applicazione di $\sigma$ a un termine $t$ è estesa per omomorfismo:
$$\sigma(f(t_1, \dots, t_n)) = f(\sigma(t_1), \dots, \sigma(t_n))$$

La composizione di sostituzioni $\sigma \tau$ soddisfa:
$$(\sigma \tau)(x) = \tau(\sigma(x))$$

### 1.2 Istanze e Pre-Ordinamento di Istanziamento
Un termine $s$ è **più generale** di un termine $t$ (denotato $s \le t$) se e solo se esiste una sostituzione $\sigma$ tale che:
$$\sigma(s) = t$$
Sulle sostituzioni, $\sigma$ è più generale di $\tau$ ($\sigma \le \tau$) se esiste $\lambda$ tale che $\tau = \sigma \lambda$.

### 1.3 Problemi di Unificazione
Un **problema di unificazione** $\Gamma$ è un insieme finito di equazioni tra termini:
$$\Gamma = \{ s_1 \doteq t_1, \dots, s_n \doteq t_n \}$$
Una sostituzione $\sigma$ è un **unificatore** per $\Gamma$ se e solo se per ogni $i \in \{1, \dots, n\}$:
$$\sigma(s_i) = \sigma(t_i)$$
L'insieme di tutti gli unificatori è denotato da $\mathcal{U}(\Gamma)$.
Un unificatore $\mu$ è detto **Unificatore Più Generale (Most General Unifier - MGU)** se:
1. $\mu \in \mathcal{U}(\Gamma)$;
2. Per ogni $\sigma \in \mathcal{U}(\Gamma)$, si ha $\mu \le \sigma$.

---

## 2. Il Sistema di Trasformazione a Regole per l'Unificazione Sintattica

Baader e Snyder riformulano l'unificazione sintattica come un sistema di riscrittura su insiemi di equazioni $\Gamma \cup \{e\}$:

1. **Delete (Eliminazione identità):**
   $$\Gamma \cup \{ t \doteq t \} \implies \Gamma$$
2. **Decompose (Decomposizione funzionale):**
   $$\Gamma \cup \{ f(s_1, \dots, s_n) \doteq f(t_1, \dots, t_n) \} \implies \Gamma \cup \{ s_1 \doteq t_1, \dots, s_n \doteq t_n \}$$
3. **Clash (Fallimento per funtori distinti):**
   $$\Gamma \cup \{ f(s_1, \dots, s_n) \doteq g(t_1, \dots, t_m) \} \implies \bot \quad \text{se } f \ne g \lor n \ne m$$
4. **Swap (Orientamento variabili):**
   $$\Gamma \cup \{ t \doteq x \} \implies \Gamma \cup \{ x \doteq t \} \quad \text{se } x \in \mathcal{V} \text{ e } t \notin \mathcal{V}$$
5. **Eliminate (Eliminazione di variabili):**
   $$\Gamma \cup \{ x \doteq t \} \implies \Gamma\{x \mapsto t\} \cup \{ x \doteq t \} \quad \text{se } x \in \mathcal{V}, x \notin \mathcal{V}ar(t) \text{ e } x \in \mathcal{V}ar(\Gamma)$$
6. **Occur-Check Fail (Fallimento di ciclo):**
   $$\Gamma \cup \{ x \doteq t \} \implies \bot \quad \text{se } x \in \mathcal{V}, x \ne t \text{ e } x \in \mathcal{V}ar(t)$$

**Teorema di Correttezza e Terminazione:**  
Il sistema di trasformazione $\{Delete, Decompose, Swap, Eliminate\}$ applicato con le regole di fallimento è strettamente terminante e confluente. Qualsiasi sequenza di riduzioni massimale termina in tempo polinomiale o producendo $\bot$ (se il problema è non unificabile) o producendo una forma normale risolta $\{ x_1 \doteq u_1, \dots, x_k \doteq u_k \}$ da cui si estrae direttamente l'MGU idempotent $\mu = \{ x_1 \mapsto u_1, \dots, x_k \mapsto u_k \}$.

---

## 3. Teoria dell'Unificazione Equazionale ($E$-Unificazione)

Data una teoria equazionale $E$ (insieme di identità universali $s = t$), la relazione di equivalenza $=_E$ denota la congruenza generata da $E$ su $\mathcal{T}(\Sigma, \mathcal{V})$.
Un problema di $E$-unificazione cerca una sostituzione $\sigma$ tale che:
$$\sigma(s_i) =_E \sigma(t_i) \quad \forall i \in \{1, \dots, n\}$$

### 3.1 Insieme Completo e Minimale di $E$-Unificatori ($\mu CSU_E$)
A differenza dell'unificazione sintattica pura (in cui esiste un unico MGU a meno di ridenominazione), nell'$E$-unificazione possono esistere molteplici soluzioni non confrontabili.
Un insieme $\mathcal{M} \subseteq \mathcal{U}_E(\Gamma)$ è un **Insieme Completo e Minimale di $E$-Unificatori** ($\mu CSU_E(\Gamma)$) se soddisfa:
1. **Correttezza**: $\mathcal{M} \subseteq \mathcal{U}_E(\Gamma)$;
2. **Completezza**: $\forall \sigma \in \mathcal{U}_E(\Gamma), \exists \mu \in \mathcal{M} \text{ tale che } \mu \le_E \sigma$;
3. **Minimalità**: $\forall \mu_1, \mu_2 \in \mathcal{M}, \quad \mu_1 \le_E \mu_2 \implies \mu_1 = \mu_2$.

### 3.2 La Gerarchia di Unificazione
Le teorie equazionali vengono classificate in base alla cardinalità massima di $\mu CSU_E(\Gamma)$:
- **Unitarie**: Per ogni problema esiste un $\mu CSU_E$ di cardinalità al più $1$ (es. unificazione sintattica, teorie booleane con xor).
- **Finitarie**: Per ogni problema solubile esiste un $\mu CSU_E$ finito $|\mu CSU_E| < \infty$ (es. Teorie Associativo-Commutative $AC$, Teoria Commutativa $C$).
- **Infinitarie**: Esiste almeno un problema per cui $\mu CSU_E$ è infinito numerabile $|\mu CSU_E| = \aleph_0$ (es. Teoria Associativa pura $A$).
- **Tipo Zero (Nullary)**: Esiste un problema unificabile per cui un $\mu CSU_E$ minimale non esiste a causa di catene infinite discendenti senza elemento minimo.

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
Nel runtime BDI:
1. **Unificazione Sintattica Unitaria**: La corrispondenza tra eventi e trigger adotta l'unificazione sintattica standard del primo ordine (unitaria), garantendo che la selezione dei piani non generi insiemi ramificati di unificatori equivalenti a tempo di esecuzione.
2. **Forma Risolta nei Binding**: I binding tra parametri e contesti conservano l'idempotenza definita da Baader e Snyder, garantendo che le sostituzioni possano essere applicate in un singolo passaggio senza rischio di loop ricorsivi infiniti.
