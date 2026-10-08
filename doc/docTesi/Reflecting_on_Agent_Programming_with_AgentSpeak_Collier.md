# Reflecting on Agent Programming with AgentSpeak(L)

**Autori:** Rem W. Collier, Seán Russell, David Lillis  
**Anno:** 2015  
**Atti di Conferenza:** *PRIMA 2015: Principles and Practice of Multi-Agent Systems*, Lecture Notes in Computer Science (LNCS), Vol. 9387, pp. 351–366, Springer  
**DOI / Link:** [10.1007/978-3-319-25524-8_22](https://doi.org/10.1007/978-3-319-25524-8_22)  
**File Associato:** `Reflecting_on_Agent_Programming_with_AgentSpeak_Collier.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 2015, Rem W. Collier (University College Dublin, creatore della piattaforma ASTRA) e i suoi colleghi presentano a PRIMA 2015 un'indagine critica e sperimentale di straordinaria importanza per la comunità AOP. Gli autori analizzano il paradosso storico di AgentSpeak(L): pur essendo il linguaggio teoricamente più acclamato ed elegante per agenti BDI, le sue implementazioni concrete (in primis Jason) sono rimaste per quasi un ventennio confinate ad **interpreti software dinamici a tempo di esecuzione**. Collier et al. esplorano la strada della **compilazione AOT di AgentSpeak(L)** traducendone la sintassi e la semantica operazionale verso il linguaggio orientato agli agenti ibrido **ASTRA** e verso il codice bytecode **Java**, analizzando i guadagni di prestazioni e i problemi irrisolti.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction and Historical Context
- Ripercorre l'origine di AgentSpeak(L) e la sua transizione attraverso Jason, notando come l'interpretazione pura mantenga un'elevata flessibilità dinamica ma paghi un prezzo elevatissimo in termini di consumo di memoria e velocità di calcolo.
- Obiettivo del lavoro: valutare se la compilazione diretta di AgentSpeak(L) verso un linguaggio di programmazione general-purpose compilato (Java/ASTRA) sia fattibile preservandone la semantica operazionale.

### Sezione 2: Background: AgentSpeak(L) vs. ASTRA
- **ASTRA:** Linguaggio ad agenti moderno sviluppato da Collier che combina la programmazione guidata da regole BDI con la tipizzazione statica e la sintassi simile a Java.
- **Le Sfide della Traduzione:**
  - *Mappatura delle Credenze:* Come tradurre atomi e letterali logici di primo ordine in strutture Java tipizzate;
  - *Mappatura dei Piani:* Come trasformare il matching ricorsivo dei contesti e l'unificazione in blocchi di codice imperativo con branching ottimizzato;
  - *Gestione dello Stack delle Intenzioni:* Gestione cooperativa delle intenzioni concorrenti senza incorrere in overhead eccessivo di thread di sistema.

### Sezione 3: The AgentSpeak-to-ASTRA Compiler Architecture
- Gli autori presentano la pipeline di compilazione sviluppata in ANTLR e Java:
  1. *Lexing & Parsing:* Parsing della grammatica formale di AgentSpeak(L);
  2. *AST Generation:* Costruzione dell'albero sintattico astratto con analisi dei tipi;
  3. *Code Transformation:* Riscrittura dei trigger e delle condizioni di guardia in costrutti nativi di ASTRA;
  4. *Code Generation:* Emissione di classi sorgente Java compilate direttamente tramite il compilatore `javac`.

### Sezione 4: Performance Evaluation and Benchmarks
La sezione presenta i risultati empirici del confronto tra l'interprete **Jason** e il codice AgentSpeak compilato in **ASTRA/Java**:
- **Benchmark di Iterazione ed Espansione Intenzioni:** Il codice compilato esegue i cicli decisionali a una velocità da **5 a 10 volte superiore** rispetto all'interprete Jason.
- **Consumo di Memoria:** Riduzione marcata del footprint di memoria heap grazie all'eliminazione delle strutture dati ausiliarie dell'interprete dinamico.

### Sezione 5: Discussion and Limitations of the Java Ecosystem
Nonostante gli eccellenti risultati, gli autori evidenziano con grande lucidità i limiti invalicabili dell'approccio:
- Il codice generato rimane confinato all'ecosistema **Java / JVM**;
- Persistono le pause incontrollabili di **Garbage Collection (GC)**, che generano jitter temporale fatale per applicazioni interattive o simulazioni ad alto frame rate;
- L'integrazione con motori di simulazione grafici o fisici nativi (Scritti in C++ come Unreal Engine o Godot) richiede ancora bridge IPC complessi (JNI, socket, shared memory).

### Sezione 6: Related Work and Conclusion
- Sintesi dei risultati e constatazione che la compilazione AOT rappresenta l'unica strada percorribile per traghettare la programmazione orientata agli agenti verso l'ingegneria del software ad alte prestazioni.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **La Correzione della Citazione nella Tesi:**
   Questo è l'articolo autentico e verificato che abbiamo corretto nel `.bib` (`collier2015astra` / `collier2015reflecting`, PRIMA 2015) e citato in `TEXsi/related.tex:269`.
2. **Il Passo Successivo Compiuto da VESNAPRO C++:**
   *VESNAPRO* raccoglie esattamente il testimone e la sfida conclusiva posta da Collier et al.:
   - Invece di fermarsi alla compilazione verso Java/JVM (subendone ancora le pause di garbage collection), il nostro progetto spinge la compilazione AOT di AgentSpeak(L) direttamente verso **C++17 nativo**;
   - Risolve definitivamente la sfida dell'integrazione nei game engine eseguendo gli agenti in-process in Godot 4 via GDExtension a 60 FPS senza alcuna pausa di GC.
