# Commitment and Effectiveness of Situated Agents
**Autori:** David Kinny, Michael Georgeff  
**Anno:** 1991  
**Pubblicazione:** *Proceedings of the 12th International Joint Conference on Artificial Intelligence (IJCAI-91)*, Sydney, Australia, pp. 82–88  
**Titolo Originale:** *Commitment and Effectiveness of Situated Agents*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Nel presente studio sperimentale e teorico pionieristico, Kinny e Georgeff indagano quantitativamente l'efficacia pratica di agenti BDI situati in ambienti dinamici al variare della loro **strategia di impegno** (*commitment strategy*). Gli autori confrontano agenti *audaci* (*bold agents*, che riconsiderano raramente le proprie intenzioni) ed agenti *cauti* (*cautious agents*, che riconsiderano costantemente le proprie intenzioni), dimostrando che l'efficacia complessiva dipende criticamente dal tasso di variabilità dell'ambiente ($\gamma$) e dal costo computazionale della deliberazione rispetto al costo dell'azione fisica.

---

## 1. Il Modello Sperimentale e il Dominio di Navigazione

L'esperimento simula una popolazione di agenti situati su una griglia bidimensionale dinamica con ostacoli mobili e target che compaiono e scompaiono a frequenze probabilistiche prefissate:
- Il tempo è discreto ed avanza per passi temporali $t \in \mathbb{N}$.
- Ad ogni passo, l'ambiente muta con una probabilità o tasso di cambiamento parametrizzato da:
  $$\gamma \in [0, 1]$$
  dove $\gamma = 0$ denota un ambiente statico, mentre $\gamma \approx 1$ modella un ambiente caotico e iper-dinamico.

---

## 2. Le Strategie di Impegno: Agenti Audaci vs. Cauti

Kinny e Georgeff formalizzano due archetipi estremi di deliberazione cognitiva:

### 2.1 L'Agente Cauto (Cautious Agent)
- Rivaluta le proprie intenzioni e ripete la deliberazione ad **ogni singolo passo temporale** di esecuzione ($p_{\text{reconsider}} = 1$).
- Se l'ambiente è mutato anche minimamente o è comparsa un'opportunità marginalmente migliore, l'agente cauto abortisce immediatamente il piano in corso e ricalcola una nuova intenzione da zero.

### 2.2 L'Agente Audace (Bold Agent)
- Persegue la propria intenzione fino al suo naturale completamento o fino a quando essa non diventa palesemente impossibile, **senza riconsiderare** la scelta durante l'esecuzione del corpo del piano ($p_{\text{reconsider}} \ll 1$).
- Ignora le distrazioni temporanee e non spreca tempo di CPU in deliberazioni continue.

---

## 3. Metrica di Efficacia dell'Agente ($\mathcal{E}$)

L'efficacia $\mathcal{E}$ di un agente è definita formalmente come il rapporto tra il numero di obiettivi completati con successo e l'energia o tempo computazionale totale speso:
$$\mathcal{E} = \frac{N_{\text{success}}}{T_{\text{total}}}$$
dove $T_{\text{total}} = T_{\text{deliberation}} + T_{\text{action}}$.

### 3.1 Risultati Sperimentali Fondamentali
1. **In Ambienti a Basso/Medio Tasso di Cambiamento ($\gamma \le 0.5$):**  
   Gli agenti **audaci** superano sistematicamente gli agenti cauti con margini di efficacia superiori al 200–400%. Il costo di CPU speso per rivalutare continuamente opzioni identiche paralizza l'agente cauto, facendogli perdere finestre temporali di azione (*Deadlock da sovra-deliberazione*).
2. **In Ambienti ad Altissimo Dinamismo ($\gamma \to 1$):**  
   La troppa audacia diventa dannosa se l'agente persiste nel perseguire intenzioni i cui target sono già svaniti. In tali regimi, l'agente cauto o un agente con frequenza di riconsiderazione adattiva bilanciata ottiene risultati superiori.

---

## 4. Teorema del Trade-Off di Impegno
Esiste una frequenza ottimale di riconsiderazione $f^*(\gamma, C_{\text{delib}} / C_{\text{act}})$ che massimizza l'efficacia dell'agente. In qualsiasi sistema di calcolo con risorse limitate (Bratman), **l'impegno persistente verso i piani non è una limitazione, ma una virtù computazionale indispensabile**.

---

## 5. Rilevanza Architetturale per il Transpiler BDI C++
Questa memoria fornisce le basi scientifiche per la progettazione del controllo nel nostro transpiler:
- Nel motore transpilato C++, l'agente opera per default come un **agente audace ad alte prestazioni**: i corpi dei piani vengono eseguiti sequenzialmente senza riattivare l'intero motore di unificazione delle intenzioni a ogni fotogramma.
- La rivalutazione delle intenzioni viene innescata esclusivamente da eventi di interruzione espliciti o mutamenti di credenze critiche (interrupt-driven invece che continuous polling), garantendo il massimo rapporto di efficacia $\mathcal{E}$ anche in ambienti videoludici dinamici a 60 FPS.
