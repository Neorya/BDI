# Programming Rational Agents in GOAL
**Autore:** Koen V. Hindriks  
**Anno:** 2009 / 2021  
**Pubblicazione:** *Multi-Agent Programming: Languages, Tools and Applications*, Springer, pp. 119–157  
**Titolo Originale:** *Programming Rational Agents in GOAL*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Il linguaggio *GOAL (Goal-Oriented Agent Language)* rappresenta una delle implementazioni più rigorose e formalmente fondate del paradigma della razionalità limitata e degli stati mentali. GOAL si distingue nettamente da AgentSpeak poiché rifiuta le librerie di ricette di piani procedurali gerarchici complessi, ponendo al centro dell'architettura unicamente **regole d'azione dichiarative** condizionate sullo stato mentale congiunto di credenze e desideri. Il testo espone la semantica logica di GOAL, la formalizzazione dello stato mentale, la strategia di impegno cieco/determinato (*Blind/Single-Minded Commitment*) e il ciclo di deliberazione.

---

## 1. Lo Stato Mentale Dichiarativo: Beliefs e Goals

In GOAL, lo stato mentale di un agente ad ogni istante temporale è una coppia:
$$M = \langle \Sigma, \Gamma \rangle$$
- $\Sigma$ (Belief Base): Un insieme coerente di enunciati della logica proposizionale o del primo ordine rappresentanti la conoscenza del mondo.
- $\Gamma$ (Goal Base): Un insieme di formule logiche rappresentanti gli scopi dichiarativi dell'agente.

### 1.1 Assiomi Fondamentali di Coerenza Mentale
GOAL impone formalmente tre vincoli invarianti su ogni stato mentale valido $M$:
1. **Coerenza delle Credenze**: $\Sigma \not\models \bot$ (le credenze non devono essere internamente contraddittorie).
2. **Coerenza degli Obiettivi Individuali**: Per ogni $\psi \in \Gamma$, $\psi \not\models \bot$ (un obiettivo non può essere intrinsecamente impossibile da soddisfare).
3. **Non-Trivialità del Goal (Principio di Necessità)**: Per ogni $\psi \in \Gamma$, $\Sigma \not\models \psi$ (l'agente non può avere come obiettivo uno stato che è già attualmente vero nelle sue credenze; un obiettivo già raggiunto decade immediatamente).

---

## 2. Condizioni sullo Stato Mentale e Regole d'Azione

### 2.1 Il Linguaggio di Interrogazione Mentale
Le condizioni nelle regole d'azione possono ispezionare simultaneamente sia la base di credenze sia la base degli scopi:
$$\phi ::= \mathbf{bel}(\psi) \mid \mathbf{goal}(\psi) \mid \mathbf{a-goal}(\psi) \mid \neg \phi \mid \phi_1 \land \phi_2$$
- $\mathbf{bel}(\psi)$: L'enunciato $\psi$ è logicamente derivabile dalle credenze correnti ($\Sigma \models \psi$).
- $\mathbf{goal}(\psi)$: L'enunciato $\psi$ è compreso tra gli scopi dell'agente ($\exists \gamma \in \Gamma : \gamma \models \psi$).
- $\mathbf{a-goal}(\psi)$: L'enunciato $\psi$ è un obiettivo attivo non ancora raggiunto: $\mathbf{goal}(\psi) \land \neg \mathbf{bel}(\psi)$.

### 2.2 Regole d'Azione
I programmi GOAL sono specificati come moduli di regole di azione:
$$\text{if } \phi \text{ then } a$$
dove $\phi$ è una condizione sullo stato mentale ed $a$ è un'azione primitiva o un'istruzione di aggiornamento mentale (`adopt(g)`, `drop(g)`).

---

## 3. Strategie di Impegno (Commitment Strategies)

Hindriks formalizza l'abbandono o il mantenimento degli obiettivi secondo la tassonomia di Rao e Georgeff:
- **Blind Commitment (Impegno Cieco)**: L'agente mantiene un obiettivo $\psi$ finché e solo finché crede di averlo realizzato con successo ($\Sigma \models \psi$).
- **Single-Minded Commitment (Impegno Determinato)**: L'agente mantiene l'obiettivo finché crede che sia stato raggiunto oppure crede che sia diventato definitivamente impossibile realizzarlo.
- **Open-Minded Commitment (Impegno Flessibile)**: L'agente mantiene l'obiettivo finché esso rimane coerente con i suoi desideri di livello superiore.

In GOAL, la cancellazione automatica degli obiettivi realizzati implementa nativamente la strategia di Blind Commitment senza richiedere codice manuale di pulizia.

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
Nel nostro framework transpiler:
1. **Regole di Guardia Congiunte**: I contesti dei piani AgentSpeak vengono compilati in modo da supportare interrogazioni unificate di credenze e scopi, riflettendo la potenza espressiva di $\mathbf{bel}(\cdot)$ e $\mathbf{goal}(\cdot)$.
2. **Pulizia Automatica degli Obiettivi**: Quando un'azione provoca l'aggiunta di una credenza che soddisfa il target del piano, il runtime C++ marca immediatamente lo stack dell'intenzione come completato con rimozione a tempo zero, evitando esecuzioni ridondanti.
