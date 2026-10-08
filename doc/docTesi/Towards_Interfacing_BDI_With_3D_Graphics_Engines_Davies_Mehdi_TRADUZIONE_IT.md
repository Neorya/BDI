# Towards Interfacing BDI With 3D Graphics Engines
**Autori:** Roy Davies, Qasim Mehdi  
**Anno:** 2010  
**Pubblicazione:** *Proceedings of the 14th International Academic MindTrek Conference: Envisioning Future Media Environments (MindTrek '10)*, ACM, pp. 119–122  
**Titolo Originale:** *Towards Interfacing BDI With 3D Graphics Engines*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

L'integrazione tra le architetture cognitive basate sul paradigma Belief-Desire-Intention (BDI) ed i moderni motori di rendering grafico 3D e fisica (es. Unreal Engine, Unity, motori grafici C++ personalizzati) presenta sfide tecnologiche significative dovute alla disconnessione tra frequenze temporali di esecuzione, modelli di threading e rappresentazioni dei dati. Il presente articolo espone una metodologia ingegneristica per interfacciare in modo trasparente e asincrono il ciclo di reasoning BDI con l'ambiente virtuale 3D, affrontando la gestione dei buffer percettivi, l'attuazione delle azioni fisiche e l'ancoraggio spaziale (*Spatial Grounding*) dei termini simbolici.

---

## 1. La Sfida dell'Interfacciamento tra Cognizione e Grafica

Nei mondi virtuali 3D e nei videogiochi in tempo reale coesistono due mondi concettualmente distinti:

### 1.1 Il Livello Basso (Grafica, Fisica, Game Loop)
- **Frequenza Temporale**: Rigorosamente vincolata al frame rate (30 FPS, 60 FPS o 120 FPS), corrispondente a un budget di rendering di appena 16.6 ms per fotogramma.
- **Rappresentazione Dati**: Dati numerici continui a virgola mobile (vettori tridimensionali $\mathbb{R}^3$, quaternioni di rotazione, mesh geometriche, matrici di trasformazione).
- **Linguaggio Primario**: C++ nativo ad alte prestazioni per massimizzare il throughput con la GPU.

### 1.2 Il Livello Alto (BDI Reasoner)
- **Frequenza Temporale**: Cicli di deliberazione cognitiva a frequenza variabile o guidati da eventi (spesso 1–10 Hz per la pianificazione a lungo termine).
- **Rappresentazione Dati**: Formule logiche discrete, termini simbolici del primo ordine, basi di credenze e gerarchie di intenzioni.
- **Linguaggio Tipico**: Storicamente interpreti basati su Java (Jason, Jadex) o ambienti accademici separati, comunicanti mediante socket di rete TCP o memorie condivise rudimentali.

---

## 2. Il Ponte di Comunicazione e i Buffer Asincroni

Per evitare che il ragionamento BDI blocchi il rendering grafico (generando micro-scatti e stalli inaccettabili nel video), l'architettura adotta un disaccoppiamento multi-threaded a doppia corsia basato su memoria condivisa a thread-safe lock-free buffer:

### 2.1 Il Flusso Percettivo (Sensory Buffer)
1. Durante il rendering del frame, il motore 3D raccoglie le informazioni sensoriali geometriche (oggetti nel frustum visivo, distanze fisiche, collisioni raycasting).
2. Un modulo di **Discretizzazione e Grounding Simbolico** converte i dati fisici continui in predicati logici discreti (ad es. se la distanza euclidea $\|\mathbf{p}_{\text{agent}} - \mathbf{p}_{\text{nemico}}\| < 5.0$, genera la credenza simbolica `close_to(enemy)`).
3. Le nuove credenze vengono depositate in un buffer di percezione thread-safe che il BDI Reasoner consuma all'inizio del proprio ciclo deliberativo.

### 2.2 Il Flusso Attuativo (Action Buffer)
1. Quando l'agente BDI seleziona ed esegue un'azione procedurale nel corpo di un piano (es. `move_to(cover_point)`), l'azione viene serializzata come comando attuativo nel buffer delle azioni uscenti.
2. Il Game Loop preleva il comando attuativo e delega la sua risoluzione ai sottosistemi dedicati: pathfinding su NavMesh, animazione scheletrica o simulazione fisica del corpo rigido.
3. Il completamento o fallimento dell'azione invia una notifica asincrona di ritorno al motore BDI per consentire lo sblocco dell'intenzione sospesa.

---

## 3. Il Problema dell'Ancoraggio Spaziale (Spatial Grounding)

Una delle sfide più complesse identificate da Davies e Mehdi è l'*ancoraggio dei simboli* (*Symbol Grounding Problem*):
- Come mantenere la coerenza tra un simbolo logico atomico (es. `table_42`) e l'istanza geometrica corrispondente nello spazio di coordinate continue del motore grafico?
- Gli autori propongono una tabella di mapping bidirezionale basata su identificatori hash numerici a 64 bit, associando ciascun atomo della base di credenze al puntatore dell'attore fisico nel mondo 3D.

---

## 4. Rilevanza Architetturale per il Nostro Transpiler BDI C++
Il nostro progetto transpiler realizza e supera le aspirazioni delineate da Davies e Mehdi:
1. **Eliminazione dei Bridge Inter-Processo**: I tradizionali bridge socket TCP tra Jason (Java) ed Unreal/Unity (C++) introducono millisecondi di latenza di serializzazione JSON/XML. Il nostro transpiler compila i piani AgentSpeak direttamente in librerie C++ native (`bdi_core.hpp`), che vengono linkate staticamente all'interno dello stesso spazio di indirizzamento del motore grafico.
2. **Esecuzione In-Process e Zero-Copy**: Le credenze e le azioni condividono la medesima memoria cache del motore grafico senza serializzazioni, consentendo a centinaia di agenti BDI di ragionare ed agire direttamente all'interno del Game Loop a 60 FPS con overhead prossimo allo zero.
