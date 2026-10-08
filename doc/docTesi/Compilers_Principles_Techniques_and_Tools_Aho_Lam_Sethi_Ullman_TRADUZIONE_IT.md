# Compilatori: Principi, Tecniche e Strumenti
## Traduzione Accademica ed Estesa dei Capitoli Chiave in Lingua Italiana

**Titolo Originale:** *Compilers: Principles, Techniques, and Tools* (Second Edition - "The Dragon Book")  
**Autori:** Alfred V. Aho, Monica S. Lam, Ravi Sethi e Jeffrey D. Ullman  
**Affiliazioni:** Columbia University, Stanford University e Avaya Labs  
**Pubblicazione:** *Addison-Wesley*, Pearson Education, Boston, MA, USA, 2006.  
**ISBN:** 978-0-321-48681-3  

---

### Abstract dell'Opera
Il *Dragon Book* di Aho, Lam, Sethi e Ullman è universalmente riconosciuto come il testo cardine mondiale per la teoria, i principi matematici e la costruzione pratica di compilatori, interpreti e traduttori di linguaggi formali. L'opera formalizza le grammatiche, gli automi a stati finiti, le tecniche di parsing deterministico, la semantica diretta dalla sintassi e l'ottimizzazione del codice macchina. Questa trattazione traduce ed espone approfonditamente i capitoli e le sezioni fondamentali dell'opera citati nella tesi di laurea: l'architettura della pipeline del compilatore e i transpiler sorgente-a-sorgente (Capitolo 1), l'analisi lessicale e gli automi finiti deterministici (Capitolo 3), le grammatiche libere da contesto, il parsing LL/LR e la costruzione dell'AST (Capitolo 4), la traduzione diretta dalla sintassi e le symbol tables (Capitoli 5 e 6), e la generazione di codice target compilato (Capitoli 8 e 9).

---

### Capitolo 1: L'Architettura Generale di un Compilatore (Compiler Architecture)

#### 1.1 Compilatori vs. Interpreti vs. Transpiler
Gli autori classificano i traduttori di linguaggi formali in tre categorie:
1. **Compilatori Tradizionali:** Traducono un programma scritto in un linguaggio sorgente di alto livello direttamente nel codice macchina o assembly della CPU target.
2. **Interpreti:** Eseguono direttamente le operazioni specificate nel programma sorgente istruzione per istruzione, senza produrre preventivamente un eseguibile binario autonomo.
3. **Transpiler (Compilatori Sorgente-a-Sorgente):** Traducono un programma scritto in un linguaggio specifico di dominio (DSL) in codice sorgente scritto in un linguaggio mainstream di sistema (come il C++). Questo approccio consente di combinare l'alta espressività del DSL con l'estrema efficienza e le ottimizzazioni del compilatore target.

#### 1.2 La Pipeline a Due Fasi: Front-End e Back-End
Qualsiasi compilatore moderno si articola in due macro-sezioni indipendenti:
- **Front-End (Fase di Analisi):** Scansiona il testo sorgente, verifica la correttezza formale e costruisce una rappresentazione intermedia astratta (IR) indipendente dalla macchina bersaglio:
  $$\text{Codice Sorgente} \xrightarrow{\text{Lexer}} \text{Token} \xrightarrow{\text{Parser}} \text{AST} \xrightarrow{\text{Semantic Checker}} \text{AST Decorato}$$
- **Back-End (Fase di Sintesi):** Percorre la rappresentazione intermedia e genera il codice del linguaggio target applicando ottimizzazioni:
  $$\text{AST Decorato} \xrightarrow{\text{Optimizer}} \text{IR Ottimizzata} \xrightarrow{\text{Code Generator}} \text{Codice Target (C++)}$$

---

### Capitolo 3: Analisi Lessicale (Lexical Analysis)

#### 3.1 Il Ruolo del Lexer
L'analizzatore lessicale (*Lexer* o *Scanner*) scansiona il flusso lineare di caratteri del testo sorgente, scarta spazi bianchi e commenti, e aggrega i lessemi in unità minime significative denominate **Token**:
$$\langle \text{TokenType}, \text{Attributo} \rangle$$
Ad esempio, la riga AgentSpeak `+!cleared(X) : true <- move(X).` viene convertita nello stream di token:
`[PLUS_ACHIEVE, IDENT("cleared"), LPAREN, VAR("X"), RPAREN, COLON, TRUE, ARROW, IDENT("move"), LPAREN, VAR("X"), RPAREN, DOT]`

#### 3.2 Dalle Espressioni Regolari agli Automi a Stati Finiti
Aho et al. formalizzano la traduzione automatica:
1. I token sono definiti formalmente mediante **Espressioni Regolari (Regex)**;
2. L'**Algoritmo di Thompson** converte le espressioni regolari in un Automa a Stati Finiti Non-Deterministico (NFA) con $\epsilon$-transizioni;
3. La **Costruzione dei Sottoinsiemi (Subset Construction)** trasforma l'NFA in un Automa a Stati Finiti Deterministico (DFA) equivalente;
4. L'**Algoritmo di Minimizzazione di Hopcroft** riduce il numero di stati del DFA al minimo assoluto.
Un lexer implementato a DFA garantisce un'elaborazione in tempo strettamente lineare $O(N)$ rispetto al numero di caratteri del file.

---

### Capitolo 4: Analisi Sintattica (Syntax Analysis)

#### 4.1 Grammatiche Libere da Contesto (Context-Free Grammars - CFG)
La sintassi del linguaggio è definita mediante una grammatica $G = \langle V_N, V_T, P, S \rangle$:
- $V_N$: simboli non-terminali;
- $V_T$: simboli terminali (i token del lexer);
- $P$: produzioni della forma $A \to \alpha$;
- $S$: simbolo iniziale della grammatica.

#### 4.2 Parsing Top-Down vs. Bottom-Up
- **Parsing Top-Down a Discesa Ricorsiva (Recursive Descent / LL(k)):**
  - Costruisce l'albero di derivazione partendo dal simbolo iniziale $S$ e procedendo verso le foglie.
  - Per grammatiche LL(1) non ambigue prive di ricorsione sinistra, ogni non-terminale viene implementato direttamente come una funzione C++ che consulta il prossimo token (*lookahead*).
- **Parsing Bottom-Up (LR(k) / LALR):**
  - Riduce i token verso la radice mediante una tabella di transizione ad automa a stack con operazioni di *Shift* (accumula token sullo stack) e *Reduce* (sostituisce una sequenza di simboli con il corrispondente non-terminale $A$).

#### 4.3 L'Abstract Syntax Tree (AST)
Il prodotto primario del parser è l'**AST (Albero Sintattico Astratto)**:
- Elimina la punteggiatura superflua (parentesi, punti, virgole);
- Ciascun nodo modella un'entità concettuale di primo livello del linguaggio:
  - `AgentNode`: contiene la lista di piani e credenze;
  - `PlanNode`: contiene il trigger (`TriggerNode`), il contesto (`ContextNode`) e il corpo (`BodyNode`);
  - `LiteralNode`: predicato con argomenti;
  - `ActionNode`: azione fisica invocata.

---

### Capitoli 5 e 8: Traduzione Diretta dalla Sintassi e Generazione di Codice C++

#### 5.1 Syntax-Directed Translation (SDT)
Associa definizioni semantiche e azioni operative direttamente ai nodi dell'albero:
- Durante l'attraversamento dell'AST, vengono calcolati gli attributi ereditati (dall'alto verso il basso) e sintetizzati (dal basso verso l'alto);
- La **Symbol Table** memorizza lo scope delle variabili logiche per garantire che le variabili nel contesto del piano unifichino con quelle del corpo.

#### 5.2 Generazione di Codice (Code Generation nel Transpiler)
Il generatore di codice visita l'AST (tramite il pattern *Visitor*):
- Ciascun piano dichiarativo BDI viene transpilato direttamente in una funzione nativa C++ compilata AOT;
- L'unificazione logica del contesto viene trasformata in catene di `if (term_a == term_b)` staticamente ottimizzate dal compilatore;
- Questo elimina completamente la necessità di un interprete logico runtime a stringhe, massimizzando il throughput hardware.

---

### Rilevanza per la Tesi di Laurea
La teoria del Dragon Book ha guidato integralmente la progettazione del transpiler **BDI_AGENT**:
- Scrittura del Lexer a token;
- Costruzione del Parser a discesa ricorsiva per la grammatica AgentSpeak;
- Generazione delle strutture dati AST;
- Sintesi del codice sorgente C++ moderno integrabile nei motori di simulazione grafica.
