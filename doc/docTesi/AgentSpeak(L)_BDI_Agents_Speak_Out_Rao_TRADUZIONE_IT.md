# AgentSpeak(L): Gli Agenti BDI Parlano in un Linguaggio Logico Calcolabile
## Traduzione Accademica Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *AgentSpeak(L): BDI Agents speak out in a logical computable language*  
**Autore:** Anand S. Rao  
**Affiliazione:** Australian Artificial Intelligence Institute (AAII), Level 6, 171 La Trobe Street, Melbourne, Victoria 3000, Australia  
**Pubblicazione:** *European Workshop on Modelling Autonomous Agents in a Multi-Agent World (MAAMAW'96)*, Lecture Notes in Artificial Intelligence (LNAI), Vol. 1038, pp. 42–55, Springer-Verlag, 1996.  
**DOI:** 10.1007/BFb0031845  

---

### Abstract
Gli agenti basati su Credenze, Desideri e Intenzioni (BDI) sono stati indagati da molti ricercatori sia da una prospettiva teorica di specificazione sia da una prospettiva pratica di progettazione. Tuttavia, permane ancora un profondo divario tra la teoria e la pratica. La ragione principale di tale frattura risiede nella complessità della dimostrazione automatica di teoremi (*theorem-proving*) o del *model-checking* all'interno di logiche di specificazione altamente espressive. Di conseguenza, i sistemi BDI implementati hanno teso a modellare le tre principali attitudini mentali come strutture dati, piuttosto che come operatori modali. In questo articolo forniamo una formalizzazione alternativa degli agenti BDI proponendo una semantica operazionale e una teoria della dimostrazione per un linguaggio denominato **AgentSpeak(L)**. Questo linguaggio può essere visto come un'astrazione di uno dei sistemi BDI implementati (segnatamente, PRS) e consente di scrivere ed interpretare programmi per agenti in modo analogo ai programmi logici basati su clausole di Horn. Mostriamo come eseguire derivazioni in questa logica facendo ricorso a un semplice esempio. Tali derivazioni possono successivamente essere impiegate per dimostrare le proprietà formali soddisfatte dagli agenti BDI.

---

### 1. Introduzione (Introduction)
La specificazione, la progettazione, la verifica e le applicazioni di una particolare classe di agenti, denominati **agenti BDI**, hanno ricevuto una considerevole attenzione negli ultimi anni. Gli agenti BDI sono sistemi situati in un ambiente mutevole, che ricevono input percettivi continui e compiono azioni per alterare il proprio ambiente, tutto ciò sulla base del loro stato mentale interno. Credenze, desideri e intenzioni costituiscono le tre attitudini mentali primarie e catturano rispettivamente le componenti informative, motivazionali e decisionali di un agente. Oltre a queste attitudini, sono state investigate ulteriori nozioni quali impegni (*commitments*), capacità (*capabilities*), saper-fare (*know-how*), ecc. Logiche temporali multi-modali, dinamiche, dell'azione e sofisticate sono state impiegate per formalizzare alcune di queste nozioni [2, 6, 8, 13, 18, 20, 21]. Tuttavia, la complessità del theorem-proving e la completezza di tali logiche non sono risultate sempre chiare [12, 23].

D'altro canto, esiste un numero cospicuo di implementazioni di agenti BDI [1, 3, 10, 17] utilizzate con successo in domini applicativi critici. Tali implementazioni hanno introdotto una serie di assunzioni semplificatrici e hanno modellato le attitudini di credenza, desiderio e intenzione direttamente come strutture dati. Inoltre, la presenza di piani o programmi scritti dall'utente accelera il computo in questi sistemi. La complessità del codice sviluppato e le assunzioni semplificatrici adottate hanno fatto sì che i sistemi implementati difettassero di una solida base teorica. Le logiche di specificazione hanno gettato pochissima luce sui problemi pratici. Come risultato, i due filoni di ricerca sembrano divergere.

Il nostro precedente tentativo di colmare questo divario tra teoria e pratica si è concentrato sulla formulazione di un'architettura BDI astratta [14], che fungeva sia da idealizzazione di un sistema implementato sia da strumento per investigare determinate proprietà teoriche. A causa del suo livello di astrazione, quel lavoro non fu in grado di dimostrare una corrispondenza biunivoca tra la teoria dei modelli, la teoria della dimostrazione e l'interprete astratto. Il Santo Graal della ricerca sugli agenti BDI consiste nel mostrare tale corrispondenza biunivoca con un linguaggio ragionevolmente utile ed espressivo.

Questo articolo compie un ulteriore tentativo di specificare un tale linguaggio logico. A differenza dei tentativi precedenti, esso assume come punto di partenza uno dei sistemi implementati e ne formalizza la semantica operazionale. Il sistema reale considerato è il **Procedural Reasoning System (PRS)** [5] e la sua più recente incarnazione, il **Distributed Multi-Agent Reasoning System (dMARS)**. Il linguaggio AgentSpeak(L) può essere visto come una versione testuale e semplificata di PRS o dMARS. Il linguaggio e la sua semantica operazionale sono simili al sistema implementato in tutti i loro dettagli essenziali. Il sistema implementato possiede ulteriori costrutti linguistici per agevolare il compito della programmazione di agenti.

AgentSpeak(L) è un linguaggio di programmazione basato su un linguaggio del primo ordine ristretto con eventi e azioni. Il comportamento dell'agente (ovvero la sua interazione con l'ambiente) è dettato dai programmi scritti in AgentSpeak(L). Le credenze, i desideri e le intenzioni dell'agente non sono rappresentati esplicitamente come formule modali. Invece, noi in veste di progettisti possiamo ascrivere tali nozioni agli agenti scritti in AgentSpeak(L). Lo stato corrente dell'agente, che è un modello di sé stesso, del suo ambiente e degli altri agenti, può essere visto come il suo stato di credenza; gli stati che l'agente mira a realizzare sulla base dei suoi stimoli esterni o interni possono essere visti come desideri; e l'adozione di programmi per soddisfare tali stimoli può essere vista come intenzioni. Questo mutamento di prospettiva — consistente nell'assumere un semplice linguaggio di specificazione come modello di esecuzione dell'agente per poi ascrivergli gli atteggiamenti mentali dall'esterno — possiede una concreta probabilità di unificare teoria e pratica.

Nella Sezione 2 discutiamo il linguaggio di programmazione AgentSpeak(L). Il linguaggio è costituito da un insieme di credenze di base (fatti, nel senso della programmazione logica) e da un insieme di piani. I piani sono ricette guidate da eventi e sensibili al contesto che consentono la decomposizione gerarchica degli obiettivi e l'esecuzione di azioni. Sebbene sintatticamente i piani somiglino alle clausole definite della programmazione logica, il loro comportamento a runtime è marcatamente diverso.

La Sezione 3 formalizza la semantica operazionale di AgentSpeak(L). A tempo di esecuzione un agente è costituito da un insieme di credenze, piani, intenzioni, eventi, azioni e da un insieme di funzioni di selezione. La selezione dei piani, la loro adozione come intenzioni e l'esecuzione di queste ultime vengono descritte formalmente. Viene fornito l'interprete e illustrato un esempio per chiarire la semantica.

Nella Sezione 4 forniamo la teoria della dimostrazione del linguaggio come sistema di transizione etichettato. Le regole di dimostrazione definiscono il passaggio dell'agente da una configurazione alla successiva, stabilendo la stretta corrispondenza tra l'interprete AgentSpeak(L) e la deduzione logica.

---

### 2. Programmi Agente (Agent Programs)
In questa sezione introduciamo il linguaggio formale per scrivere programmi agente. L'alfabeto del linguaggio formale è costituito da variabili, costanti, simboli di funzione, simboli di predicato, simboli di azione, connettivi logici, quantificatori e simboli di punteggiatura. Oltre ai connettivi del primo ordine, utilizziamo `!` (per l'achievement), `?` (per il test), `;` (per il sequenziamento) e `<-` (per l'implicazione). Si applicano le consuete definizioni del primo ordine di termini, formule, formule chiuse e occorrenze libere o legate di variabili. Nei programmi agente si usa `&` per $\wedge$, `not` per $\neg$ e `<-` per $\leftarrow$. Come in Prolog, richiediamo che ogni negazione sia *ground* al momento della valutazione. Le variabili sono scritte in maiuscolo e le costanti in minuscolo.

#### Definizione 1 (Atomo di Credenza, Credenza, Base Belief)
Se $b$ è un simbolo di predicato e $t_1, \dots, t_n$ sono termini, allora $b(t_1, \dots, t_n)$ (o $b(t)$) è un **atomo di credenza** (*belief atom*). Se $b(t)$ e $c(s)$ sono atomi di credenza, allora $b(t) \wedge c(s)$ e $\neg b(t)$ sono **credenze** (*beliefs*). Un atomo di credenza o la sua negazione è detto **letterale di credenza** (*belief literal*). Un atomo di credenza privo di variabili (*ground*) è detto **credenza di base** (*base belief*).

*Esempio (Traffic-World):* Si consideri una simulazione stradale in cui vi sono quattro corsie adiacenti; automobili possono comparire su qualsiasi corsia e muoversi da nord a sud. Rifiuti di carta possono apparire sulle corsie e un robot deve raccoglierli e gettarli nel cestino. Nel compiere ciò, il robot non deve trovarsi sulla stessa corsia dell'automobile per evitare collisioni. Le credenze dell'agente rappresentano la configurazione delle corsie e le posizioni degli elementi: `adjacent(X, Y)`, `location(robot, X)`, `location(car, X)`, `location(waste, X)`. Le credenze di base sono istanze ground come `adjacent(lane_a, lane_b)`, `location(robot, lane_a)`.

Un **obiettivo** (*goal*) è uno stato del sistema che l'agente mira a realizzare. Distinguiamo due tipi di obiettivi:
1. **Achievement Goal (`!g(t)`):** Asserisce che l'agente desidera raggiungere uno stato in cui $g(t)$ sia una credenza vera.
2. **Test Goal (`?g(t)`):** Asserisce che l'agente desidera verificare se la formula $g(t)$ sia o meno una credenza vera.

Nel nostro esempio, ripulire i rifiuti da una specifica corsia corrisponde all'achievement goal `!cleared(b)`; verificare se un'automobile si trova su una determinata corsia corrisponde al test goal `?location(car, b)`.

#### Definizione 2 (Obiettivi - Goals)
Se $g$ è un simbolo di predicato e $t_1, \dots, t_n$ sono termini, allora $!g(t_1, \dots, t_n)$ (o $!g(t)$) e $?g(t_1, \dots, t_n)$ (o $?g(t)$) sono **obiettivi** (*goals*).

Quando un agente acquisisce un nuovo obiettivo o percepisce una mutazione ambientale, ciò può innescare aggiunte o rimozioni alle proprie credenze o ai propri obiettivi. Denominiamo tali occorrenze **eventi di innesco** (*triggering events*). L'aggiunta è denotata dall'operatore `+`, la cancellazione dall'operatore `-`. Notare un rifiuto nella corsia $X$ genera l'evento `+location(waste, X)`; adottare l'obiettivo di ripulire la corsia genera l'evento `+!cleared(X)`.

#### Definizione 3 (Eventi di Innesco - Triggering Events)
Se $b(t)$ è un atomo di credenza, e $!g(t)$ e $?g(t)$ sono obiettivi, allora:
$$+b(t), \quad -b(t), \quad +!g(t), \quad -!g(t), \quad +?g(t), \quad -?g(t)$$
sono **eventi di innesco** (*triggering events*).

#### Definizione 4 (Azioni - Actions)
Se $a$ è un simbolo di azione e $t_1, \dots, t_n$ sono termini del primo ordine, allora $a(t_1, \dots, t_n)$ (o $a(t)$) è un'**azione**. Le azioni rappresentano operazioni fisiche eseguibili dall'agente per modificare il mondo esterno.

#### Definizione 5 (Piani - Plans)
Se $e$ è un evento di innesco, $b_1, \dots, b_m$ sono letterali di credenza ($m \ge 0$), e $h_1, \dots, h_k$ sono azioni, achievement goal o test goal ($k \ge 0$), allora un'espressione della forma:
$$e : b_1 \wedge \dots \wedge b_m \leftarrow h_1 ; \dots ; h_k$$
è un **piano** (*plan*). L'espressione a sinistra dei due punti ($e$) è il *triggering event*. L'espressione tra i due punti e la freccia ($b_1 \wedge \dots \wedge b_m$) è il *context*. La sequenza a destra della freccia ($h_1 ; \dots ; h_k$) è il *body* del piano. Se $k = 0$, il corpo è denotato da `true`.

*Esempio di Piani nel Traffic-World:*
- Piano $P_1$ (Reazione di emergenza per evitare l'automobile):
```agentspeak
+location(car, X) : location(robot, X) & adjacent(X, Y) <-
    move(X, Y).
```
- Piano $P_2$ (Raccolta rifiuti):
```agentspeak
+!cleared(X) : location(waste, X) & not location(car, X) <-
    !change_lane(X);
    pickup_waste;
    !change_lane(bin);
    drop_waste.
```
- Piano $P_3$ (Spostamento tra corsie adiacenti):
```agentspeak
+!change_lane(X) : location(robot, Y) & adjacent(Y, X) & not location(car, X) <-
    move(Y, X).
```

---

### 3. Semantica Operazionale (Operational Semantics)

#### Definizione 6 (Configurazione dell'Agente)
Un agente è definito formalmente da una tupla a otto elementi:
$$\langle E, B, P, I, A, \mathcal{S}_E, \mathcal{S}_O, \mathcal{S}_I \rangle$$
dove:
- $E$ è l'insieme degli eventi;
- $B$ è l'insieme delle credenze di base;
- $P$ è l'insieme dei piani (libreria dei piani);
- $I$ è l'insieme delle intenzioni;
- $A$ è l'azione corrente da eseguire;
- $\mathcal{S}_E, \mathcal{S}_O, \mathcal{S}_I$ sono tre funzioni di selezione.

#### Definizione 7 (Intenzioni)
L'insieme $I$ è un insieme di intenzioni. Ciascuna intenzione $i \in I$ è uno stack di piani parzialmente istanziati ed eseguiti:
$$i = [p_1 \ddagger p_2 \ddagger \dots \ddagger p_k]$$
dove $\ddagger$ è l'operatore di impilamento. Il piano in cima allo stack ($p_k$) è quello attualmente in esecuzione.

#### Definizione 8 (Eventi Esterni ed Interni)
L'insieme $E$ è costituito da eventi. Ciascun evento è una tupla $\langle e, i \rangle$, dove:
- $e$ è un evento di innesco;
- $i$ è un'intenzione.
Se $i = \top$, l'evento è un **evento esterno** (originato dall'ambiente sensoriale). Se $i \neq \top$, l'evento è un **evento interno**, generato dall'esecuzione di un sub-goal nell'intenzione $i$.

#### Definizione 9 (Piani Rilevanti - Relevant Plans)
Sia $\mathcal{S}_E(E) = \langle d, i \rangle$ e sia $p \in P$ un piano $e : b_1 \wedge \dots \wedge b_m \leftarrow h_1 ; \dots ; h_k$. Il piano $p$ è **rilevante** per l'evento se esiste un unificatore più generale (*mgu*) $\theta$ tale che:
$$d\theta = e\theta$$
L'insieme di tutti i piani rilevanti è denotato da $T_r$.

#### Definizione 10 (Piani Applicabili - Applicable Plans)
Sia $p \in T_r$ un piano rilevante con unificatore $\theta$. Il piano $p$ è **applicabile** rispetto alla base di credenze $B$ se esiste una sostituzione $\sigma$ tale che:
$$B \models (b_1 \wedge \dots \wedge b_m)\theta\sigma$$
L'insieme di tutti i piani applicabili e istanziati è indicato con $T_c$:
$$T_c = \{ p\theta\sigma \mid p \in T_r \land B \models context(p)\theta\sigma \}$$

#### Definizione 11 (Adozione di un Piano per Evento Esterno)
Sia $\mathcal{S}_O(T_c) = p$ il piano selezionato per un evento esterno $\langle e, \top \rangle$. L'insieme delle intenzioni $I$ viene aggiornato introducendo una nuova intenzione singoletto:
$$I' = I \cup \{ [p] \}$$
mentre l'evento $\langle e, \top \rangle$ viene rimosso da $E$.

#### Definizione 12 (Adozione di un Piano per Evento Interno)
Sia $\mathcal{S}_O(T_c) = p$ il piano selezionato per un evento interno $\langle e, i \rangle$, con $i = [p_1 \ddagger \dots \ddagger p_k]$. Il piano $p$ viene aggiunto in cima allo stack dell'intenzione $i$:
$$i' = [p_1 \ddagger \dots \ddagger p_k \ddagger p]$$
L'insieme delle intenzioni diventa $I' = (I \setminus \{ i \}) \cup \{ i' \}$, e l'evento viene rimosso da $E$.

#### Definizione 13 (Esecuzione di un Achievement Goal)
Sia $\mathcal{S}_I(I) = i$ l'intenzione selezionata, con $i = [p_1 \ddagger \dots \ddagger p_k]$, e la testa di $p_k$ sia un achievement goal $!g(t)$:
$$p_k = !g(t) ; h_2 ; \dots ; h_n$$
L'interprete:
1. Rimuove $!g(t)$ dal corpo, producendo $p_k' = h_2 ; \dots ; h_n$;
2. Aggiorna l'intenzione in $i' = [p_1 \ddagger \dots \ddagger p_k']$;
3. Accoda l'evento interno a $E$:
   $$E' = E \cup \{ \langle +!g(t), i' \rangle \}$$

#### Definizione 14 (Esecuzione di un Test Goal)
Sia $\mathcal{S}_I(I) = i$ l'intenzione selezionata, e la testa di $p_k$ sia un test goal $?g(t)$:
$$p_k = ?g(t) ; h_2 ; \dots ; h_n$$
Se esiste un unificatore $\theta$ tale che $B \models g(t)\theta$, il test goal viene rimosso e $\theta$ viene applicato ai rimanenti passi di $p_k$ e propagato allo stack. Se $B \not\models g(t)\theta$, il test goal fallisce generando l'evento `-?g(t)`.

#### Definizione 15 (Esecuzione di un'Azione Fisica)
Sia $\mathcal{S}_I(I) = i$ l'intenzione selezionata, e la testa di $p_k$ sia un'azione fisica $a(t)$:
$$p_k = a(t) ; h_2 ; \dots ; h_n$$
L'interprete rimuove $a(t)$ dal piano e imposta $A = a(t)$ per l'esecuzione fisica da parte degli attuatori nell'ambiente.

#### Definizione 16 (Completamento di Piani e Intenzioni)
Quando il corpo del piano in cima allo stack diventa vuoto (`true`):
- Se $k > 1$, il piano $p_k$ viene rimosso dallo stack (*pop*), consentendo al piano chiamante $p_{k-1}$ di riprendere l'esecuzione;
- Se $k = 1$, l'intera intenzione $i$ ha completato con successo la propria esecuzione e viene deallocata da $I$:
  $$I' = I \setminus \{ i \}$$

---

### 4. Teoria della Dimostrazione (Proof Theory)
Rao formalizza la teoria della dimostrazione di AgentSpeak(L) mediante un sistema di transizione etichettato.

#### Definizione 17 (Sistema di Transizione BDI)
Un sistema di transizione BDI è una coppia $\langle \Gamma, \longrightarrow \rangle$, dove:
- $\Gamma$ è l'insieme delle configurazioni BDI;
- $\longrightarrow \subseteq \Gamma \times \Gamma$ è la relazione di transizione formale.

#### Definizione 18 (Configurazione BDI)
Una configurazione BDI è una tupla:
$$\langle E_i, B_i, I_i, A_i, \iota_i \rangle$$
dove $E_i, B_i, I_i, A_i$ rappresentano eventi, credenze, intenzioni e azioni al passo $i$, e $\iota_i$ denota l'intenzione correntemente selezionata per la deduzione.

#### Regole di Transizione Canoniche:
- **Transizione per Evento Esterno:**
  $$\frac{\mathcal{S}_E(E) = \langle e, \top \rangle, \quad \mathcal{S}_O(T_c) = p}{\langle E, B, I, A, \iota \rangle \longrightarrow \langle E \setminus \{ \langle e, \top \rangle \}, B, I \cup \{ [p] \}, A, \iota \rangle}$$
- **Transizione per Evento Interno:**
  $$\frac{\mathcal{S}_E(E) = \langle e, i \rangle, \quad \mathcal{S}_O(T_c) = p, \quad i = [p_1 \ddagger \dots \ddagger p_k]}{\langle E, B, I, A, \iota \rangle \longrightarrow \langle E \setminus \{ \langle e, i \rangle \}, B, (I \setminus \{ i \}) \cup \{ [p_1 \ddagger \dots \ddagger p_k \ddagger p] \}, A, \iota \rangle}$$
- **Transizione per Azione:**
  $$\frac{\mathcal{S}_I(I) = i, \quad i = [p_1 \ddagger \dots \ddagger (a(t) ; h)]}{\langle E, B, I, A, \iota \rangle \longrightarrow \langle E, B, (I \setminus \{ i \}) \cup \{ [p_1 \ddagger \dots \ddagger h] \}, a(t), i \rangle}$$
- **Transizione per Sub-Goal:**
  $$\frac{\mathcal{S}_I(I) = i, \quad i = [p_1 \ddagger \dots \ddagger (!g(t) ; h)]}{\langle E, B, I, A, \iota \rangle \longrightarrow \langle E \cup \{ \langle +!g(t), i' \rangle \}, B, (I \setminus \{ i \}) \cup \{ i' \}, A, \iota \rangle} \quad (i' = [p_1 \ddagger \dots \ddagger h])$$

#### Definizione 19 (Derivazione BDI)
Una **derivazione BDI** è una sequenza di configurazioni $C_0 \longrightarrow C_1 \longrightarrow C_2 \longrightarrow \dots$ in cui ciascun passaggio è giustificato da una regola di transizione. Rao dimostra la correttezza (*soundness*) del sistema: ogni sequenza di azioni fisiche eseguita corrisponde a una derivazione logica valida rispetto alla teoria indotta da $B$ e $P$.

---

### 5. Confronti e Conclusioni (Comparisons and Conclusion)
- **Stream Logic Programming (SLP):** SLP condivide le clausole di Horn ma adotta un modello committed-choice che rende estremamente gravoso l'annullamento dinamico delle intenzioni.
- **CONGOLOG:** Basato sul Situation Calculus, offre ricca espressività ma è vincolato a un'unica intenzione globale (single-thread), a differenza del multi-threading nativo di AgentSpeak(L).
- **Sistemi Reali:** AgentSpeak(L) formalizza l'essenza computazionale di PRS, dMARS e apre la strada alla standardizzazione rigorosa dei sistemi multi-agente operazionali.

---

### Appendice (Appendix)
- **Definizione 20:** Un'equazione è un atomo della forma $s = t$.
- **Definizione 21:** Una sostituzione è un insieme finito $\{ x_1/t_1, \dots, x_n/t_n \}$ con $x_i \neq t_i$.
- **Definizione 22:** L'applicazione di una sostituzione $\theta$ a una variabile o formula sostituisce simultaneamente ogni variabile libera con il termine corrispondente.
- **Definizione 23:** Composizione di sostituzioni $\theta \circ \sigma$.
- **Definizione 24:** Una sostituzione è un unificatore per un insieme di equazioni $\{ s_1 = t_1, \dots, s_n = t_n \}$ se rende identici entrambi i lati. È un MGU se è massimamente generale.
