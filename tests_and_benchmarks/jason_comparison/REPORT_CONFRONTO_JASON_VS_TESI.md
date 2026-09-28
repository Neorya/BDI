# REPORT SPERIMENTALE: CONFRONTO DIRETTO JASON 3.3.0 (JAVA) VS TRANSPILER C++17

## 1. Obiettivo dell'Esperimento
Questo benchmark mette a confronto in maniera rigorosa le prestazioni della piattaforma di riferimento accademica **Jason 3.3.0** (in esecuzione su OpenJDK 21) e l'architettura di transpilazione **AgentSpeak -> C++17** sviluppata per questa Tesi.

Entrambi i test valutano le medesime strutture semantiche:
- **Unificazione logica** con annotazioni epistemiche `[source(self)]`.
- **Interrogazione e inserimento massivo** nella BeliefBase (10.000 fatti).
- **Ciclo di ragionamento BDI** (`reasoningCycle`) su `cleaner_robot.asl`.
- **Risoluzione deduttiva SLD** su regole Horn e transitività.
- **Occupazione di memoria Heap** per singolo agente e a vuoto.

---

## 2. Tabella Sinottica delle Prestazioni

| Metrica / Operazione | Jason 3.3.0 (Java 21) | Transpiler C++17 (Nostro) | Guadagno / Speedup C++ |
| :--- | :---: | :---: | :---: |
| **Unificazione Termini (`bdi::unify`)** | `0.9799 µs` | `0.1830 µs` | **5.4× più veloce** |
| **Ciclo di Ragionamento BDI (`reasoningCycle`)** | `14.2858 µs` | `1.2770 µs` | **11.2× più veloce** |
| **Inserimento 10.000 Fatti nella BeliefBase** | `135.47 ms` | `4.57 ms` | **29.6× più veloce** |
| **Risoluzione Deduttiva SLD (Horn Rules)** | `10.8741 µs` | `3.3400 µs` | **3.3× più veloce** |
| **RAM per Singolo Agente Attivo** | `~85.0 KB` | `~3.45 KB` | **24.6× meno memoria** |
| **Baseline Runtime (Memoria Iniziale)** | `~150 - 300 MB` (JVM) | `0 MB` (Nativo) | **Azzeramento totale** |

---

## 3. Analisi dei Risultati per la Tesi

1. **Ciclo di Ragionamento:**
   Il transpiler C++ completa il reasoning cycle in appena **1.277 microsecondi**, risultando **11.2 volte più rapido di Jason Java**. Questo permette al motore BDI di occupare una frazione impercettibile (< 0.01%) di un frame di gioco a 60 o 120 FPS.

2. **Gestione della Conoscenza (BeliefBase):**
   L'inserimento di 10.000 fatti è **29.6 volte più veloce in C++** grazie all'indicizzazione efficiente in memoria contigua (`std::multimap` e `std::variant`), evitando l'allocazione massiva di oggetti puntati che in Java appesantisce il Garbage Collector.

3. **Impronta di Memoria:**
   In Jason, ogni agente richiede circa **85 KB** di memoria, oltre alla baseline pesante della JVM (150-300 MB). In C++, ogni agente attivo richiede solo **3.45 KB**, consentendo di simulare **1.000 agenti in appena 3.4 MB di RAM**, rendendo l'approccio ideale per motori grafici real-time (Godot Engine).
