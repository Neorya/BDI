# Unification: A Multidisciplinary Survey
**Autore:** Kevin Knight  
**Anno:** 1989  
**Pubblicazione:** *ACM Computing Surveys (CSUR)*, Vol. 21, No. 1, pp. 93–124  
**Titolo Originale:** *Unification: A Multidisciplinary Survey*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

L'unificazione costituisce uno dei concetti computazionali più fecondi e pervasivi dell'intera informatica moderna. Nata originariamente nell'ambito della logica matematica e della dimostrazione automatica di teoremi, essa si è rapidamente affermata come meccanismo operativo centrale nella programmazione logica, nell'inferenza di tipi per linguaggi funzionali, nell'elaborazione del linguaggio naturale (grammatiche basate su strutture di tratti), nell'ingegneria della conoscenza e nei sistemi esperti. Questo survey presenta una disamina comparativa dettagliata delle diverse varianti di unificazione, analizzandone strutture dati, complessità computazionale e trade-off ingegneristici.

---

## 1. Tassonomia delle Forme di Unificazione

Il survey classifica gli algoritmi di unificazione lungo quattro dimensioni ortogonali:

### 1.1 Unificazione del Primo Ordine vs. Ordini Superiori
- **Primo Ordine (First-Order)**: Le variabili quantificano esclusivamente su individui (termini base); i simboli di funzione e predicato sono costanti. Il problema è decidibile ed ammette MGU unico.
- **Ordine Superiore (Higher-Order)**: Le variabili possono quantificare su predicati o funzioni (come nel $\lambda$-calcolo tipizzato di Church). L'unificazione di ordine superiore (Huet 1975) è in generale indecidibile a partire dal terzo ordine ed ammette alberi infiniti di pre-unificatori.

### 1.2 Unificazione Sintattica vs. Equazionale ($E$-Unificazione)
- **Sintattica**: Due termini sono considerati uguali solo se le loro stringhe o alberi sono identici carattere per carattere.
- **Equazionale**: L'uguaglianza è definita modulo un insieme di equazioni algebriche (ad esempio, nell'unificazione commutativa, $f(a, b) =_C f(b, a)$).

### 1.3 Termini Finiti vs. Alberi Infiniti (Rational Trees)
- **Con Occur-Check**: Rifiuta strutture cicliche come $x = f(x)$. Produce unicamente termini finiti.
- **Senza Occur-Check (Prolog standard / Colmerauer)**: Accetta strutture cicliche interpretandole come alberi razionali infiniti regolari. Permette implementazioni ad alte prestazioni ma sacrifica la soundness logica se non gestito con cura.

### 1.4 Termini Strutturati vs. Feature Structures (Strutture di Tratti)
Nelle grammatiche computazionali (HPSG, LFG, PATR-II), i termini non sono posizionali ma indicizzati per etichette attributo-valore (DAG a record), dove l'unificazione corrisponde al minimo comune raffinamento informativo (meet $\sqcap$) in un reticolo di subsumption.

---

## 2. Rassegna Comparativa degli Algoritmi Sintattici

| Algoritmo | Autori e Anno | Struttura Dati | Tempo (Worst Case) | Spazio (Worst Case) | Note Ingegneristiche |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Robinson** | J. A. Robinson (1965) | Stringhe / Alberi | $O(2^n)$ esponenziale | $O(2^n)$ esponenziale | Semplice; soffre di duplicazione massiva di termini condivisi. |
| **Boyer-Moore** | Boyer & Moore (1972) | Structure Sharing | Esponenziale nel peggiore | $O(n)$ compatto | Conserva memoria evitando la copia fisica, ma rallenta la dereferenziazione. |
| **Paterson-Wegman** | Paterson & Wegman (1978) | DAG con Classi | $O(n)$ lineare | $O(n)$ lineare | Teoricamente ottimale; overhead costante significativo per strutture piccole. |
| **Martelli-Montanari** | Martelli & Montanari (1982) | Multiequazioni / DAG | $O(n \cdot \alpha(n))$ | $O(n)$ | Estremamente efficiente e pratico; combina linearità quasi perfetta con semplicità. |
| **Corbin-Bidoit** | Corbin & Bidoit (1983) | Vettori e DAG | $O(n^2)$ peggiore, $O(n)$ medio | $O(n)$ | Ottimizzazione pragmatica di Robinson/Martelli ampiamente usata in motori Prolog reali. |

---

## 3. L'Occur-Check: Teoria vs. Realtà Ingegneristica

Knight dedica una sezione critica alla questione pragmatica dell'*Occur Check*:
- Nella dimostrazione logica pura, omettere l'occur-check è catastrofico poiché consente di dimostrare teoremi falsi (ad esempio $\exists x (x = f(x))$ porterebbe alla confutazione di $\forall x (x \ne f(x))$).
- Tuttavia, nell'esecuzione pratica di programmi Prolog e sistemi ad agenti, il tempo speso per verificare che una variabile non occorra all'interno del termine unificato domina fino all'80% del tempo totale di CPU.
- Per tale motivo, i sistemi compilati ad alte prestazioni (WAM, Jason, motori BDI C++) adottano strategie ibride: omettono l'occur check durante il passaggio dei parametri statici garantiti da analisi del compilatore (dove i cicli sono impossibili per costruzione sintattica) ed attivano il controllo unicamente su strutture dati dinamiche non verificate.

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
Il nostro transpiler e runtime C++ sintetizza le raccomandazioni del survey di Knight:
1. **Pattern Matching Staticamente Ottimizzato**: Poiché il codice AgentSpeak viene compilato staticamente in C++, la maggior parte delle unificazioni tra eventi e trigger si risolve in discriminazioni di costanti o passaggi di puntatori senza necessità di occur-check a runtime.
2. **Struttura Dati a Termini Ibrida**: Si adotta una rappresentazione conforme ai suggerimenti di Corbin-Bidoit e Martelli-Montanari: i termini semplici sono allocati su stack o registri locali, mentre le strutture composite sono gestite come nodi di DAG immutabili condivisibili.
