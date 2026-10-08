# Commitment and Effectiveness of Situated Agents

**Autori:** David Kinny e Michael Georgeff  
**Anno:** 1991  
**Atti di Conferenza:** *Proceedings of the 12th International Joint Conference on Artificial Intelligence (IJCAI-91)*, pp. 82–88, Morgan Kaufmann  
**File Associato:** `Commitment_and_Effectiveness_of_Situated_Agents_Kinny_Georgeff.pdf`

---

## 1. Obiettivo e Tesi Principale
In questo studio pionieristico, David Kinny e Michael Georgeff conducono un'indagine sperimentale quantitativa e rigorosa sul rapporto tra le strategie di commitment (impegno) di un agente situato e la sua efficacia operativa in ambienti dinamici a risorse limitate (il celebre ambiente simulato *Tileworld*). Il paper dimostra formalmente che non esiste una strategia di impegno universalmente ottimale, ma che l'efficacia dipende dal tasso di dinamismo dell'ambiente.

---

## 2. Architettura e Concetti Chiave

### 2.1 Strategie di Commitment Mentale
Gli autori definiscono due archetipi estremi di comportamento intenzionale:
1. **Bold Agents (Agenti Audaci):**
   - Hanno un impegno forte verso i loro piani;
   - Rivalutano le proprie intenzioni e credenze solo al completamento o al totale fallimento del piano corrente;
   - Risparmiano tempo di deliberazione, ma rischiano di eseguire piani ormai obsoleti se l'ambiente cambia repentinamente.
2. **Cautious Agents (Agenti Cauti):**
   - Rivalutano costantemente le proprie intenzioni e l'applicabilità dei piani a ogni singolo passo del ciclo;
   - Sono estremamente reattivi, ma sprecano tempo computazionale in deliberazione continua (*deliberation overhead*), fallendo quando le risorse temporali sono scarse.

### 2.2 Tasso di Mutamento Ambientale ($\gamma$)
Il parametro critico introdotto è $\gamma$, il rapporto tra la velocità di mutamento del mondo esterno e la velocità di ciclo computazionale dell'agente:
- **Ambienti a Basso Mutamento (Basso $\gamma$):** Gli agenti *bold* dominano nettamente, poiché il risparmio nei costi computazionali supera ampiamente il rischio di deviazione ambientale.
- **Ambienti ad Alto Mutamento (Alto $\gamma$):** Gli agenti *cautious* sono necessari per evitare di sprecare energia in azioni futili, ma solo se la deliberazione è estremamente rapida.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Scelta Architetturale in VESNAPRO C++:** Nei videogiochi a 60 FPS, l'ambiente è pervasivamente dinamico. Un agente che ricalcola l'unificazione e seleziona nuovi piani a ogni tick per intero bloccherebbe la pipeline di calcolo. *VESNAPRO* adotta un modello ibrido ottimizzato: l'agente è *bold* durante l'avanzamento sequenziale di passi imperativi interni, ma diventa reattivamente *cautious* quando intercettano eventi asincroni ad alta priorità tramite segnali fisici di Godot.
2. **Zero Deliberation Overhead:** Compilando i piani Ahead-of-Time in C++, il costo di rivalutazione del contesto è ridotto a frazioni di microsecondo, consentendo di ottenere i benefici degli agenti cauti senza pagarne il tradizionale prezzo computazionale.
