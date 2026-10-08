# Résolution d'équations dans des langages d'ordre 1, 2, ..., omega
**Autore:** Gérard Huet  
**Anno:** 1976  
**Istituzione:** Université de Paris VII  
**Tipo di Pubblicazione:** Thèse de Doctorat d'État ès Sciences Mathématiques  
**Titolo Originale:** *Résolution d'équations dans des langages d'ordre 1, 2, ..., $\omega$*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract e Panoramica della Tesi

La tesi di dottorato di Gérard Huet rappresenta l'opera fondativa monumentale della teoria dell'unificazione di ordine superiore (*Higher-Order Unification - HOU*). In questo trattato viene affrontato il problema generale della risoluzione di equazioni algebriche e logiche nel contesto del $\lambda$-calcolo semplicemente tipizzato di Church, estendendo il principio di risoluzione del primo ordine alla logica di ordine $\omega$.

Il lavoro stabilisce due risultati epocali che hanno tracciato i confini teorici della disciplina:
1. **L'indecidibilità dell'unificazione di ordine superiore**: L'unificazione è indecidibile a partire dal terzo ordine (riduzione dal Decimo Problema di Hilbert e dal Post Correspondence Problem);
2. **L'Algoritmo di Pre-Unificazione di Huet**: La formulazione di un algoritmo di ricerca a semidecidibilità che genera un albero di sostituzioni per problemi di secondo ordine o superiori, isolando le cosiddette coppie *flexible-flexible* che garantiscono sempre l'esistenza di almeno un unificatore banale.

---

## 1. Il Formalismo del $\lambda$-Calcolo Semplicemente Tipizzato

### 1.1 Tipi Semplici
L'insieme dei tipi $\mathcal{T}$ è generato a partire da un insieme di tipi base $\mathcal{B} = \{\iota, o, \dots\}$ mediante il costruttore funzionale $\to$:
$$\tau ::= \beta \mid \tau_1 \to \tau_2 \quad (\beta \in \mathcal{B})$$

### 1.2 Termini e Forme Normali di Curry-Howard
I termini tipizzati sono costruiti mediante:
- Variabili $x^\tau$;
- Costanti $c^\tau$;
- Astrazione funzionale $\lambda x^\alpha . M^\beta : \alpha \to \beta$;
- Applicazione funzionale $(M^{\alpha \to \beta} N^\alpha) : \beta$.

In virtù del Teorema di Normalizzazione Forte per il $\lambda$-calcolo semplicemente tipizzato, ogni termine ammette un'unica forma normale rispetto alle conversioni $\beta$ ed $\eta$ ($\beta\eta$-long normal form):
$$\lambda x_1 \dots x_n . @(h, t_1, \dots, t_k)$$
dove $h$ è l'intestazione (*head*) del termine, che può essere una costante o una variabile, e $t_1, \dots, t_k$ sono argomenti a loro volta in forma normale.

---

## 2. Classificazione dei Termini e delle Equazioni

La natura computazionale di un'equazione $s \doteq t$ dipende criticamente dallo stato delle teste dei due termini:

### 2.1 Rigid vs. Flexible
- Un termine è **Rigido (Rigid)** se la sua testa $h$ è una costante $c$ o una variabile legata da un $\lambda$-legame circostante. Il simbolo principale è immutabile e non può essere alterato da alcuna sostituzione.
- Un termine è **Flessibile (Flexible)** se la sua testa $h$ è una variabile libera $F$ che può essere istanziata da una sostituzione.

### 2.2 Quattro Casi Fondamentali di Coppie:
1. **Rigid-Rigid con teste differenti ($c \ne d$):**  
   Nessuna sostituzione può unificare i termini. **Fallimento immediato (Clash)**.
2. **Rigid-Rigid con stessa testa ($c = c$):**  
   $$c(s_1, \dots, s_k) \doteq c(t_1, \dots, t_k)$$
   Si decompone deterministicamente nelle equazioni tra argomenti corrispondenti: $\{s_1 \doteq t_1, \dots, s_k \doteq t_k\}$.
3. **Flexible-Rigid:**  
   $$F(s_1, \dots, s_p) \doteq c(t_1, \dots, t_q)$$
   La variabile $F$ deve generare il funtore $c$. Si aprono due insiemi finiti di alternative:
   - **Imitazione (Imitation)**: $F$ viene legata a un termine che replica la testa rigida $c$:
     $$F \mapsto \lambda x_1 \dots x_p . c(H_1(x_1, \dots, x_p), \dots, H_q(x_1, \dots, x_p))$$
   - **Proiezione (Projection)**: $F$ viene legata a una proiezione su uno dei suoi argomenti $x_i$:
     $$F \mapsto \lambda x_1 \dots x_p . x_i(H_1(x_1, \dots, x_p), \dots, H_m(x_1, \dots, x_p))$$
4. **Flexible-Flexible:**  
   $$F(s_1, \dots, s_p) \doteq G(t_1, \dots, t_q)$$
   Entrambe le teste sono variabili libere. Una simile equazione **ammette sempre soluzioni triviali** (ad esempio proiettando entrambe su costanti vuote o funzioni costanti identiche).

---

## 3. L'Algoritmo di Pre-Unificazione di Huet

Poiché l'esplorazione esaustiva delle coppie flexible-flexible genererebbe alberi di ricerca infiniti e ridondanti, l'algoritmo di Huet si arresta non appena tutte le coppie rimanenti nel sistema sono flexible-flexible.
Un insieme di equazioni contenente esclusivamente coppie flexible-flexible è detto **Pre-Unificato**.

### Procedura Operativa:
1. Si riducono tutte le coppie rigid-rigid eliminando le identità o segnalando il fallimento.
2. Per ogni coppia flexible-rigid, si ramifica l'albero di ricerca generando i rami di imitazione e proiezione.
3. Se l'albero di ricerca conduce a un nodo privo di coppie flexible-rigid (tutte le equazioni sono risolte o rimangono solo flexible-flexible), il nodo costituisce un successo di pre-unificazione.
4. L'algoritmo è corretto e completo nel senso che, se esiste un unificatore, esso verrà individuato lungo un ramo dell'albero di pre-unificazione.

---

## 4. Teorema di Indecidibilità di Huet

**Teorema (Indecidibilità dell'HOU):**  
Il problema dell'unificazione di ordine superiore è **indecidibile** per la logica di terzo ordine ($n \ge 3$) e per il $\lambda$-calcolo semplicemente tipizzato.

*Schema della Dimostrazione:*  
Huet costruisce una riduzione rigorosa dal problema della corrispondenza di Post (*Post Correspondence PCP*) a un problema di unificazione in cui una variabile di funzione di terzo ordine deve instanziare una sequenza concatenata di stringhe binarie. L'indecidibilità di PCP implica l'indecidibilità della soddisfacibilità dell'equazione.

---

## 5. Rilevanza Architetturale e Confini Teorici per il Transpiler BDI
La tesi di Huet fornisce il fondamento per comprendere perché linguaggi di agenti razionali come AgentSpeak(L) ed i relativi transpiler C++ limitano rigorosamente i loro termini al **primo ordine sintattico**:
1. **Trattabilità e Tempi Reali**: Se un linguaggio di piani BDI consentisse variabili funzionali o predittive libere nelle teste dei piani (secondo o terzo ordine), la selezione dei piani diventerebbe indecidibile o richiederebbe una ricerca combinatoria ad albero ramificato incompatibile con il frame rate di 60 Hz di un videogioco o di un sistema robotico.
2. **Determinismo delle Decisioni**: La separazione rigida del primo ordine assicura che il pattern matching operi nell'ambito dell'unificazione unitaria deterministica ($O(N)$), preservando garanzie ferree di terminazione e predicibilità temporale.
