# Piani e Ragionamento Pratico a Risorse Limitate
## Traduzione Accademica Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Plans and Resource-Bounded Practical Reasoning*  
**Autore:** Michael E. Bratman  
**Affiliazione:** Department of Philosophy and Center for the Study of Language and Information (CSLI), Stanford University, California, USA  
**Pubblicazione:** *Computational Intelligence*, Vol. 4, No. 3, pp. 349–355, Wiley, 1988.  
**DOI:** 10.1111/j.1467-8640.1988.tb00284.x  

---

### Abstract
La teoria filosofica e computazionale standard dell'azione razionale riduce la razionalità pratica a due soli atteggiamenti mentali: le credenze su come il mondo è e i desideri (o funzioni di utilità) su come vorremmo che fosse. In questo articolo sostengo che questa impostazione bipartita basata sul mero modello Credenze-Desideri è radicalmente inadeguata per spiegare e progettare agenti dotati di razionalità limitata (*resource-bounded rational agents*). Gli agenti reali non possiedono tempo infinito né potenza di calcolo illimitata per ricalcolare la scelta ottima globale istante per istante. Per sopravvivere e agire con successo in ambienti complessi e dinamici, gli agenti devono essere **creature pianificatrici** (*planning agents*). I piani e le intenzioni parziali non sono meri sottoprodotti dei desideri, ma possiedono uno status ontologico autonomo con due ruoli cardinali: fungere da **filtro di ammissibilità** per delimitare lo spazio delle future deliberazioni e guidare il **ragionamento mezzi-fini** per generare sotto-obiettivi.

---

### 1. Il Problema della Razionalità a Risorse Limitate (Resource-Bounded Practical Reasoning)
Immaginiamo un agente razionale ideale dotato di potenza computazionale infinita, memoria perfetta e tempo di reazione istantaneo. Un simile agente, a ogni istante temporale $t$, potrebbe compiere le seguenti operazioni:
1. Enumerare l'insieme universale di tutte le traiettorie di azione fisicamente accessibili;
2. Assegnare a ciascuna diramazione futura una distribuzione di probabilità soggettiva fondata sulla totalità delle proprie credenze;
3. Calcolare l'utilità attesa moltiplicando le probabilità per la funzione di valore dei propri desideri;
4. Selezionare ed eseguire l'azione che massimizza l'utilità attesa globale.

Questo è il modello standard della teoria della decisione razionale di derivazione classica (von Neumann-Morgenstern, Savage).

Tuttavia, gli esseri umani e i sistemi di intelligenza artificiale situati nel mondo reale (*situated agents*) operano sotto condizioni radicalmente opposte:
- **Risorse Computazionali Limitate:** Il tempo disponibile per riflettere prima di agire è severamente limitato. Se un robot spende troppo tempo a deliberare, l'opportunità favorevole svanisce o il robot viene investito da un veicolo in arrivo.
- **Ambiente Dinamico:** Il mondo reale non si arresta durante la riflessione dell'agente; evolve continuamente in modo parzialmente imprevedibile.
- **Complessità Combinatoria:** Lo spazio degli stati futuri cresce in modo esponenziale rispetto all'orizzonte temporale considerato.

Per tali creature, la **deliberazione è essa stessa un'azione costosa** che consuma preziose risorse cognitive e temporali. Di conseguenza, l'agente non può rimettere costantemente in discussione l'intero corso della propria vita ad ogni singolo battito di ciglia. L'agente razionale a risorse finite deve accontentarsi di un ragionamento orientato alla soddisfazione soddisfacente (*satisficing*, nel senso di Herbert Simon) anziché alla massimizzazione globale esaustiva.

---

### 2. L'Asimmetria tra Desideri e Intenzioni (Desires vs. Intentions)
La tradizione filosofica ed economica ha spesso tentato di ridurre l'intenzione a una combinazione di desiderio e credenza (ad esempio definendo l'intenzione come "un desiderio predominante accompagnato dalla credenza che compirò l'azione"). Bratman dimostra che tale riduzione fallisce per via di asimmetrie concettuali profonde:

#### 2.1 Consistenza Reciproca (Consistency)
- **Nei Desideri:** Un agente può essere perfettamente razionale e intrattenere desideri mutuamente incompatibili o contraddittori. Ad esempio, posso desiderare ardentemente di mangiare una deliziosa fetta di torta al cioccolato e contemporaneamente desiderare di dimagrire e mantenere una dieta rigorosa.
- **Nelle Intenzioni:** Un agente non può essere razionale se intende simultaneamente compiere $A$ e compiere $B$, credendo fermamente che $A$ e $B$ siano mutuamente escludenti o impossibili da realizzare insieme. Le intenzioni esigono una rigorosa consistenza interna reciproca sia con le altre intenzioni attive sia con le credenze attuali dell'agente.

#### 2.2 Controllo dell'Azione (Conduct-Controlling)
- **I Desideri:** Possono essere puramente passivi, ipotetici o contemplativi. Desiderare di vincere la lotteria non impone alcun impegno operativo all'agente nell'istante presente.
- **Le Intenzioni:** Possiedono una forza causale ed esecutiva intrinseca (*conduct-controlling commitment*). Avere l'intenzione di recarsi dal dentista alle 15:00 significa che, all'approssimarsi di tale orario, l'agente dirigerà attivamente il proprio comportamento per salire sull'auto e raggiungere lo studio medico, a meno che non intervengano eventi imprevisti che ne giustifichino la revoca.

#### 2.3 Coordinazione nel Tempo e tra Agenti
Le intenzioni possiedono una forza inerziale che struttura l'azione su orizzonti estesi. Se ieri ho formato l'intenzione di dipingere la staccionata questo pomeriggio, posso oggi coordinare le mie attività della mattinata (acquistare pennelli e vernice) in funzione di tale intenzione pregressa, e gli altri membri della famiglia possono pianificare le proprie attività sapendo che sarò impegnato in quel compito.

---

### 3. I Due Ruoli Cardinali dei Piani e delle Intenzioni

#### Ruolo 1: Il Filtro di Ammissibilità (The Screen of Admissibility)
Quando un agente adotta un piano o un'intenzione (ad esempio, "Partecipare alla riunione di dipartimento alle ore 14:00"), tale impegno restringe drasticamente lo spazio delle opzioni ammissibili per le deliberazioni successive.
- Se a mezzogiorno un collega propone: "Andiamo a pranzo fuori in un ristorante a 50 chilometri di distanza?", l'agente **non ha bisogno di calcolare da zero l'utilità attesa** dell'intera esistenza o ponderare cento variabili. L'opzione proposta viene immediatamente scartata alla radice perché **incompatibile** con il piano preesistente di essere in ufficio alle 14:00.
- L'insieme delle intenzioni pre-esistenti funge da **filtro di ammissibilità** (*screen of admissibility*): vengono prese in considerazione unicamente le nuove opzioni che risultano mutuamente consistenti con i piani già adottati e con le credenze correnti.
- Questo meccanismo abbatte la complessità computazionale, riducendo lo spazio di ricerca da combinatorio a costante o lineare.

#### Ruolo 2: La Guida del Ragionamento Mezzi-Fini (Means-End Reasoning)
I piani degli esseri umani e degli agenti razionali sono tipicamente **parziali** e **gerarchici**. Non decidiamo oggi ogni minima contrazione muscolare che compiremo tra tre giorni: decidiamo ad esempio di recarci a una conferenza a Boston, rimandando a un secondo momento la deliberazione su quale volo prenotare o su come raggiungere l'aeroporto.
- L'adozione di un'intenzione parziale genera sistematicamente nuovi sotto-problemi da risolvere.
- Le intenzioni agiscono come generatori costanti di sotto-obiettivi guidati dalla struttura mezzi-fini: avendo inteso il fine $G$, l'agente è motivato a deliberare sui mezzi necessari per realizzarlo.

---

### 4. Stabilità delle Intenzioni e Riconsiderazione Razionale (Intention Stability)
Un piano che non potesse mai essere revocato renderebbe l'agente un automa cieco, ostinato e suicida di fronte a imprevisti letali. D'altro canto, un agente che riconsiderasse costantemente le proprie intenzioni ad ogni minimo stimolo sensoriale cadrebbe nell'impotenza deliberativa (la paralisi da analisi).

Bratman introduce il concetto fondamentale di **stabilità ragionevole delle intenzioni**:
- L'agente deve possedere abitudini cognitive o filtri non riflessivi (*filtering mechanisms*) che determinano se uno stimolo imprevisto sia sufficientemente rilevante da giustificare l'interruzione del piano in corso.
- Se l'evento non viola le premesse fondamentali su cui poggiava il piano, l'intenzione persiste senza alcuna deliberazione addizionale.
- Se l'evento falsifica una premessa cardine, si apre una finestra controllata di riconsiderazione (*reconsideration*).

---

### 5. Rilevanza per l'Intelligenza Artificiale
Bratman conclude affermando che la struttura dell'agente pianificatore fondata su Credenze, Desideri e Intenzioni non è un compromesso al ribasso rispetto all'ideale della teoria delle decisioni, ma rappresenta **la vera condizione di possibilità della razionalità** per sistemi intelligenti situati nel mondo reale con risorse limitate. Questo saggio ha fornito la motivazione concettuale diretta su cui la comunità informatica ha edificato le architetture software BDI (PRS, AgentSpeak, Jason e VESNAPRO C++).
