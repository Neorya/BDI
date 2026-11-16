# A Rehabilitation of Robinson's Unification Algorithm
**Autori:** Jacques Corbin, Michel Bidoit  
**Anno:** 1983  
**Pubblicazione:** *Proceedings of the IFIP 9th World Computer Congress (IFIP '83)*, pp. 909–914, Elsevier (North-Holland)  
**Titolo Originale:** *A Rehabilitation of Robinson's Unification Algorithm*  
**Sintesi delle Parti Chiave ad Uso Tesi**

---

## 1. Contesto e Problema dell'Algoritmo di Robinson (1965)

L'algoritmo originale di unificazione di Robinson (1965) presentava complessità esponenziale nel caso peggiore, principalmente a causa di:
- creazione ripetuta di copie dei termini applicando le sostituzioni a ogni passo;
- duplicazione ridondante di sotto-termini identici (es. $f(X, X)$ dove $X$ cresce a ogni passo).

---

## 2. La Soluzione di Corbin e Bidoit (1983)

Corbin e Bidoit mostrano che l'algoritmo di Robinson può essere "riabilitato" mantenendone la semplicità strutturale ma cambiando la rappresentazione dei termini:
1. **Rappresentazione a DAG (*Directed Acyclic Graph* / Structure Sharing):** i termini non vengono duplicati ad albero, ma condividono i sotto-termini tramite puntatori/nodi di grafo.
2. **Binding diretto delle variabili in-place:** invece di ricostruire i termini applicando la sostituzione $\theta$, ogni variabile mantiene un riferimento diretto al termine a cui è legata.
3. **Complessità quadratica $\mathcal{O}(n^2)$ (e pratica quasi lineare):** eliminando l'esplosione esponenziale delle copie, l'algoritmo scende al caso peggiore $\mathcal{O}(n^2)$ e risulta estremamente competitivo nella pratica rispetto ad algoritmi asintoticamente lineari ma con overhead costante maggiore (come Paterson–Wegman).

---

## 3. Rilevanza per *VESNAPRO C++*

- Spiega perché l'unificazione sintattica classica (come in interpreti tradizionali) ha costo fino a $\mathcal{O}(n^2)$, e motiva l'uso di strutture di equivalenza dedicate (Union-Find / Disjoint-Set) con complessità $\mathcal{O}(n\alpha(n))$ e basso overhead costante in C++17.
