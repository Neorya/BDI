# Reflecting on Agent Programming with AgentSpeak(L)

**Autori:** Rem W. Collier, Seán Russell, David Lillis  
**Anno:** 2015  
**Atti di Conferenza:** *PRIMA 2015: Principles and Practice of Multi-Agent Systems*, LNCS Vol. 9387, pp. 351–366, Springer  
**DOI / Link:** [10.1007/978-3-319-25524-8_22](https://doi.org/10.1007/978-3-319-25524-8_22)  
**File Associato:** `Reflecting_on_Agent_Programming_with_AgentSpeak_Collier.pdf`

---

## 1. Obiettivo e Tesi Principale
Gli autori analizzano criticamente l'evoluzione dei linguaggi di programmazione per agenti focalizzandosi sul paradigma AgentSpeak(L) e sul suo rapporto con i linguaggi general-purpose moderni. Il paper introduce tecniche di traduzione e mapping del codice da AgentSpeak(L) verso il linguaggio ad agenti ibrido **ASTRA** e verso il runtime **Java**, valutando i benefici in termini di velocità di esecuzione, tipizzazione e interoperabilità rispetto all'interpretazione pura.

---

## 2. Architettura e Concetti Chiave

### 2.1 La Sfida della Compilazione di Linguaggi per Agenti
Collier et al. evidenziano che la maggior parte dei linguaggi BDI accademici è eseguita tramite **interpreti software a tempo di esecuzione**:
- L'interprete deve mantenere strutture simboliche complesse in memoria, scansionare costantemente insiemi di piani e allocare oggetti dinamici per ogni termine;
- Ciò causa overhead marcato rispetto a linguaggi compilati nativamente.
- La compilazione verso linguaggi target general-purpose (es. traduzione in codice Java in ASTRA) riduce i tempi di esecuzione consentendo di sfruttare il compilatore JIT della JVM e l'ottimizzazione del bytecode.

### 2.2 Limiti Residui dell'Approccio ASTRA/Java
Sebbene la compilazione in Java migliori le prestazioni rispetto all'interpretazione dinamica di Jason, gli autori ammettono che il sistema rimane vincolato:
- Alle pause impreviste del Garbage Collector di Java;
- All'impossibilità di garantire determinismo hard real-time;
- Alla difficoltà di integrare direttamente gli agenti in pipeline native a basso livello (come i motori grafici C++).

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Il Salto Generazionale di VESNAPRO C++:** *VESNAPRO* porta a compimento la visione di Collier et al., spingendola oltre i confini del mondo Java: invece di compilare verso la JVM, il nostro transpiler traduce AgentSpeak(L) direttamente in **C++17 nativo Ahead-of-Time**.
2. **Citazione Corretta nel Capitolo Related Works:** Questo paper (pubblicato a PRIMA 2015) è la citazione corretta e verificata utilizzata nella tesi (`TEXsi/related.tex:269`) per discutere i tentativi storici di compilazione di linguaggi per agenti verso linguaggi general-purpose.
