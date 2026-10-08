# The Environment Interface Standard (EIS)

**Autori:** Tristan M. Behrens, Mehdi Dastani, Jürgen Dix, Jochen Meyer  
**Anno:** 2011  
**Pubblicazione:** *International Workshop on Programming Multi-Agent Systems (ProMAS 2010)*, LNCS Vol. 6599, pp. 20–38, Springer  
**DOI / Link:** [10.1007/978-3-642-22723-3_8](https://doi.org/10.1007/978-3-642-22723-3_8)

---

## 1. Obiettivo e Tesi Principale
Gli autori introducono l'**Environment Interface Standard (EIS)**, uno standard architetturale e middleware software progettato per consentire a piattaforme multi-agente eterogenee (es. Jason, 2APL, GOAL, Jadex) di connettersi in modo uniforme e riutilizzabile a qualsiasi ambiente simulato o reale (es. *Unreal Tournament 3*, *StarCraft*, piattaforme robotiche). L'obiettivo primario di EIS è risolvere il problema del codice "a silo", eliminando la necessità di riscrivere da zero connettori ad-hoc per ogni combinazione piattaforma-agenti / ambiente.

---

## 2. Architettura e Concetti Chiave

### 2.1 Il Meta-Modello di Interazione Agente-Ambiente
EIS definisce un'interfaccia standard universale basata su:
- **Entities (Entità Ambientali):** I corpi o gli avatar controllabili all'interno dell'ambiente (es. un bot in UT3 o un'unità in StarCraft);
- **Agent-Entity Mapping:** Meccanismi per associare uno o più agenti razionali alle entità fisiche;
- **Actions:** Esecuzione di comandi d'azione tipizzati inviati dall'agente all'entità;
- **Percepts:** Flusso di percezioni inviate dall'entità all'agente;
- **Environment Management:** Controllo del ciclo di vita della simulazione (`start`, `pause`, `step`, `reset`).

### 2.2 L'Approccio a Middleware e i Suoi Limiti
EIS formalizza elegantemente il connettore Java `EnvironmentInterfaceStandard`:
- Ogni ambiente implementa l'interfaccia;
- Ogni piattaforma agenti importa il client EIS.
- **Limiti:** Sebbene eccellente per competizioni accademiche (come il *Multi-Agent Programming Contest*), il layer middleware aggiuntivo introduce un ulteriore strato di overhead, serializzazione di termini ed elaborazione multi-thread che ostacola le prestazioni in engine commerciali a 60 FPS.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Analisi Critica nel Capitolo Related Works:** La tesi esamina EIS nel Capitolo 3 (`TEXsi/related.tex:217`), riconoscendone il merito concettuale nella standardizzazione delle interfacce ambiente-agente, ma identificandone i limiti di latenza per videogiochi AAA.
2. **Controparte Nativa in VESNAPRO C++:** *VESNAPRO* realizza la medesima separazione concettuale proposta da EIS (agente logico vs entità/nodo fisico del mondo), ma la implementa a costo computazionale nullo tramite le API native **GDExtension** di Godot 4, sostituendo il middleware Java con binding C++ in-process.
