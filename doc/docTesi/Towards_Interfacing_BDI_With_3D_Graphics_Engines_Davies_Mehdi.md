# Towards Interfacing BDI With 3D Graphics Engines

**Autori:** N. P. Davies, Q. H. Mehdi, N. E. Gough  
**Anno:** 2005  
**Atti di Conferenza:** *Proceedings of the 6th International Conference on Computer Games: Artificial Intelligence and Mobile Systems (CGAIMS)*, pp. 110–116  
**File Associato:** `Towards_Interfacing_BDI_With_3D_Graphics_Engines_Davies_Mehdi.pdf`

---

## 1. Quadro Generale e Motivazione Scientifica
Nel 2005, N. P. Davies, Q. H. Mehdi e N. E. Gough (University of Wolverhampton) pubblicano uno dei primi lavori accademici sistematici pionieristici volti ad esplorare l'unione tra l'Intelligenza Artificiale razionale BDI e l'industria dei videogiochi 3D commerciali. Gli autori sperimentano l'integrazione tra la piattaforma per agenti intelligente commerciale **JACK Intelligent Agents** (scritta in Java) e popolari motori grafici e videoludici dell'epoca (tra cui *Unreal Tournament* di Epic Games e l'engine open-source *Irrlicht*), documentando le enormi potenzialità cognitive per i personaggi non giocanti (NPC) e scontrandosi contestualmente con gravissimi ostacoli architetturali di performance.

---

## 2. Struttura e Analisi Dettagliata per Sezioni del Paper

### Sezione 1: Introduction
- **Il Limite dell'IA Tradizionale nei Videogiochi:** I videogiochi dei primi anni 2000 facevano affidamento quasi esclusivo su macchine a stati finiti (FSM) rigide e script hard-coded. Gli NPC mostravano comportamenti ripetitivi, incapaci di adattarsi strategicamente a contesti imprevisti.
- **La Promessa del Modello BDI:** Introdurre la razionalità pratica (BDI) negli NPC permette di dotarli di credenze sul mondo, obiettivi di sopravvivenza a lungo termine e piani flessibili scelti reattivamente in base alle circostanze.

### Sezione 2: System Architecture (L'Architettura Disgiunta a Due Processi)
Davies et al. descrivono l'architettura tecnica adottata per collegare il cervello BDI al corpo virtuale dell'NPC:
- **Game Engine Process (C++ / DirectX):** Il processo principale che renderizza la grafica 3D, gestisce la fisica e calcola i movimenti dei bot a 60 FPS.
- **BDI Reasoning Process (JVM / JACK):** Un processo separato eseguito sulla Java Virtual Machine che ospita la logica decisionale BDI.
- **Communication Layer (Socket TCP/IP):** Un canale di rete locale (localhost) su socket TCP/IP o pipe nominate attraverso cui i due processi si scambiano messaggi asincroni:
  - Il Game Engine invia stringhe serializzate di percezioni (es. `enemy_spotted(x, y, z)`);
  - JACK processa le percezioni, delibera e risponde inviando comandi di azione (es. `move_to(x, y, z)`, `fire()`).

### Sezione 3: The Perception-Action Protocol
- Formalizzazione del protocollo di messaggistica testuale: parsing di stringhe ASCII da parte del game engine per estrarre coordinate e tipi di azione.
- Gestione della sincronizzazione temporale e dei timeout di risposta.

### Sezione 4: Performance Bottlenecks and Critical Evaluation
Gli autori documentano in modo dettagliato e scientificamente trasparente i gravi colli di bottiglia emersi:
1. **Latenza di Inter-Process Communication (IPC):**
   Il round-trip di rete locale (socket TCP/IP) introduceva un ritardo sistematico tra **20 e 50 millisecondi** per ogni scambio di messaggi, provocando ritardi percettibili nelle reazioni dei bot.
2. **Overhead di Serializzazione/Deserializzazione:**
   La continua conversione da tipi nativi C++ a stringhe testuali e da stringhe ad oggetti Java per JACK consumava percentuali inaccettabili di tempo CPU.
3. **Disallineamento dei Frame Rate (Frame Rate Mismatch):**
   Il motore grafico operava a 60 FPS (un ciclo ogni 16.6 ms), mentre il ciclo di deliberazione Java di JACK viaggiava a frequenze di 5–10 Hz (un ciclo ogni 100–200 ms). Questo disallineamento produceva vistosi artefatti visivi di "congelamento" o indecisione degli NPC durante il combattimento rapido.

### Sezione 5: Conclusions and Future Work
- Il paper conclude che, sebbene il BDI offra un realismo e una credibilità tattica infinitamente superiori rispetto alle FSM, l'approccio basato su **processi separati e middleware di rete è impraticabile per l'industria dei videogiochi commerciale**, auspicando lo sviluppo futuro di motori BDI nativi eseguiti direttamente all'interno della memoria del game engine.

---

## 3. Rilevanza e Applicazione Concreta in VESNAPRO C++ (BDI_AGENT)

1. **Il Punto di Partenza Storico della Tesi:**
   Il lavoro di Davies et al. è esplicitamente discusso nel Capitolo 3 della tesi (`TEXsi/related.tex:219`) come l'archetipo dello stato dell'arte storico e delle sue insormontabili limitazioni.
2. **La Risposta Radicale di VESNAPRO C++:**
   La nostra tesi risolve alla radice esattamente tutti i problemi identificati da Davies, Mehdi e Gough vent'anni dopo:
   - Elimina i due processi separati, eseguendo il motore BDI **in-process** all'interno dello stesso spazio di memoria di Godot 4;
   - Elimina i socket TCP/IP, la serializzazione testuale e le latenze di rete;
   - Grazie alle API C++ native **GDExtension**, le percezioni e le azioni sono chiamate di funzione dirette in memoria senza alcuna latenza (misurate a < 0.05 ms nei nostri benchmark).
