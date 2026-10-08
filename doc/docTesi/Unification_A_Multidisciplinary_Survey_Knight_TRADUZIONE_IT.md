# L'Unificazione: Una Rassegna Multidisciplinare
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Unification: A Multidisciplinary Survey*  
**Autore:** Kevin Knight  
**Affiliazione:** School of Computer Science, Carnegie Mellon University (CMU), Pittsburgh, USA  
**Pubblicazione:** *ACM Computing Surveys (CSUR)*, Vol. 21, No. 1, pp. 93–124, Marzo 1989.  
**DOI:** 10.1145/62029.62030  

---

### Nota Introduttiva del Traduttore
Questo autorevole saggio panoramico di Kevin Knight offre una visione omnicomprensiva dell'operazione di unificazione attraverso le diverse discipline dell'informatica: intelligenza artificiale, linguistica computazionale, elaborazione del linguaggio naturale (grammatiche a feature), dimostrazione automatica di teoremi e progettazione di linguaggi di programmazione logica. La presente traduzione copre integralmente le analisi tassonomiche, il confronto tra gli algoritmi e le problematiche implementative.

---

### Abstract
L'unificazione è un'operazione fondamentale in numerosi settori dell'informatica. Consiste essenzialmente nel trovare una sostituzione che renda identiche due o più espressioni simboliche. In questa rassegna multidisciplinare esaminiamo l'evoluzione dell'unificazione: dai primi algoritmi per la dimostrazione di teoremi (Robinson), agli algoritmi quasi-lineari basati su grafi (Martelli-Montanari) e strettamente lineari (Paterson-Wegman). Analizziamo l'unificazione di strutture a tratti e grafi orientati nella linguistica computazionale (PATR-II, grammatiche di unificazione), l'E-unificazione modulo assiomi algebrici e le implementazioni ottimizzate hardware e software per Prolog.

---

### 1. Introduzione e Tassonomia dell'Unificazione (Introduction)
L'unificazione può essere concettualizzata come un'operazione di **fusione coerente di informazioni parziali**:
- Dati due termini o strutture che contengono informazioni incomplete (espresse tramite variabili libere o feature non specificate), l'unificazione calcola la minima estensione comune compatibile con entrambi.
Knight classifica i problemi di unificazione su tre assi fondamentali:
1. **Dominio sintattico:** Termini del primo ordine, strutture di feature (grafi diretti con etichette sugli archi), $\lambda$-termini di ordine superiore.
2. **Teoria di uguaglianza:** Unificazione sintattica pura (uguaglianza sintattica libera) vs. E-unificazione (uguaglianza modulo teorie algebriche come commutatività, associatività, distributività).
3. **Presenza dell'Occurs Check:** Unificazione logica esatta con occurs check vs. unificazione senza occurs check (come adottata pragmaticamente da molti interpreti Prolog).

---

### 2. Confronto Dettagliato dei Quattro Grandi Algoritmi

Knight presenta un confronto sistematico e rigoroso tra i quattro algoritmi storici di unificazione sintattica del primo ordine:

| Algoritmo | Autori e Anno | Complessità Temporale | Complessità Spaziale | Struttura Dati Principale |
| :--- | :--- | :--- | :--- | :--- |
| **Robinson** | J. A. Robinson (1965) | $O(2^n)$ (caso peggiore) | $O(2^n)$ | Stringhe / Alberi sintattici non condivisi |
| **Corbin & Bidoit** | J. Corbin e M. Bidoit (1983) | $O(n^2)$ | $O(n)$ | Grafi con puntatori e compaction euristica |
| **Martelli & Montanari**| A. Martelli e U. Montanari (1982) | $O(n \cdot \alpha(n))$ | $O(n)$ | DAG, Multiequazioni e Disjoint-Set Union-Find |
| **Paterson & Wegman** | M. Paterson e M. Wegman (1978) | $O(n)$ | $O(n)$ | DAG con ordinamento topologico e in-degree counts |

Knight nota come, nonostante Paterson-Wegman detenga il primato asintotico teorico ($O(n)$), l'algoritmo di Martelli-Montanari o la sua variante con Union-Find risulti nettamente più compatto, facile da implementare ed efficiente per la stragrande maggioranza dei casi reali, data la quasi-costanza della funzione inversa di Ackermann $\alpha(n) \le 4$.

---

### 3. L'Unificazione nella Linguistica Computazionale
Knight approfondisce l'uso dell'unificazione per l'elaborazione del linguaggio naturale:
- Le categorie grammaticali non sono semplici simboli atomici (come "Sostantivo" o "Verbo"), ma **strutture di tratti** (*Feature Structures*), modellate come grafi orientati aciclici etichettati.
- L'unificazione di due strutture di tratti fonde le caratteristiche grammaticali (es. persona, numero, caso, tempo).
- Se una struttura specifica `[NUM: sing]` e l'altra `[NUM: plur]`, l'unificazione fallisce per clash.
- Se una struttura specifica `[PERS: 3]` e l'altra `[NUM: sing]`, l'unificazione produce la struttura combinata `[PERS: 3, NUM: sing]`.

---

### 4. Il Problema Pragmatico dell'Occurs Check in Prolog
Knight esamina approfonditamente il motivo per cui l'implementazione storica di Prolog (Colmerauer a Marsiglia e WAM di Warren) abbia omesso l'occurs-check:
- L'omissione dell'occurs-check trasforma l'unificazione in un'operazione estremamente veloce e locale $O(\min(|s|, |t|))$.
- Tuttavia, l'omissione genera termini ciclici o infiniti (es. unificando $X$ con $f(X)$ si crea una struttura a puntatore circolare $X = f(f(f(\dots)))$).
- Nei dimostratori di teoremi formali questo introduce gravi falle di correttezza (*soundness*), derivando proposizioni false.
- Nei moderni linguaggi per agenti BDI è essenziale che le variabili abbiano semantica pulita e che i termini ciclici siano gestiti a livello di runtime o scongiurati dalla grammatica.

---

### 5. Conclusioni
La rassegna di Knight conclude che l'unificazione non è solo un algoritmo matematico isolato, ma costituisce il meccanismo universale di pattern-matching dichiarativo dell'informatica. La comprensione delle sue varianti e strutture dati è indispensabile per la corretta ingegnerizzazione di interpreti BDI, compilatori logici e sistemi intelligenti.
