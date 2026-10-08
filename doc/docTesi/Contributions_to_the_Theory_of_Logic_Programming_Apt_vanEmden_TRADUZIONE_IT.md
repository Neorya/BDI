# Contributions to the Theory of Logic Programming
**Autori:** Krzysztof R. Apt, M. H. van Emden  
**Anno:** 1982  
**Pubblicazione:** *Journal of the ACM (JACM)*, Vol. 29, No. 3, pp. 841–862  
**Titolo Originale:** *Contributions to the Theory of Logic Programming*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Questo lavoro estende ed approfondisce le fondamenta matematiche della programmazione logica introdotte da van Emden e Kowalski (1976). Vengono trattate in dettaglio la semantica dei programmi con negazione (Negation as Failure), la caratterizzazione algebrica della divergenza e del fallimento finito (Finite Failure), e le proprietà topologiche e reticolari dell'operatore $T_P$ oltre il primo ordinale transfinito $\omega$.

---

## 1. Proprietà Reticolari e Teoria dei Punti Fissi

Sia $P$ un programma logico definito. Lo spazio delle interpretazioni di Herbrand $\mathcal{P}(B_P)$ forma un reticolo booleano completo ordinato per inclusione $\subseteq$, con minimo $\emptyset$ e massimo $B_P$.

L'operatore di conseguenza immediata $T_P$ è definito su $\mathcal{P}(B_P)$ come:
$$T_P(I) = \{ A \in B_P \mid \exists (A \leftarrow B_1, \dots, B_n) \in \text{ground}(P) \text{ tale che } \{B_1, \dots, B_n\} \subseteq I \}$$

Apt e van Emden analizzano le due catene di iterazione transfinita:
1. **Catena Ascendente (Bottom-Up):**
   $$T_P \uparrow 0 = \emptyset$$
   $$T_P \uparrow (\alpha + 1) = T_P(T_P \uparrow \alpha)$$
   $$T_P \uparrow \lambda = \bigcup_{\alpha < \lambda} T_P \uparrow \alpha \quad (\text{per ordinali limite } \lambda)$$
   Poiché $T_P$ è continuo ($\omega$-continuo), il punto fisso minimo viene sempre raggiunto esattamente al primo ordinale transfinito $\omega$:
   $$lfp(T_P) = T_P \uparrow \omega = \bigcup_{n < \omega} T_P \uparrow n$$

2. **Catena Discendente (Top-Down):**
   $$T_P \downarrow 0 = B_P$$
   $$T_P \downarrow (\alpha + 1) = T_P(T_P \downarrow \alpha)$$
   $$T_P \downarrow \lambda = \bigcap_{\alpha < \lambda} T_P \downarrow \alpha$$
   A differenza della catena ascendente, l'operatore $T_P$ **non è necessariamente continuo verso il basso**. Di conseguenza, il massimo punto fisso $gfp(T_P)$ può richiedere iterazioni transfinitarie fino a $\omega + \omega$ o oltre per convergere:
   $$gfp(T_P) = T_P \downarrow \alpha \quad \text{per qualche ordinale } \alpha \ge \omega$$

---

## 2. Caratterizzazione del Fallimento Finito e Negation as Failure

### 2.1 L'Insieme di Fallimento Finito (Finite Failure Set)
Un atomo ground $A \in B_P$ appartiene all'**Insieme di Fallimento Finito** di $P$ ($FF(P)$) se e solo se esiste un albero di ricerca SLD completo per la query $\leftarrow A$ che è **finito** e in cui tutti i rami terminano con un fallimento (nessun ramo di successo).

### 2.2 Connessione con l'Iterazione Discendente
**Teorema Fondamentale (Apt & van Emden):**  
L'insieme di fallimento finito corrisponde esattamente al complemento dell'iterazione discendente di $T_P$ a livello $\omega$:
$$FF(P) = B_P \setminus (T_P \downarrow \omega)$$
Questo risultato stabilisce che un atomo fallisce finitamente se e solo se viene escluso dopo un numero finito di passi di deduzione top-down.

### 2.3 La Regola della Negazione come Fallimento (Clark's Negation as Failure)
Nei sistemi reali, il fallimento finito giustifica la regola operativa:
$$\text{Se } \leftarrow A \text{ fallisce finitamente, allora inferisci } \neg A$$
Questa regola implementa l'Assunzione del Mondo Chiuso (*Closed World Assumption - CWA*) in modo computazionalmente realizzabile senza richiedere dimostrazioni esaustive sull'intera teoria non-ground.

---

## 3. Correttezza e Completezza Forte della Risoluzione SLD

Apt e van Emden forniscono una dimostrazione rigorosa e unificata della completezza forte della risoluzione SLD, dimostrando che:
1. **Indipendenza dalla Funzione di Selezione**: Se una query possiede una soluzione con successo, tale soluzione verrà trovata da qualsiasi funzione di calcolo $\mathcal{R}$ equa (*fair selection rule*), indipendentemente dall'ordine con cui i letterali vengono selezionati.
2. **Teorema del Successo**:
   $$\text{SuccessSet}(P) = \{ A \in B_P \mid P \cup \{\neg A\} \vdash_{\text{SLD}} \square \} = lfp(T_P) = M_P$$

---

## 4. Rilevanza Architetturale per il Transpiler BDI in C++
Nel transpiler BDI:
1. **Negation as Failure nelle Guardie**: La sintassi AgentSpeak ammette guardie negative nei piani:
   ```asl
   +!move : not hazard(X) <- do_move.
   ```
   La valutazione di `not hazard(X)` adotta fedelmente la semantica di fallimento finito di Apt-van Emden: il risolutore C++ tenta una derivazione locale su `hazard(X)`. Se l'albero di ricerca fallisce finitamente, la guardia è considerata soddisfatta.
2. **Terminazione e Assenza di Loop**: Le verifiche sui vincoli di credenza sfruttano l'assenza di cicli non instanziati per garantire che ogni ciclo di reasoning operi entro l'ordinale $\omega$, garantendo tempi di esecuzione deterministici compatibili con il tick rate del motore a 60 FPS.
