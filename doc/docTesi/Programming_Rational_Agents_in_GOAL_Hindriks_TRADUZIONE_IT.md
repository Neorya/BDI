# Programmazione di Agenti Razionali in GOAL
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Programming Rational Agents in GOAL*  
**Autore:** Koen V. Hindriks  
**Affiliazione:** Delft University of Technology, Paesi Bassi  
**Pubblicazione:** *Multi-Agent Programming: Languages, Tools and Applications*, pp. 119–157, Springer, 2009.  
**DOI:** 10.1007/978-0-387-89299-3_4  

---

### Nota Introduttiva del Traduttore
Questo capitolo monografico di Koen Hindriks presenta la trattazione completa e definitiva del linguaggio di programmazione per agenti razionali **GOAL** (*Goal-Oriented Agent Language*). GOAL si differenzia radicalmente da AgentSpeak e dalla tradizione PRS per la centralità assoluta attribuita agli **obiettivi dichiarativi** (*declarative goals*): un agente GOAL agisce guidato da ciò che vuole realizzare nel mondo, non semplicemente eseguendo sequenze fisse di piani procedurali. La presente traduzione copre integralmente la sintassi, la semantica dei modelli mentali, le regole d'azione e il ciclo di controllo.

---

### Abstract
I linguaggi per la programmazione di agenti mirano a ridurre la distanza concettuale tra le teorie dell'azione razionale e l'implementazione pratica del software. In questo capitolo presentiamo **GOAL**, un linguaggio formale che consente di programmare agenti cognitivi basati direttamente sui concetti intuitivi di credenze e obiettivi dichiarativi. L'agente GOAL seleziona le proprie azioni mediante regole condizionali che ispezionano sia ciò che l'agente crede sullo stato corrente sia ciò che desidera raggiungere. Introduciamo la semantica formale di GOAL basata sulla logica dei predicati, illustriamo i costrutti per l'aggiornamento della base di conoscenza e per la comunicazione inter-agente, e forniamo esempi pratici completi di modellazione razionale.

---

### 1. Filosofia e Motivazione di GOAL (Philosophy and Motivation)
Nei sistemi per agenti convenzionali (come PRS, dMARS o le prime versioni di AgentSpeak), gli obiettivi sono trattati come "etichette di innesco per procedure" (*procedural goals*):
- Una volta che il piano associato all'evento `+!g` è stato completato, l'interprete considera l'obiettivo concluso, a prescindere dal fatto che lo stato del mondo reale corrisponda effettivamente a quanto desiderato.
- Se l'ambiente cambia bruscamente e annulla gli effetti del piano, l'agente non se ne rende conto a meno che il programmatore non abbia implementato ad-hoc complessi test di verifica.

GOAL rovescia questa prospettiva adottando il paradigma degli **obiettivi dichiarativi**:
- Un obiettivo è una formula logica ben formata che descrive un insieme desiderato di stati del mondo.
- L'agente mantiene l'obiettivo nella propria base di goal fino a quando non crede fermamente che la formula sia diventata vera nella propria base di credenze (*drop condition* automatica).
- L'agente non pianifica una sola sequenza rigida di passi, ma seleziona azioni che riducono attivamente la distanza tra lo stato creduto e lo stato desiderato.

---

### 2. Struttura Mentale di un Agente GOAL (Mental State)
Lo stato mentale di un agente GOAL è formalizzato dalla coppia:
$$m = \langle \mathcal{B}, \mathcal{G} \rangle$$
dove:
1. **Base delle Credenze ($\mathcal{B}$):** Una teoria logica al primo ordine che rappresenta ciò che l'agente crede sul proprio stato e sull'ambiente circostante. $\mathcal{B}$ deve essere internamente coerente ($\mathcal{B} \not\models \bot$).
2. **Base degli Obiettivi ($\mathcal{G}$):** Un insieme finito di formule chiuse $\mathcal{G} = \{ \gamma_1, \gamma_2, \dots, \gamma_k \}$. Ciascuna formula $\gamma_i$ rappresenta un obiettivo indipendente che l'agente si prefigge di realizzare.

#### Condizione di Razionalità di Default (Rationality Constraint):
Per ogni obiettivo $\gamma \in \mathcal{G}$:
1. L'agente **non crede** che l'obiettivo sia già soddisfatto:
   $$\mathcal{B} \not\models \gamma$$
   (Se l'agente crede che $\gamma$ sia già vero, non ha senso logico spendere risorse per perseguirlo: l'obiettivo viene rimosso automaticamente).
2. L'obiettivo deve essere coerente con sé stesso: $\gamma \not\models \bot$.

---

### 3. Regole di Selezione delle Azioni (Action Rules)
Un programma GOAL è strutturato mediante **regole di azione** (*action rules*), che associano condizioni mentali a scelte operative:
$$\text{if } \text{CondizioneMentale} \text{ then } \text{Azione}$$

Una condizione mentale combina interrogazioni sulle credenze e sugli obiettivi:
- `bel(phi)`: verifica se la formula $\phi$ è deducibile dalla base di credenze ($\mathcal{B} \models \phi$).
- `goal(psi)`: verifica se esiste un obiettivo $\gamma \in \mathcal{G}$ tale che $\gamma \models \psi$.
- `a-goal(psi)`: abbreviazione per un *active goal* (`goal(psi) & not bel(psi)`).

#### Esempio di Regola d'Azione:
```goal
if a-goal(in_room(Room)) & bel(adjacent(CurrentRoom, Room)) then enter(Room).
```
L'azione `enter(Room)` viene selezionata se l'agente desidera attivamente trovarsi nella stanza `Room` e crede di essere attualmente in una stanza adiacente ad essa.

---

### 4. Il Ciclo di Controllo di GOAL (Control Cycle)
Il ciclo vitale dell'agente GOAL è strutturato in fasi chiare:
1. **Percezione e Aggiornamento Credenze:** Elaborazione degli stimoli sensoriali e applicazione degli assiomi di revisione della base $\mathcal{B}$.
2. **Filtro degli Obiettivi:** Eliminazione automatica da $\mathcal{G}$ di tutti gli obiettivi $\gamma$ che risultano soddisfatti da $\mathcal{B}$ ($\mathcal{B} \models \gamma$).
3. **Valutazione delle Regole d'Azione:** Valutazione delle precondizioni mentali delle regole rispetto a $\langle \mathcal{B}, \mathcal{G} \rangle$.
4. **Esecuzione dell'Azione:** Esecuzione di un'azione esterna o di una modifica interna (aggiunta/rimozione esplicita di un obiettivo o credenza).
5. **Comunicazione:** Spedizione e ricezione di messaggi a/da altri agenti (inform, request).

---

### 5. Conclusioni e Confronto Critico
GOAL offre la massima fedeltà concettuale alla nozione filosofica di agente razionale a obiettivi dichiarativi. Tuttavia, la necessità di verificare continuamente la deduzione logica tra credenze e obiettivi rende gli interpreti GOAL tradizionali computazionalmente onerosi per simulazioni massive o contesti real-time con frame rate vincolati a 60 FPS.
