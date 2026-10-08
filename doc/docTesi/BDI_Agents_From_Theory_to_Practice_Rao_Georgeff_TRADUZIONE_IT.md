# Agenti BDI: Dalla Teoria alla Pratica
## Traduzione Accademica Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *BDI Agents: From Theory to Practice*  
**Autori:** Anand S. Rao e Michael P. Georgeff  
**Affiliazione:** Australian Artificial Intelligence Institute (AAII), Melbourne, Victoria, Australia  
**Pubblicazione:** *Proceedings of the First International Conference on Multi-Agent Systems (ICMAS-95)*, pp. 312–319, San Francisco, CA, USA, The MIT Press, 1995.  

---

### Abstract
Negli ultimi anni sono stati proposti due approcci primari per lo studio degli agenti intelligenti razionali: le formulazioni teoriche basate su logiche multi-modali per specificare atteggiamenti intenzionali e i sistemi architetturali pratici basati su procedure e reattività in tempo reale. In questo articolo forniamo un ponte concettuale e matematico formale tra questi due mondi. Presentiamo una logica temporale ramificata multi-modale basata su $CTL^*$ con operatori espliciti di Credenza, Desiderio e Intenzione, definendo le relazioni di accessibilità di Kripke tra mondi possibili. Descriviamo poi l'architettura di un interprete pratico guidato da piani (derivato da dMARS/PRS), formalizzando l'algoritmo del ciclo di ragionamento. Infine, definiamo e confrontiamo matematicamente le tre strategie fondamentali di impegno razionale (*commitment strategies*): impegno cieco, a mente singola e a mente aperta, dimostrando come esse governino la persistenza e la revoca delle intenzioni in ambienti dinamici.

---

### 1. Introduzione (Introduction)
La progettazione di agenti autonomi capaci di operare efficacemente in ambienti complessi, imprevedibili e in tempo reale pone una sfida ingegneristica e teorica fondamentale: come conciliare la **reattività immediata** alle perturbazioni impreviste con la **deliberazione coerente orientata agli obiettivi** su orizzonti temporali estesi.

Da un lato, la ricerca logico-filosofica (Bratman 1987, Cohen e Levesque 1990, Rao e Georgeff 1991) ha evidenziato che gli agenti dotati di risorse computazionali limitate non possono ricalcolare costantemente la scelta globale ottima ad ogni istante. Per agire razionalmente, essi devono impegnarsi in stati mentali persistenti denominati **Intenzioni**. Le intenzioni svolgono un duplice ruolo vitale: vincolano lo spazio delle future deliberazioni agendo da filtro di ammissibilità e guidano il ragionamento mezzi-fini per sintetizzare sotto-obiettivi.

Dall'altro lato, la ricerca applicata ha prodotto sistemi implementativi di grande successo, tra cui spiccano il *Procedural Reasoning System* (PRS) e la sua incarnazione distribuita in C++, *dMARS*. Sebbene tali architetture abbiano dimostrato straordinarie capacità nel controllo del traffico aereo e nella gestione di missioni spaziali, esse mancano spesso di una semantica formale rigorosa che connetta le strutture dati operative alle teorie logiche della razionalità.

In questo articolo ci proponiamo di colmare questa frattura fornendo:
1. Una semantica formale multi-modale basata su logica temporale $CTL^*$;
2. L'algoritmo formale dell'interprete BDI pratico;
3. La formalizzazione logica delle strategie di impegno razionale (*commitment*).

---

### 2. Logica Formale per Agenti BDI ($BDI_{CTL^*}$)

#### 2.1 Struttura Temporale Ramificata ($CTL^*$)
La semantica temporale modella il tempo come una struttura ramificata nel futuro, discreta e con un passato lineare:
- Sia $T$ un insieme di punti temporali;
- Sia $R \subseteq T \times T$ una relazione di precedenza temporale binaria, transitiva, asimmetrica e priva di foglie terminali (seriale);
- Una **struttura temporale** è una tupla $\mathcal{M} = \langle T, R, \mathcal{U}, \Phi \rangle$.

Un **cammino temporale** (o traiettoria) è una sequenza infinita di punti temporali $\pi = \langle t_0, t_1, t_2, \dots \rangle$ tale che $(t_i, t_{i+1}) \in R$ per ogni $i \ge 0$.
Distinguiamo due classi di formule:
1. **Formule di Stato (State Formulas):** valutate in un punto temporale specifico $t$;
2. **Formule di Cammino (Path Formulas):** valutate lungo un'intera traiettoria $\pi$.

##### Operatori Temporali sui Cammini:
- $\bigcirc \phi$ (*Next*): $\phi$ è vera nel punto temporale successivo della traiettoria;
- $\lozenge \phi$ (*Eventually*): $\phi$ sarà vera in almeno un punto futuro lungo la traiettoria;
- $\square \phi$ (*Always*): $\phi$ è vera in ogni punto temporale futuro della traiettoria;
- $\phi \, \mathcal{U} \, \psi$ (*Until*): $\phi$ rimane vera finché non si verifica uno stato in cui $\psi$ è vera.

##### Quantificatori sui Cammini:
- $\mathbf{A} \phi$ (*All paths*): la formula di cammino $\phi$ è vera lungo **tutti** i possibili cammini futuri che si dipartono dallo stato temporale corrente;
- $\mathbf{E} \phi$ (*Exists path*): esiste **almeno un** cammino futuro lungo il quale $\phi$ è vera.

---

#### 2.2 Modalità Mentali e Relazioni di Accessibilità di Kripke
A ogni punto temporale $t$ e per ogni mondo possibile $w$, associamo tre relazioni di accessibilità di Kripke indipendenti:
1. $\mathcal{B}_t^w$: l'insieme dei mondi compatibili con le **Credenze** dell'agente allo stato $\langle w, t \rangle$;
2. $\mathcal{D}_t^w$: l'insieme dei mondi compatibili con i **Desideri** (o obiettivi) dell'agente allo stato $\langle w, t \rangle$;
3. $\mathcal{I}_t^w$: l'insieme dei mondi compatibili con le **Intenzioni** correnti dell'agente allo stato $\langle w, t \rangle$.

Gli operatori modali corrispondenti sono definiti formalmente come segue:
- $\mathcal{M}, w, t \models \text{BEL}(\phi) \iff \forall w' \in \mathcal{B}_t^w, \, \mathcal{M}, w', t \models \phi$
- $\mathcal{M}, w, t \models \text{DES}(\phi) \iff \forall w' \in \mathcal{D}_t^w, \, \mathcal{M}, w', t \models \phi$
- $\mathcal{M}, w, t \models \text{INT}(\phi) \iff \forall w' \in \mathcal{I}_t^w, \, \mathcal{M}, w', t \models \phi$

---

#### 2.3 Assiomi di Compatibilità Inter-Modale (Strong and Weak Realism)
Affinché uno stato mentale sia filosoficamente razionale e coerente, le relazioni di accessibilità non possono essere mutuamente scorrelate:

##### 1. Assioma di Consistenza Logica (Assioma D):
L'agente non può credere, desiderare o intendere contemporaneamente una proposizione e il suo opposto:
$$\text{BEL}(\phi) \longrightarrow \neg \text{BEL}(\neg \phi)$$
$$\text{DES}(\phi) \longrightarrow \neg \text{DES}(\neg \phi)$$
$$\text{INT}(\phi) \longrightarrow \neg \text{INT}(\neg \phi)$$

##### 2. Realismo Debole (Weak Realism):
Se un agente intende compiere $\phi$, non deve credere fermamente che $\phi$ sia impossibile:
$$\text{INT}(\phi) \longrightarrow \neg \text{BEL}(\neg \phi)$$

##### 3. Realismo Forte (Strong Realism):
I mondi intenzionati costituiscono un sottoinsieme dei mondi desiderati, i quali sono a loro volta un sottoinsieme dei mondi ritenuti fisicamente possibili dalle credenze:
$$\mathcal{I}_t^w \subseteq \mathcal{D}_t^w \subseteq \mathcal{B}_t^w$$
Questo assioma garantisce che:
$$\text{BEL}(\phi) \longrightarrow \text{DES}(\phi) \longrightarrow \text{INT}(\phi) \quad \text{(per formule inevitabili)}$$
In altri termini, l'agente può razionalmente desiderare solo stati che crede raggiungibili e può intendere solo un sotto-insieme selezionato dei propri desideri compatibili.

---

### 3. L'Architettura Pratica dell'Interprete BDI

#### 3.1 Strutture Dati del Motore di Esecuzione
L'interprete pratico mantiene quattro strutture dati centrali:
- **Base delle Credenze ($B$):** Memorizza le formule logiche ground che rappresentano la conoscenza attuale dell'agente sul mondo e su sé stesso.
- **Insieme degli Eventi ($E$):** Coda degli stimoli percettivi in ingresso e delle variazioni interne di stato.
- **Libreria dei Piani ($P$):** Insieme delle procedure pre-ingegnerizzate; ogni piano possiede un *trigger*, una guardia logica di *contesto* e un *corpo* sequenziale.
- **Insieme delle Intenzioni ($I$):** Insieme di stack di piani parzialmente istanziati ed eseguiti a cui l'agente ha allocato risorse esecutive.

#### 3.2 L'Algoritmo dell'Interprete BDI
Il ciclo vitale dell'agente è formalizzato dal seguente algoritmo iterativo continuo:

```pascal
procedure BDI-Interpreter
begin
    initialize-state(B, E, I);
    while true do
    begin
        perceptions := get-percepts();
        B := belief-revision-function(B, perceptions);
        E := generate-events(perceptions, B);
        
        event := select-event(E);
        options := generate-applicable-plans(event, B, P);
        selected-plan := deliberate(options, B, I);
        
        update-intentions(I, selected-plan, event);
        
        current-intention := select-intention(I);
        action := get-next-step(current-intention);
        execute(action);
        
        cleanup-and-drop-intentions(I, B);
    end
end
```

---

### 4. Strategie di Impegno Razionale (Commitment Strategies)
Rao e Georgeff formalizzano matematicamente il modo in cui le intenzioni vengono mantenute o revocate in funzione delle credenze future dell'agente.

#### 4.1 Impegno Cieco o Fanatico (Blind / Fanatical Commitment)
Un agente guidato da impegno cieco mantiene l'intenzione $\phi$ fino a quando non crede fermamente di averla soddisfatta con successo:
$$\text{INT}(\phi) \quad \text{persiste finché non si verifica} \quad \text{BEL}(\phi)$$
*Analisi Critica:* Se l'ambiente muta improvvisamente rendendo $\phi$ fisicamente irraggiungibile per sempre, l'agente cieco continuerà a tentare di compiere $\phi$ all'infinito, sprecando l'intera riserva energetica o computazionale.

#### 4.2 Impegno a Mente Singola (Single-Minded Commitment)
Un agente a mente singola mantiene l'intenzione $\phi$ fino a quando crede di averla realizzata, **oppure** giunge a credere che sia divenuta impossibile da raggiungere:
$$\text{INT}(\phi) \quad \text{decade se} \quad \text{BEL}(\phi) \lor \text{BEL}(\neg \mathbf{E} \lozenge \phi)$$
*Analisi Critica:* Questa è la strategia di riferimento adottata dalla maggioranza dei sistemi BDI ingegneristici ed industriali (PRS, dMARS, Jason, VESNAPRO). Essa coniuga persistenza mirata ed elasticità di fronte a fallimenti irreversibili.

#### 4.3 Impegno a Mente Aperta (Open-Minded Commitment)
Un agente a mente aperta revoca l'intenzione non solo se è soddisfatta o impossibile, ma anche non appena l'obiettivo cessa di essere un desiderio attivo (ad esempio per variazione delle preferenze dell'utente o per insorgere di obiettivi gerarchicamente sovraordinati):
$$\text{INT}(\phi) \quad \text{decade se} \quad \text{BEL}(\phi) \lor \text{BEL}(\neg \mathbf{E} \lozenge \phi) \lor \neg \text{DES}(\phi)$$

---

### 5. Conclusioni
Rao e Georgeff hanno dimostrato che l'architettura BDI non è una mera collezione empirica di euristiche ad-hoc, ma una teoria della razionalità limitata rigorosamente fondata su modelli logico-temporali e semantiche di Kripke. Le strategie di impegno formalizzate in questo articolo costituiscono il pilastro formale su cui si regge il ciclo di vita delle intenzioni nei motori BDI contemporanei e nella presente tesi di laurea.
