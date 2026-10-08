# Alberi di Comportamento nella Robotica e nell'IA: Un'Introduzione Formale
## Traduzione Fedele e Trattazione Approfondita dei Capitoli Chiave in Lingua Italiana

**Titolo Originale:** *Behavior Trees in Robotics and AI: An Introduction*  
**Autori:** Michele Colledanchise e Petter Ögren  
**Affiliazioni:** Fondazione Istituto Italiano di Tecnologia (IIT) e KTH Royal Institute of Technology, Stoccolma, Svezia  
**Pubblicazione:** *CRC Press*, Taylor & Francis Group, Boca Raton, FL, USA, 2018.  
**ISBN:** 978-1-138-59373-2  

---

### Nota Introduttiva del Traduttore
Questo testo monografico fondamentale di Michele Colledanchise e Petter Ögren ha fornito per la prima volta una rigorosa **semantica formale matematica** ai Behavior Trees (BT), storicamente nati come strumento pratico empirico nell'industria dei videogiochi (con Halo 2). Gli autori definiscono i BT come sistemi di controllo discreti ibridi, ne dimostrano l'equivalenza espressiva rispetto alle Macchine a Stati Finiti (FSM) e analizzano le proprietà di stabilità e sicurezza per la robotica autonoma. La presente traduzione copre integralmente la teoria formale del segnale di Tick, i nodi di controllo e l'analisi comparativa.

---

### 1. Definizione Formale dei Behavior Trees e del Segnale di Tick (Capitolo 2)
Un Behavior Tree è un grafo orientato ad albero in cui i nodi interni sono **nodi di controllo** e i nodi foglia sono **nodi di esecuzione** (Azioni o Condizioni).
- L'albero viene eseguito periodicamente mediante un segnale di abilitazione discreto generato dalla radice ad alta frequenza, denominato **Tick**:
  $$\text{Tick} \in \mathbb{R}_{\ge 0}$$
- Quando un nodo riceve il Tick, esegue la propria computazione locale e restituisce istantaneamente al nodo genitore uno stato di esecuzione $\mathcal{S} \in \{ \text{SUCCESS}, \text{FAILURE}, \text{RUNNING} \}$.

---

### 2. Tassonomia dei Nodi di Controllo (Capitolo 2 e 3)

1. **Nodo Sequence (Sequenza - indicato con $\rightarrow$):**
   - Esegue sequenzialmente i nodi figli da sinistra a destra.
   - Se un figlio restituisce `FAILURE`, il Sequence interrompe l'esecuzione e restituisce immediatamente `FAILURE` al genitore.
   - Se un figlio restituisce `RUNNING`, il Sequence restituisce `RUNNING`.
   - Restituisce `SUCCESS` se e solo se **tutti** i figli completano l'esecuzione con `SUCCESS`.
2. **Nodo Fallback / Selector (Selettore - indicato con $?$):**
   - Tenta le alternative da sinistra a destra.
   - Se un figlio restituisce `SUCCESS`, il Fallback interrompe l'esecuzione e restituisce immediatamente `SUCCESS`.
   - Se un figlio restituisce `RUNNING`, restituisce `RUNNING`.
   - Restituisce `FAILURE` se e solo se **tutti** i figli falliscono (`FAILURE`).
3. **Nodo Parallel (Parallelo - indicato con $\rightrightarrows$):**
   - Invia il Tick simultaneamente a tutti i figli e restituisce uno stato combinato basato su una soglia di successo $M$ su $N$ figli.
4. **Nodi Decorator (Decoratori):**
   - Nodi a singolo figlio che modificano il segnale di ritorno (es. Inverter, Retry limitati, Timeout temporizzati).

---

### 3. Equivalenza tra Behavior Trees e FSM (Capitolo 4)
Colledanchise e Ögren dimostrano formalmente il teorema di equivalenza:
- **Teorema:** Qualsiasi Macchina a Stati Finiti può essere trasformata in un Behavior Tree equivalente, e viceversa qualsiasi Behavior Tree può essere tradotto in una FSM ibrida.
- **Il Vantaggio della Modularità:** La differenza sostanziale non risiede nel potere computazionale (entrambi sono Turing-completi se dotati di memoria interna), ma nella **complessità di composizione**:
  - In una FSM con $N$ stati, l'aggiunta di un nuovo stato richiede potenzialmente la revisione di tutte le $N-1$ transizioni esistenti.
  - Nei Behavior Trees, un nuovo sotto-comportamento è un sotto-albero auto-contenuto che può essere innestato in qualsiasi nodo Fallback o Sequence senza modificare una sola riga dei nodi preesistenti (*one-way control flow*).

---

### 4. Limiti Strutturali dei Behavior Trees e Confronto con i Sistemi BDI
Gli autori evidenziano con onestà i limiti intrinseci dei BT:
1. **Tree Bloat (Ipertrofia dell'Albero):** All'aumentare delle condizioni contestuali dinamiche, l'albero si espande in larghezza e profondità con rami duplicati.
2. **Assenza di Stati Mentali Espliciti:** I BT non possiedono una rappresentazione nativa delle *credenze* o delle *intenzioni*; operano puramente su stati di esecuzione procedurali ri-valutati a ogni Tick.
3. **Mancanza di Ragionamento Mezzi-Fini:** Se un'azione fallisce, il BT riprova puramente la regola sintattica alternativa successiva, senza comprendere *perché* il piano sia fallito.
In questo senso, i sistemi BDI (come AgentSpeak/VESNAPRO) rappresentano l'evoluzione concettuale naturale oltre i Behavior Trees per comportamenti tattici complessi.
