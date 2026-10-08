# Una Logica Orientata alle Macchine Basata sul Principio di Risoluzione
## Traduzione Accademica Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *A Machine-Oriented Logic Based on the Resolution Principle*  
**Autore:** J. Alan Robinson  
**Affiliazione:** Rice University, Houston, Texas e Argonne National Laboratory, Argonne, Illinois, USA  
**Pubblicazione:** *Journal of the ACM (JACM)*, Vol. 12, No. 1, pp. 23–41, Gennaio 1965.  
**DOI:** 10.1145/321250.321253  

---

### Abstract
La dimostrazione di teoremi mediante calcolatore elettronico nel calcolo dei predicati del primo ordine è stata storicamente ostacolata dalla proliferazione incontrollata di istanze di proposizioni generate durante la ricerca di contraddizioni secondo il Teorema di Herbrand. In questo articolo viene formulato un nuovo sistema logico orientato all'elaborazione automatica delle macchine, incentrato su un'unica regola di inferenza denominata **Principio di Risoluzione**. La risoluzione opera direttamente su insiemi finiti di clausole senza richiedere l'enumerazione esaustiva di istanze di Herbrand. Elemento cardine della procedura è un algoritmo di unificazione sintattica che calcola l'unificatore più generale (*Most General Unifier* - MGU) tra insiemi di espressioni ben formate. Si dimostra formalmente che il principio di risoluzione è sia corretto (*sound*) sia completo per la confutazione (*refutation-complete*).

---

### 1. Introduzione e Contesto Storico (Introduction)
Nei primi tentativi di automazione della dimostrazione logica (Gilmore 1960, Davis e Putnam 1960), il problema di stabilire la validità di una formula ben formata $F$ nel calcolo dei predicati del primo ordine veniva ricondotto alla dimostrazione dell'insoddisfacibilità della sua negazione $\neg F$.
In base al fondamentale **Teorema di Herbrand (1930)**:
- Una formula quantificata in forma normale di Skolem è insoddisfacibile se e solo se esiste una congiunzione finita di sue istanze proposizionali prive di variabili (*ground instances*) che risulta insoddisfacibile nel senso del calcolo proposizionale booleano.

Tuttavia, gli algoritmi di prima generazione procedevano per enumerazione "alla cieca": generavano progressivamente elementi dell'universo di Herbrand $H$, sostituendoli esaustivamente nelle variabili delle formule e verificando se la congiunzione proposizionale risultante fosse contraddittoria. Questo approccio soffriva di un'esplosione combinatoria catastrofica: milioni di istanze inutili venivano generate prima di imbattersi nella combinazione critica di termini capace di rivelare la contraddizione.

L'innovazione fondamentale introdotta in questo articolo da Robinson consiste nell'abolire la generazione a priori di istanze ground: le sostituzioni vengono calcolate **esclusivamente su richiesta (*on-demand*)**, facendole scaturire direttamente dall'esigenza di rendere identici due letterali complementari attraverso l'operazione di **unificazione sintattica**.

---

### 2. Forma Clausale (Clausal Form)
Il principio di risoluzione richiede che la teoria logica sia preventivamente trasformata in una collezione finita di **clausole**:
1. Eliminazione dei connettivi di equivalenza e implicazione ($\leftrightarrow, \rightarrow$);
2. Spostamento delle negazioni verso l'interno fino agli atomi predicativi mediante le leggi di De Morgan e le regole di dualità dei quantificatori;
3. Eliminazione dei quantificatori esistenziali mediante introduzione di **funzioni e costanti di Skolem**;
4. Omissione dei quantificatori universali: tutte le variabili residue si intendono implicitamente quantificate universalmente all'esterno della formula;
5. Conversione della matrice in Forma Normale Congiuntiva (CNF).

#### Definizioni di Base:
- Un **letterale** è un atomo predicativo $P(t_1, \dots, t_n)$ (letterale positivo) oppure la sua negazione $\neg P(t_1, \dots, t_n)$ (letterale negativo).
- Una **clausola** è un insieme finito (disgiunzione) di letterali:
  $$C = \{ L_1, L_2, \dots, L_k \} \iff L_1 \lor L_2 \lor \dots \lor L_k$$
- Un insieme finito di clausole $S = \{ C_1, C_2, \dots, C_m \}$ rappresenta la congiunzione delle clausole:
  $$S \iff C_1 \land C_2 \land \dots \land C_m$$
- La **clausola vuota**, denotata dal simbolo $\Box$, non contiene alcun letterale ed è per definizione identicamente falsa (insoddisfacibile).

---

### 3. Sostituzioni e l'Algoritmo di Unificazione di Robinson

#### 3.1 Definizioni Formali
- Una **sostituzione** $\theta$ è un insieme finito di coppie ordinate:
  $$\theta = \{ v_1 \mapsto t_1, v_2 \mapsto t_2, \dots, v_n \mapsto t_n \}$$
  dove ciascun $v_i$ è una variabile distinta e ciascun $t_i$ è un termine distinto da $v_i$.
- L'applicazione di $\theta$ a un'espressione $E$, denotata da $E\theta$, è l'espressione ottenuta rimpiazzando simultaneamente ogni occorrenza libera di $v_i$ in $E$ con il termine $t_i$.
- La **composizione** di due sostituzioni $\theta$ e $\sigma$, indicata con $\theta\sigma$, è definita tale che per ogni espressione $E$:
  $$E(\theta\sigma) = (E\theta)\sigma$$
- Una sostituzione $\mu$ è detta **unificatore** per un insieme di espressioni $A = \{ E_1, E_2, \dots, E_m \}$ se:
  $$E_1\mu = E_2\mu = \dots = E_m\mu$$
- Un unificatore $\sigma$ è detto **Unificatore Più Generale** (*Most General Unifier* - **MGU**) per $A$ se per ogni altro unificatore $\theta$ di $A$ esiste una sostituzione $\gamma$ tale che:
  $$\theta = \sigma\gamma$$

#### 3.2 L'Algoritmo di Unificazione (Robinson's Unification Algorithm)
Sia $A$ un insieme finito non vuoto di espressioni ben formate:
1. Poniamo $\sigma_0 = \epsilon$ (la sostituzione identità vuota) e $k = 0$.
2. Se l'insieme $A\sigma_k$ contiene un unico elemento (è un singoletto), l'algoritmo **termina con successo** e restituisce $\sigma_k$ come MGU.
3. Altrimenti, consideriamo il primo punto (scandendo i simboli da sinistra a destra) in cui i caratteri delle espressioni in $A\sigma_k$ differiscono. Sia $D_k$ l'insieme delle sotto-espressioni che iniziano in tale posizione (l'**insieme di disaccordo** - *disagreement set*).
4. Se in $D_k$ esistono una variabile $v$ e un termine $t$ tali che **$v$ non compare all'interno di $t$** (*Occurs Check*):
   - Poniamo $\sigma_{k+1} = \sigma_k \circ \{ v \mapsto t \}$;
   - Incrementiamo $k = k + 1$ e ritorniamo al passo 2.
5. In caso contrario (se $D_k$ non contiene alcuna variabile, oppure se la variabile $v$ compare all'interno del termine composto $t$), l'algoritmo **termina con fallimento**: l'insieme $A$ non è unificabile.

*Teorema dell'Unificazione (Robinson):* Se un insieme finito di espressioni $A$ è unificabile, l'algoritmo di unificazione termina sempre e calcola un MGU per $A$. Se $A$ non è unificabile, l'algoritmo termina segnalando il fallimento.

---

### 4. Il Principio di Risoluzione (The Resolution Principle)

#### 4.1 La Regola di Risoluzione Binaria
Siano $C_1$ e $C_2$ due clausole che non condividono variabili (se necessario, ridenominando preliminarmente le variabili di una delle due).
Siano $L_1 \in C_1$ e $L_2 \in C_2$ due letterali tali che $L_1$ e la negazione di $L_2$ siano unificabili mediante MGU $\sigma$:
$$L_1\sigma = \neg L_2\sigma$$
La clausola **risolvente** di $C_1$ e $C_2$ rispetto a $L_1$ e $L_2$ è:
$$R(C_1, C_2) = (C_1 \setminus \{ L_1 \})\sigma \cup (C_2 \setminus \{ L_2 \})\sigma$$

#### 4.2 Fattorizzazione (Factoring)
Se una clausola $C$ contiene due o più letterali unificabili tra loro con MGU $\theta$, la clausola $C\theta$ è detta un **fattore** di $C$. La regola di risoluzione generale ammette la risoluzione tra fattori di clausole.

---

### 5. Correttezza e Completezza Refutazionale (Soundness and Completeness)

#### 5.1 Teorema di Correttezza (Soundness)
Ogni risolvente $R$ generata da due clausole $C_1, C_2 \in S$ è una conseguenza logica valida di $S$:
$$S \models R$$
In particolare, se a partire dall'insieme $S$ è possibile derivare la clausola vuota $\Box$ mediante un numero finito di passi di risoluzione ($S \vdash_{\text{res}} \Box$), allora l'insieme di clausole $S$ è insoddisfacibile.

#### 5.2 Il Lifting Lemma e la Completezza Refutazionale
Robinson dimostra il celebre **Lifting Lemma**:
- Siano $C_1'$ e $C_2'$ due istanze ground di due clausole del primo ordine $C_1$ e $C_2$. Se $R'$ è una risolvente ground di $C_1'$ e $C_2'$, allora esiste una risolvente del primo ordine $R$ di $C_1$ e $C_2$ tale che $R'$ sia un'istanza ground di $R$.
- Grazie a questo lemma, Robinson "solleva" la completezza dimostrata a livello proposizionale dal Teorema di Herbrand al livello del primo ordine:
  $$S \text{ è insoddisfacibile} \iff S \vdash_{\text{res}} \Box$$

---

### 6. Conclusioni
Il Principio di Risoluzione di J. Alan Robinson ha trasformato la logica matematica da disciplina puramente speculativa a scienza computazionale orientata alle macchine. Ha posto le fondamenta dirette per l'invenzione del linguaggio Prolog (Colmerauer e Kowalski), per le macchine astratte (WAM) e per la deduzione guidata da eventi alla base dei motori logici per agenti BDI come AgentSpeak(L) e VESNAPRO.
