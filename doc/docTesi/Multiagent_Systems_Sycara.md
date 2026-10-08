# Multiagent Systems

**Autrice:** Katia P. Sycara  
**Anno:** 1998  
**Rivista:** *AI Magazine*, Vol. 19, Fascicolo 2, pp. 79–92  
**DOI / Link:** [10.1609/aimag.v19i2.679](https://doi.org/10.1609/aimag.v19i2.679)  
**File Associato:** `Multiagent_Systems_Sycara.pdf`

---

## 1. Obiettivo e Tesi Principale
In questo celebre articolo panoramico pubblicato su *AI Magazine*, Katia Sycara sintetizza i principi teorici, le motivazioni ingegneristiche e le sfide applicative dei **Sistemi Multi-Agente (MAS)**. Sycara illustra perché i sistemi composti da molteplici agenti cooperanti o concorrenti sono superiori ai sistemi monolitici centralizzati nella risoluzione di problemi distribuiti, aperti, eterogenei e spazialmente dislocati.

---

## 2. Architettura e Concetti Chiave

### 2.1 Perché i Sistemi Multi-Agente?
Sycara individua sei motivazioni cardine per l'adozione di architetture MAS:
1. **Distribuzione Computazionale e Parallelismo:** Suddivisione di carichi di calcolo massivi su nodi eterogenei;
2. **Modularità e Scalabilità:** Capacità di aggiungere o rimuovere agenti senza riprogettare l'intero sistema;
3. **Robustezza e Tolleranza ai Guasti:** Assenza di un singolo punto di fallimento (*Single Point of Failure*);
4. **Dominio Naturalmente Distribuito:** Risoluzione di problemi intrinsecamente distribuiti (reti di sensori, logistica, simulazioni urbane o tattiche);
5. **Integrazione di Sistemi Legacy:** Connessione di software preesistenti incapsulandoli all'interno di agenti wrapper;
6. **Gestione dell'Incertezza:** Aggregazione di viste parziali del mondo tramite coordinamento sociale.

### 2.2 Tecniche di Coordinamento e Negoziazione
- **Distributed Problem Solving (DPS):** Agenti con obiettivi globali condivisi che cooperano per risolvere un problema comune (es. *Contract Net Protocol* di Smith, con annunci di compiti, offerte e assegnazioni).
- **Multi-Agent Systems Competitivi:** Agenti con scopi individuali confliggenti che richiedono meccanismi formali di negoziazione, mediazione e protocolli ad aste.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Motivazione del Progetto:** L'articolo di Sycara fornisce il quadro motivazionale di alto livello per la nostra tesi: nei moderni videogiochi o simulatori, la gestione di centinaia di NPC non deve essere una macchina monolitica centralizzata, ma una società di agenti autonomi coordinati.
2. **Coordinamento Decentralizzato:** *VESNAPRO C++* abilita scenari multi-agente in Godot 4 (es. squadre di robot aspirapolvere o squadriglie di droni) che cooperano mediante messaggi diretti decentralizzati senza collo di bottiglia centrale.
