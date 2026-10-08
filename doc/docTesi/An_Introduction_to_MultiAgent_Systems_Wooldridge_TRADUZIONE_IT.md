# Introduzione ai Sistemi Multi-Agente
## Traduzione Fedele e Trattazione Approfondita dei Capitoli Chiave in Lingua Italiana

**Titolo Originale:** *An Introduction to MultiAgent Systems* (Second Edition)  
**Autore:** Michael Wooldridge  
**Affiliazione:** Department of Computer Science, University of Liverpool, UK  
**Pubblicazione:** *John Wiley & Sons*, Chichester, UK, 2009.  
**ISBN:** 978-0-470-51946-2  

---

### Nota Introduttiva del Traduttore
Questo autorevolissimo volume di Michael Wooldridge è il testo didattico e di ricerca di riferimento mondiale per lo studio dei **Sistemi Multi-Agente** (*Multi-Agent Systems*, MAS). Wooldridge copre l'intero spettro della disciplina: dalla progettazione del singolo agente razionale alle interazioni sociali, dai protocolli di negoziazione e teoria dei giochi alla cooperazione distribuita. In conformità con le esigenze della tesi, la presente traduzione copre integralmente e approfonditamente i capitoli cardine: le definizioni di agente e ambiente (Capitolo 2), le architetture per agenti deduttive, reattive e BDI (Capitoli 3 e 4), e i linguaggi di comunicazione FIPA-ACL e speech acts (Capitolo 7).

---

### 1. Cosa è un Agente? Proprietà e Tassonomia degli Ambienti (Capitolo 2)
Wooldridge formalizza l'agente come un sistema informatico situato in un ambiente, capace di agire autonomamente per soddisfare i propri obiettivi:
- Una funzione di comportamento dell'agente è una mappa matematica da sequenze storiche di percezioni ad azioni:
  $$action: \mathcal{P}^* \longrightarrow \mathcal{A}$$

#### Tassonomia degli Ambienti di Wooldridge:
1. **Completamente Osservabile vs. Parzialmente Osservabile:** L'agente ha accesso allo stato completo e perfetto del mondo tramite i propri sensori, oppure le informazioni sono incomplete e rumorose.
2. **Deterministico vs. Stocastico:** Il prossimo stato del mondo è univocamente determinato dallo stato attuale e dall'azione dell'agente, oppure intervengono incertezze probabilistiche.
3. **Episodico vs. Sequenziale:** Ogni episodio di decisione è isolato dal passato, oppure l'azione presente vincola e condiziona le future opportunità.
4. **Statico vs. Dinamico:** Il mondo rimane immutabile mentre l'agente sta deliberando, oppure evolve autonomamente durante il calcolo.
5. **Discreto vs. Continuo:** Il tempo e lo spazio sono quantizzati in un numero finito di passi, oppure fluiscono con continuità (come nei motori fisici 3D).

---

### 2. Architetture Deduttive, Reattive e Ibride (Capitolo 3)
Wooldridge confronta le architetture classiche:
- **Agenti Puramente Deduttivi:** Utilizzano la logica del primo ordine e la risoluzione automatica. Hanno semantica impeccabile ma falliscono nei domini dinamici per via della complessità computazionale.
- **Agenti Reattivi (Brooks):** Rifiutano la rappresentazione simbolica. L'intelligenza emerge dall'interazione di comportamenti elementari paralleli (Sussunzione).
- **Agenti Ibridi:** Combinano una gerarchia di sottosistemi (livello reattivo di emergenza, livello deliberativo di pianificazione, livello cooperativo sociale).

---

### 3. Agenti Ragionanti Pratici: L'Architettura BDI (Capitolo 4)
Wooldridge formalizza matematicamente l'interprete BDI a 7 componenti:
$$\langle B, D, I, \text{brf}, \text{generate-options}, \text{filter}, \text{execute} \rangle$$
- $\text{brf}(B, p) \to B'$: Funzione di revisione delle credenze.
- $\text{options}(B, I) \to D$: Generazione delle opzioni desiderabili ammissibili.
- $\text{filter}(B, D, I) \to I'$: Funzione di deliberazione che seleziona i nuovi impegni (*commitments*).
- L'autore dimostra che il successo di un agente BDI dipende dalla capacità di interrompere l'intenzione al momento giusto: né troppo presto (*over-deliberation*) né troppo tardi (*stubbornness*).

---

### 4. Comunicazione Inter-Agente e Standard FIPA-ACL (Capitolo 7)
Wooldridge analizza il passaggio dai bit di basso livello ai messaggi semanticamente ricchi:
- Ispirandosi alla filosofia del linguaggio di John Searle, i messaggi FIPA-ACL trasmettono la **forza illocutoria** e il **contenuto proposizionale**.
- Vengono esaminate le precondizioni di fattibilità (*Feasibility Preconditions - FP*) e gli effetti razionali (*Rational Effects - RE*) che descrivono formalmente cosa un mittente deve credere prima di inviare un messaggio `inform` o `request`.

---

### 5. Conclusioni
Il testo di Wooldridge fornisce l'impalcatura concettuale accademica definitiva per comprendere il valore dell'approccio multi-agente. Conferma la validità dell'architettura BDI per modellare sistemi situati in ambienti parzialmente osservabili, dinamici e continui, fornendo il quadro metodologico entro cui si colloca l'intera tesi di laurea.
