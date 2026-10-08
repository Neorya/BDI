# Unification: A Multidisciplinary Survey

**Autore:** Kevin Knight  
**Anno:** 1989  
**Rivista:** *ACM Computing Surveys (CSUR)*, Vol. 21, Fascicolo 1, pp. 93–124  
**DOI / Link:** [10.1145/62029.62030](https://doi.org/10.1145/62029.62030)  
**File Associato:** `Unification_A_Multidisciplinary_Survey_Knight.pdf`

---

## 1. Obiettivo e Tesi Principale
Il survey di Kevin Knight è una delle trattazioni panoramiche più celebri e autorevoli sull'operazione di **unificazione** in informatica. Knight analizza come l'unificazione rappresenti il nucleo computazionale comune a molteplici discipline distinte: dalla dimostrazione automatica di teoremi, alla programmazione logica (Prolog), all'elaborazione del linguaggio naturale (grammatiche basate su unificazione come DCG, LFG, HPSG), ai linguaggi funzionali con inferenza di tipo (algoritmo W di Hindley-Milner), fino ai sistemi a regole esperte.

---

## 2. Architettura e Concetti Chiave

### 2.1 Tassonomia degli Algoritmi di Unificazione
Knight classifica dettagliatamente le famiglie algoritmiche di unificazione nel primo ordine:
1. **Algoritmo Ingenuo di Robinson (1965):** Complessità temporale e spaziale esponenziale dovuta alla copia di termini.
2. **Algoritmo di Corbin e Bidoit (1983):** Rappresentazione a grafo orientato aciclico (DAG) che elimina le copie ridondanti, portando la complessità a quadratica $O(n^2)$.
3. **Algoritmi Quasi-Lineari (Martelli e Montanari 1982):** Basati su multi-equazioni e partizioni con complessità $O(n \cdot G(n))$.
4. **Algoritmi Lineari (Paterson e Wegman 1978):** Complessità lineare rigorosa $O(n)$ ottenuta tramite ordinamento topologico dei grafi e partizionamento sistematico, ma con costanti nascoste elevate che ne riducono l'efficacia pratica per termini di piccole dimensioni.

### 2.2 Unificazione con Teorie Equazionali ($E$-Unification)
Il survey introduce l'unificazione modulo teorie algebriche:
- Unificazione associativa ($A$), commutativa ($C$), associativa-commutativa ($AC$);
- Dimostra che l'aggiunta di assiomi algebrici trasforma il problema da deterministico a un problema con insiemi multipli o infiniti di unificatori massimali.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Scelta dell'Algoritmo per il Runtime C++:** Il survey di Knight evidenzia che gli algoritmi strettamente lineari (Paterson-Wegman) possiedono costanti iniziali elevate che li rendono meno performanti nella pratica per termini di arità ridotta. Questa analisi ha guidato la scelta ingegneristica in *VESNAPRO*: implementare un unificatore quasi-lineare basato su Disjoint-Set Union-Find (Tarjan), che combina un overhead minimo per termini piccoli con eccellente scalabilità asintotica.
2. **Quadro Teorico del Capitolo Background:** Le classificazioni e i confronti di complessità discussi da Knight sono direttamente integrati nel Capitolo 2 della tesi.
