# Towards Interfacing BDI With 3D Graphics Engines

**Autori:** N. P. Davies, Q. H. Mehdi, N. E. Gough  
**Anno:** 2005  
**Atti di Conferenza:** *Proceedings of the 6th International Conference on Computer Games: Artificial Intelligence and Mobile Systems (CGAIMS)*, pp. 110–116  
**File Associato:** `Towards_Interfacing_BDI_With_3D_Graphics_Engines_Davies_Mehdi.pdf`

---

## 1. Obiettivo e Tesi Principale
Gli autori affrontano uno dei primi tentativi sistematici di connettere un'architettura deliberativa BDI accademica (nello specifico la piattaforma commerciale **JACK Intelligent Agents**) con motori grafici e di simulazione 3D per videogiochi (come *Unreal Tournament* e *Irrlicht*). Il paper documenta i vantaggi espressivi dell'AI razionale applicata a personaggi non giocanti (NPC), ma mette contestualmente a nudo i gravi limiti prestazionali derivanti dall'accoppiamento disgiunto basato su socket TCP/IP.

---

## 2. Architettura e Concetti Chiave

### 2.1 Architettura Distribuita a Due Processi
Il sistema è strutturato come due processi operativi separati eseguiti in parallelo:
1. **Game Engine Process (C++/DirectX):** Gestisce il rendering grafico, la simulazione della fisica, l'input del giocatore e la logica di scena a 60 FPS.
2. **BDI Reasoning Process (JVM / JACK):** Gestisce il modello mentale dell'NPC, le credenze e la selezione dei piani.
3. **Communication Channel (TCP/IP Sockets):** Canale di rete locale che trasmette stringhe serializzate di percezioni e comandi di azione.

### 2.2 I Gravi Limiti Prestazionali Rilevati
Gli autori documentano che l'architettura a due processi soffre di:
- **Latenza di Rete / Socket Jitter:** Il round-trip per l'invio di una percezione e la ricezione di un'azione supera i 20–50 ms;
- **Overhead di Serializzazione/Deserializzazione:** La conversione continua tra strutture native C++ e stringhe di testo logiche per JACK consuma tempo CPU prezioso;
- **Disallineamento dei Frame Rate:** Il game engine itera a 60 FPS (16.6 ms per frame), mentre il ciclo BDI su JVM viaggia a frequenze asincrone molto più lente (5–10 Hz), causando comportamenti a scatti (*rubber-banding*) o risposte ritardate a minacce improvvise.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Il Punto di Partenza Storico per VESNAPRO C++:** Questo paper è il punto di partenza citato nella tesi (`TEXsi/related.tex:219`) per illustrare lo stato dell'arte tradizionale e le sue criticità insormontabili.
2. **La Soluzione di VESNAPRO: Zero-IPC e GDExtension Nativo:** *VESNAPRO C++* elimina radicalmente l'intera architettura a socket TCP/IP descritta da Davies et al. Compilando l'agente BDI direttamente in C++ ed eseguendolo all'interno dello stesso spazio di indirizzamento della memoria del motore Godot 4 via GDExtension, il costo di comunicazione si riduce a zero (chiamate di funzione C++ dirette in microsecondi).
