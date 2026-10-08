# BDI Agent Architectures: A Survey

**Autori:** Lavindra de Silva, Felipe Meneguzzi, Brian Logan  
**Anno:** 2020  
**Rivista:** *Proceedings of the Twenty-Ninth International Joint Conference on Artificial Intelligence (IJCAI-20)*, pp. 4847–4854  
**DOI / Link:** [10.24963/ijcai.2020/675](https://doi.org/10.24963/ijcai.2020/675)  
**File Associato:** `BDI_Agent_Architectures_A_Survey_deSilva_Meneguzzi_Logan.pdf`

---

## 1. Obiettivo e Tesi Principale
Questa rassegna sistematica analizza l'evoluzione trentennale delle architetture ad agenti Belief-Desire-Intention (BDI), partendo dal celebre *Procedural Reasoning System* (PRS) fino ai moderni framework accademici e industriali (Jason, 2APL, Jadex, GOAL, Astra, Jack). Il survey offre una comparazione tassonomica rigorosa sui modelli di commitment, sul goal lifecycle, sulla gestione dei fallimenti e sulle sfide aperte di scalabilità ed esecuzione real-time.

---

## 2. Architettura e Concetti Chiave

### 2.1 Tassonomia del Ciclo di Vita degli Obiettivi (Goal Lifecycle)
Gli autori classificano gli obiettivi secondo diverse dimensioni:
- **Obiettivi Dichiarativi vs. Procedurali:** Se il raggiungimento è espresso come uno stato di credenza soddisfacente ($B \models \phi$) o come l'esecuzione di una sequenza procedurale di passi.
- **Tipi di Goal:** *Achievement*, *Maintenance*, *Perform*, *Query*.
- **Meccanismi di Sospensione e Ripresa:** Come le intenzioni in competizione cedono il controllo computazionale e vengono riattivate da eventi ambientali.

### 2.2 Gap tra Piattaforme BDI e Requisiti Real-Time
Il survey identifica chiaramente le principali debolezze degli interpreti BDI esistenti:
1. **Dipendenza da VM gestite (JVM):** Jason, Jadex e 2APL soffrono della gestione della memoria mediata da garbage collector e di latenze non deterministiche;
2. **Mancanza di Integrazione Nativa con Motori di Simulazione:** L'interazione con motori 3D avviene storicamente tramite middleware e socket (EIS, TCP/IP, WebSockets), introducendo latenze di serializzazione inaccettabili per simulazioni ad alto frame rate;
3. **Scalabilità Computazionale dell'Unificazione:** All'aumentare della base di credenze e del numero di agenti, il costo computazionale del matching dei trigger diventa insostenibile senza strutture di indicizzazione dedicate.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Giustificazione della Tesi:** Questo survey formula esplicitamente la domanda scientifica a cui risponde la nostra tesi: come superare le inefficienze dei runtime gestiti portando i BDI in ambienti nativi C++ ad altissime prestazioni.
2. **Riferimento per il Capitolo Related Work:** La classificazione comparativa delle piattaforme (Tabella di sintesi nel Capitolo 3 della tesi) trae ispirazione diretta dalle categorie analitiche stabilite da de Silva, Meneguzzi e Logan.
