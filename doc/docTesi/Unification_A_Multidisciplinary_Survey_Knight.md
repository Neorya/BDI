# Unification: A Multidisciplinary Survey

**Autore:** Kevin Knight  
**Anno:** 1989  
**Rivista:** *ACM Computing Surveys (CSUR)*, Vol. 21, Fascicolo 1, pp. 93–124  
**DOI / Link:** [10.1145/62029.62030](https://doi.org/10.1145/62029.62030)  
**File Associato:** `Unification_A_Multidisciplinary_Survey_Knight.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel marzo del 1989, Kevin Knight (allora presso la Carnegie Mellon University) pubblica su *ACM Computing Surveys* un lavoro enciclopedico magistrale. Knight si propone di abbattere le barriere tra le diverse discipline dell'informatica, evidenziando come l'operazione di **unificazione** costituisca il filo rosso e il nucleo computazionale comune a campi apparentemente slegati: dalla dimostrazione automatica di teoremi, alla programmazione logica (Prolog), all'elaborazione del linguaggio naturale (grammatiche di unificazione), ai linguaggi funzionali tipizzati (algoritmo W di inferenza di tipi di Milner), fino ai sistemi esperti basati su regole di produzione.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Survey

### Sezione 1: Introduction and Scope
- **La Definizione Intuitiva di Unificazione:** Il processo di prendere due descrizioni simboliche potenzialmente incomplete e trovare una specificazione comune coerente che le renda identiche.
- **La Mappa delle Applicazioni:** Knight traccia la tassonomia delle aree che utilizzano l'unificazione: theorem provers (risoluzione), linguaggi di programmazione (Prolog, ML, Hope), linguistica computazionale (LFG, DCG, PATR-II), intelligenza artificiale simbolica.

### Sezione 2: First-Order Term Unification (Algoritmi a Confronto)
Knight offre la più chiara disamina comparativa mai scritta sulle quattro famiglie classiche di algoritmi di unificazione del primo ordine:
1. **Algoritmo di Robinson (1965):**
   - Basato su stringhe e sostituzioni sintattiche esplicite;
   - Complessità esponenziale $O(2^n)$ nel caso pessimo dovuta all'occur-check e alla duplicazione dei termini.
2. **Algoritmo di Corbin e Bidoit (1983):**
   - Rappresentazione a grafo orientato aciclico (DAG) con condivisione di memoria;
   - Evita la riscrittura fisica dei termini;
   - Complessità temporale quadratica $O(n^2)$, empiricamente eccellente per la maggior parte dei casi pratici.
3. **Algoritmo di Martelli e Montanari (1982):**
   - Basato su multi-equazioni e trasformazione di sistemi di equazioni;
   - Complessità quasi-lineare $O(n \cdot G(n))$ mediante l'uso di partizioni;
   - Ottimo bilanciamento tra velocità teorica e semplicità implementativa.
4. **Algoritmo di Paterson e Wegman (1978):**
   - Algoritmo a complessità strettamente lineare $O(n)$ in tempo e spazio;
   - Utilizza ordinamento topologico inverso e partizionamento sistematico;
   - Knight evidenzia il limite pratico: costanti nascoste elevate e sovrastrutture dati complesse che lo rendono spesso più lento degli altri algoritmi su espressioni ordinarie.

### Sezione 3: Unification in Theorem Proving and Logic Programming
- Il ruolo dell'unificazione come meccanismo di inferenza e contemporaneamente come meccanismo di passaggio parametri e costruzione dati in Prolog.
- Analisi della controversa scelta pratica di omettere l'**Occur-Check** nella maggior parte degli interpreti Prolog commerciali per ragioni di velocità, con disamina dei rischi di unsoundness logica (termini ciclici infiniti).

### Sezione 4: Graph Unification and Feature Structures in NLP
- **Feature Structures (Strutture di Tratti):** Matrici di attributo-valore utilizzate nella linguistica computazionale moderna (es. accordo grammaticale: `[cat: noun, num: plur, pers: 3]`).
- **Graph Unification:** Unificazione operante su grafi orientati aciclici rientranti non posizionali, dove l'ordine degli argomenti è irrilevante ed è ammessa la disgiunzione di valori.

### Sezione 5: Equational Unification ($E$-Unification)
Knight affronta l'unificazione modulo teorie algebriche:
- **Teorie C, A, AC:** Unificazione con operatori commutativi (es. $x + y = y + x$), associativi (es. stringhe concatenate) o entrambi.
- **Molteplicità degli Unificatori:** Dimostrazione che l'unificazione AC può generare insiemi multipli di unificatori più generali (finiti ma combinatoriamente esplosivi), richiedendo algoritmi basati sulla risoluzione di sistemi di equazioni diofantee lineari.

### Sezione 6: Higher-Order Unification and Extensions
- Breve disamina dell'unificazione nel $\lambda$-calcolo e dei risultati di indecidibilità di Huet e Goldfarb.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Guida alla Scelta dell'Algoritmo di Unificazione:**
   L'analisi comparativa di Knight nella Sezione 2 è stata decisiva per la progettazione del nostro runtime C++:
   - Knight dimostra che l'algoritmo lineare di Paterson-Wegman ha un overhead costante eccessivo per formule di piccole dimensioni;
   - Questa conclusione ha orientato la nostra scelta verso l'algoritmo quasi-lineare basato su Disjoint-Set Union-Find (Tarjan), che combina un overhead di inizializzazione nullo con complessità praticamente lineare.
2. **Struttura Didattica del Capitolo Background:**
   La suddivisione tassonomica presentata da Knight è stata adottata integralmente nella stesura della Sezione 2.3 della tesi (`TEXsi/background.tex`), offrendo una trattazione comparativa impeccabile.
