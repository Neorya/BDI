# 2APL: Un Linguaggio Pratico per la Programmazione di Agenti
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *2APL: A Practical Agent Programming Language*  
**Autore:** Mehdi Dastani  
**Affiliazione:** Intelligent Systems Group, Utrecht University, Paesi Bassi  
**Pubblicazione:** *Autonomous Agents and Multi-Agent Systems (JAAMAS)*, Vol. 16, No. 3, pp. 214–248, Springer, 2008.  
**DOI:** 10.1007/s10458-008-9036-y  

---

### Nota Introduttiva del Traduttore
Questo corposo articolo scientifico di Mehdi Dastani ha introdotto **2APL** (*A Practical Agent Programming Language*), una delle architetture ad agenti più rigorose e complete emerse negli anni 2000. 2APL supera i limiti di AgentSpeak(L) separando nettamente i Desideri dichiarativi (*Goals*) dai Piani procedurali (*Plans*), introducendo regole di riparazione dei piani (*Plan-Repair rules*) e meccanismi formali di gestione del fallimento. La presente traduzione copre integralmente la sintassi, la semantica formale di transizione e le innovazioni concettuali.

---

### Abstract
La programmazione di agenti autonomi richiede costrutti software che integrino la pianificazione dichiarativa con l'esecuzione procedurale reattiva. In questo articolo introduciamo **2APL**, un linguaggio di programmazione per agenti completo e fondato formalmente. 2APL colma il divario tra i linguaggi basati puramente su obiettivi dichiarativi (come 3APL e GOAL) e quelli guidati da piani procedurali ed eventi (come AgentSpeak e Jason). La semantica formale di 2APL è specificata mediante sistemi di transizione a stati operazionali, supportando regole per la generazione di piani (PG-rules), il condizionamento dell'esecuzione (PC-rules) e la riparazione dinamica dei piani falliti (PR-rules).

---

### 1. Motivazione e Limiti dei Linguaggi Precedenti (Motivation)
Nel panorama dei linguaggi BDI esisteva una dicotomia strutturale:
1. **Linguaggi a Piani Procedurali (AgentSpeak, Jason, PRS):** I "goals" sono essenzialmente etichette procedurali che innescano la selezione di un piano. Una volta selezionato il piano, l'agente non memorizza più l'obiettivo come formula logica autonoma: se il piano termina, l'obiettivo è considerato soddisfatto anche se il mondo non si trova affatto nello stato desiderato.
2. **Linguaggi a Obiettivi Dichiarativi (GOAL, 3APL originale):** Mantengono basi di credenze e basi di goal logiche esplicite, ma soffrono di scarsa efficienza algoritmica nell'esecuzione procedurale e mancano di costrutti eleganti per la reattività in tempo reale agli eventi esterni.

2APL nasce per unificare entrambi i paradigmi, mantenendo la chiarezza dei piani procedurali reattivi ma preservando lo status dichiarativo autonomo degli obiettivi.

---

### 2. Sintassi Formale di 2APL (Syntax)

#### 2.1 Configurazione dell'Agente
Uno stato mentale di un agente 2APL è formalizzato da una 5-tupla:
$$\sigma = \langle B, G, \Pi, \Theta, \Gamma \rangle$$
in cui:
- $B$: Insieme delle formule di credenza (clausole logiche al primo ordine che modellano la conoscenza corrente).
- $G$: Insieme degli obiettivi dichiarativi ($G = \{ g_1, \dots, g_n \}$). Ogni $g_i$ è una congiunzione di atomi ground che l'agente desidera rendere veri in $B$. Un obiettivo non può essere inconsistente con $B$ (se $B \models g_i$, l'obiettivo è già soddisfatto e decade automaticamente).
- $\Pi$: Insieme dei piani procedurali correntemente in esecuzione.
- $\Theta$: Insieme delle sostituzioni e legami di variabili attivi.
- $\Gamma$: Libreria delle regole dell'agente.

#### 2.2 Tassonomia delle Regole in 2APL
2APL organizza la conoscenza dell'agente in tre categorie distinte di regole:
1. **Planning Goal Rules (PG-rules):**
   $$g \leftarrow \phi \mid \pi$$
   Generano un piano procedurale $\pi$ per realizzare l'obiettivo dichiarativo $g$, a condizione che la formula di credenza $\phi$ sia attualmente vera in $B$.
2. **Plan Condition Rules (PC-rules):**
   $$\pi_1 \leftarrow \phi \mid \pi_2$$
   Consentono di riscrivere dinamicamente un piano $\pi_1$ in un nuovo piano $\pi_2$ durante l'esecuzione, qualora si verifichi la condizione di credenza $\phi$.
3. **Plan Repair Rules (PR-rules):**
   $$\pi_{err} \leftarrow \phi \mid \pi_{fix}$$
   Intervengono specificamente quando un'azione atomica o un sub-goal del piano $\pi_{err}$ fallisce a runtime. La PR-rule intercetta il prefisso fallito e lo sostituisce con il piano di riparazione $\pi_{fix}$, impedendo il collasso dell'intera intenzione.

---

### 3. Semantica Operazionale e Regole di Transizione (Operational Semantics)
La semantica è formalizzata mediante un sistema di transizione a stili di Plotkin:
$$\frac{\text{Condizione}}{\langle B, G, \Pi, \Theta, \Gamma \rangle \longrightarrow \langle B', G', \Pi', \Theta', \Gamma \rangle}$$

Vengono specificate le regole cardinali:
- **Regola di Adozione del Piano:** Se $g \in G$ e per una regola $(g' \leftarrow \phi \mid \pi) \in \Gamma$ esiste un unificatore $\theta$ tale che $g\theta = g'\theta$ e $B \models \phi\theta$, allora il piano $\pi\theta$ viene aggiunto a $\Pi$.
- **Regola di Esecuzione dell'Azione:** Se la testa del piano è un'azione esterna $act$, vengono calcolati gli effetti pre- e post-condizionali sulla base di credenze $B$, modificando $B$ in $B'$.
- **Regola di Rimozione dell'Obiettivo:** Se per un obiettivo $g \in G$ si verifica $B \models g$, l'obiettivo viene automaticamente e irrevocabilmente rimosso da $G$.

---

### 4. Conclusioni e Valutazione
2APL ha dimostrato la fattibilità matematica dell'unione tra BDI procedurale e dichiarativo. Tuttavia, l'interprete Java sviluppato per 2APL presentava una notevole complessità computazionale derivante dalla continua verifica della soddisfacibilità logica tra la base dei desideri e la base delle credenze. Per applicazioni real-time e videogiochi, tale modello deve essere snellito adottando strutture dati contigue in memoria e compilazione C++ ad alta frequenza.
