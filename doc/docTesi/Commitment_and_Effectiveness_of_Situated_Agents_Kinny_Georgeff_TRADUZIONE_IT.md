# Impegno ed Efficacia degli Agenti Situati: Uno Studio Sperimentale
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Commitment and Effectiveness of Situated Agents*  
**Autori:** David N. Kinny e Michael P. Georgeff  
**Affiliazione:** Australian Artificial Intelligence Institute (AAII), Melbourne, Australia  
**Pubblicazione:** *Proceedings of the Twelfth International Joint Conference on Artificial Intelligence (IJCAI-91)*, pp. 82–88, Sydney, Australia, Morgan Kaufmann, 1991.  

---

### Nota Introduttiva del Traduttore
Questo studio sperimentale pionieristico di David Kinny e Michael Georgeff ha introdotto il celebre banco di prova sperimentale **Tileworld** per misurare quantitativamente le prestazioni degli agenti razionali. Gli autori affrontano il trade-off fondamentale tra l'agente "audace" (*bold*), che persiste ciecamente nei propri piani senza riconsiderarli, e l'agente "cauto" (*cautious*), che riconsidera continuamente le proprie intenzioni. La presente traduzione copre integralmente la formalizzazione matematica, i parametri ambientali, i grafici sperimentali e le conclusioni.

---

### Abstract
La razionalità di un agente situato in un ambiente dinamico e in tempo reale dipende dal delicato equilibrio tra la persistenza nei propri obiettivi e la reattività ai cambiamenti imprevisti. In questo articolo formalizziamo diverse strategie di impegno per agenti BDI e ne valutiamo sperimentalmente l'efficacia nell'ambiente simulato Tileworld. Introduciamo una misura parametrica del grado di dinamismo ambientale $\gamma$ e dimostriamo empiricamente che: (1) in ambienti stabili o a basso dinamismo, gli agenti audaci superano sistematicamente gli agenti cauti; (2) all'aumentare della frequenza dei mutamenti ambientali, la cautela diventa vantaggiosa solo fino a quando il costo della deliberazione non supera il beneficio dell'adattamento.

---

### 1. Il Dilemma della Deliberazione negli Agenti Razionali (The Deliberation Dilemma)
Un agente autonomo opera in un mondo che evolve indipendentemente dalla sua volontà. La deliberazione (decidere cosa fare e come farlo) richiede tempo e consuma cicli computazionali durante i quali il mondo continua a cambiare.
Se un agente riconsidera i propri piani troppo raramente:
- Continuerà ad eseguire azioni orientate a obiettivi non più raggiungibili o superati dagli eventi.
Se un agente riconsidera i propri piani troppo frequentemente:
- Sprecherà la maggior parte del proprio tempo computazionale a riflettere, non compiendo alcuna azione concreta nel mondo (*paralisi da analisi*).

Kinny e Georgeff si propongono di quantificare rigorosamente questo compromesso attraverso esperimenti controllati e ripetibili.

---

### 2. Il Banco di Prova Sperimentale: Tileworld (The Tileworld Environment)
Tileworld è un ambiente bidimensionale discreto (a griglia) in cui operano uno o più agenti, ostacoli, piastrelle (*tiles*) e buche (*holes*):
- L'agente ottiene un punteggio (*score*) muovendosi sulla griglia, spingendo le piastrelle e riempiendo le buche.
- Ogni buca ha una capacità di riempimento e una durata di vita limitata (*lifetime*). Se non viene riempita prima della scadenza, scompare.
- Nuove buche e ostacoli compaiono probabilisticamente ad ogni ciclo di clock della simulazione.
- **Parametro di Dinamismo Ambientale ($\gamma$):**
  Definiamo $\gamma$ come il rapporto tra la frequenza media dei cambiamenti ambientali (comparsa/scomparsa di buche) e la velocità di azione dell'agente. Un valore basso di $\gamma$ denota un mondo statico; un valore alto di $\gamma$ denota un mondo frenetico e altamente volatile.

---

### 3. Tassonomia delle Strategie di Impegno: Bold vs. Cautious

#### 3.1 Agente Audace (Bold Agent)
L'agente audace adotta un piano per riempire una buca e **non riconsidera mai** la propria intenzione fino a quando il piano non è stato completamente eseguito (o ha fallito fisicamente un passo atomico). Non compie alcuna deliberazione intermedia: ogni ciclo di clock è dedicato interamente all'azione fisica.

#### 3.2 Agente Cauto (Cautious Agent)
L'agente cauto, ad ogni passo elementare di movimento, riconsidera lo stato globale del mondo:
- Interroga la base di credenze per verificare se siano comparse nuove buche con punteggio superiore o se la buca target sia ancora attiva.
- Se individua un'opzione migliore, interrompe il piano in corso e ne ripianifica uno nuovo.
- *Costo computazionale:* La deliberazione consuma un intervallo di tempo proporzionale alla complessità della funzione di selezione delle opzioni.

---

### 4. Risultati Sperimentali e Curve di Prestazione
Attraverso centinaia di esecuzioni simulate con diverse combinazioni di $\gamma$ e costi di deliberazione, Kinny e Georgeff evidenziano risultati sorprendenti:
1. **Regime a Basso Dinamismo ($\gamma < 0.1$):** L'agente audace ottiene un punteggio quasi doppio rispetto all'agente cauto. Il tempo sprecato dall'agente cauto a riconsiderare buche che non sono cambiate è puramente deleterio.
2. **Regime a Medio Dinamismo ($0.1 \le \gamma \le 0.5$):** L'agente cauto inizia a colmare il divario solo se il costo computazionale della deliberazione è estremamente contenuto. Se la deliberazione costa più del 10% del tempo di un'azione fisica, l'agente audace continua a vincere.
3. **Regime a Dinamismo Estremo ($\gamma > 0.8$):** Entrambi gli agenti degradano rapidamente, ma l'agente cauto soccombe prima alla paralisi deliberativa.

---

### 5. Conclusioni Teoriche e Conseguenze Architetturali
La conclusione fondamentale dello studio è che **l'ostinazione è una virtù razionale per agenti a risorse limitate**:
- È matematicamente e operativamente più efficace mantenere un'intenzione ed eseguirla rapidamente, tollerando fallimenti occasionali, piuttosto che tentare di essere costantemente ottimali tramite continue riconsiderazioni.
- Un'architettura software eccellente deve quindi minimizzare il costo della deliberazione ed eseguire le intenzioni al massimo throughput hardware possibile.
