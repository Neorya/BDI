# The Environment Interface Standard (EIS)
**Autori:** Tristan M. Behrens, Mehdi Dastani, Jürgen Dix, Michael Köster  
**Anno:** 2011  
**Pubblicazione:** *Autonomous Agents and Multi-Agent Systems*, Vol. 23, No. 2, pp. 158–195  
**Titolo Originale:** *The Environment Interface Standard*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

La proliferazione di linguaggi e piattaforme eterogenee per la programmazione di agenti (Jason, 2APL, GOAL, Jadex) ha storicamente sofferto della mancanza di uno standard unificato per il collegamento degli agenti ai simulatori ambientali. Il presente articolo introduce e standardizza l'**Environment Interface Standard (EIS)**, una specifica formale ed una libreria Java per interfacciare in modo trasparente qualsiasi piattaforma di agenti a qualsivoglia ambiente simulato o reale (come Unreal Tournament, robosoccer, o micro-mondi a griglia).

---

## 1. La Separazione Agente-Ambiente nell'EIS

EIS adotta un modello concettuale a tre livelli:
$$\text{Piattaforma di Agenti} \xleftrightarrow{\quad \text{EIS Layer} \quad} \text{Ambiente Simulato (Sim)} \longleftrightarrow \text{Mondo Fisico}$$

### 1.1 Concetti Fondamentali
1. **Ambiente (Environment)**: Il simulatore complessivo che governa le leggi fisiche, le collisioni e il tempo.
2. **Entità (Entity)**: Il corpo o l'avatar fisico nel mondo simulato attraverso cui un agente agisce e percepisce.
3. **Agente (Agent)**: L'entità cognitiva BDI ospitata sulla piattaforma software.
4. **Attaccamento (Attachment)**: La relazione di controllo dinamica stabilita tra un agente e una specifica entità (`registerAgent`, `associateEntity`).

---

## 2. L'Interfaccia Formale `EnvironmentInterfaceStandard`

L'interfaccia EIS specifica un contratto programmatico rigoroso basato su metodi essenziali:

### 2.1 Gestione del Ciclo di Vita
- `init(Map<String, Parameter> params)`: Inizializza l'ambiente con parametri di configurazione.
- `start()`: Avvia la simulazione o sblocca il loop fisico.
- `pause()`, `kill()`: Controllano la sospensione e distruzione dell'ambiente.

### 2.2 Gestione di Agenti ed Entità
- `registerAgent(String agentName)`: Registra un nuovo agente cognitivo nell'infrastruttura.
- `associateEntity(String agentName, String entityName)`: Lega l'agente all'entità fisica, consentendogli di inviare comandi ed estrarre dati percettivi.

### 2.3 Percezione e Azione
- `performAction(String agentName, Action action)`: Invia un'azione atomica all'entità associata. Restituisce un feedback immediato o solleva eccezioni di attuazione non valida.
- `getAllPercepts(String agentName)`: Restituisce l'elenco completo di precetti atomici (`Collection<Percept>`) rilevati dall'entità nel ciclo corrente.

---

## 3. Gestione della Sincronizzazione: Push vs. Pull

EIS supporta formalmente due modalità di interazione:
- **Modalità Pull (Interrogazione su Richiesta)**: L'agente invoca `getAllPercepts` all'inizio del proprio ciclo di deliberazione. Ideale per ambienti sincroni o a turni.
- **Modalità Push (Guidata da Eventi)**: L'ambiente invia notifiche asincrone (`EnvironmentListener::handlePercept`) alla piattaforma di agenti ogni volta che lo stato fisico muta. Ideale per ambienti in tempo reale ad alta frequenza.

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
Nel nostro framework BDI C++:
1. **Adattatore C++ Zero-Cost per EIS**: Implementiamo un layer di astrazione concettualmente identico ad EIS (`bdi::EnvironmentInterface`), ma interamente in C++ nativo:
   - Le azioni e le percezioni non sono oggetti Java serializzati, ma struct C++ POD passate per puntatore o referenza costante;
   - L'invocazione di `performAction` ed il recupero dei precetti operano tramite lock-free queues, eliminando tutti i ritardi di serializzazione e consentendo il supporto diretto per ambienti grafici moderni.
