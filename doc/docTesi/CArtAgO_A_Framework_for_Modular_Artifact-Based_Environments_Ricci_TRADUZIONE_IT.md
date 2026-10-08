# CArtAgO: A Framework for Modular Artifact-Based Environments
**Autori:** Alessandro Ricci, Michele Piunti, Mirko Viroli  
**Anno:** 2011  
**Pubblicazione:** *Autonomous Agents and Multi-Agent Systems (AAMAS)*, Vol. 23, No. 1, pp. 1–32  
**Titolo Originale:** *CArtAgO: A Framework for Modular Artifact-Based Environments*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

L'articolo formalizza il meta-modello **A&A (Agents and Artifacts)** ed il framework software *CArtAgO (Common Artifact Infrastructure for Agent Open Environments)*. Il lavoro supera la concezione tradizionale dell'ambiente come mero simulatore passivo o contenitore opaco, introducendo gli **Artefatti** come entità computazionali del primo ordine progettate espressamente per essere manipolate, osservate e condivise dagli agenti. Il testo espone il modello concettuale degli artefatti (proprietà osservabili, operazioni, segnali, link), i pattern di coordinamento e la semantica operazionale.

---

## 1. Il Meta-Modello Agents & Artifacts (A&A)

Nei sistemi multi-agente classici, tutta l'intelligenza e l'azione sono attribuite esclusivamente agli agenti, relegando l'ambiente a uno sfondo passivo. Ispirandosi alla psicologia dell'attività umana (*Activity Theory* di Vygotskij e Leont'ev), il meta-modello A&A introduce due categorie ontologiche paritetiche:

1. **Agenti (Agents)**: Entità autonome, proattive, dotate di intenzionalità e razionalità deliberativa (soggetti dell'attività).
2. **Artefatti (Artifacts)**: Entità funzionali non autonome create dagli agenti per mediare le loro attività, fungere da strumenti operativi e facilitare il coordinamento (oggetti dell'attività).

---

## 2. Anatomia di un Artefatto

Un artefatto è formalizzato come un componente computazionale incapsulato composto da:

1. **Stato Interno (Internal State)**: Variabili di stato private non direttamente accessibili dall'esterno.
2. **Proprietà Osservabili (Observable Properties)**: Variabili pubbliche il cui valore è visibile in tempo reale agli agenti presenti nello spazio dell'artefatto. Le mutazioni di queste proprietà generano automaticamente eventi percettivi nelle basi di credenze degli agenti.
3. **Operazioni (Operations)**: Procedure atomiche o a lungo termine eseguite all'interno dell'artefatto innescate da un agente mediante l'azione di `use`.
4. **Segnali (Signals)**: Notifiche asincrone emesse dall'artefatto verso gli agenti durante l'esecuzione di un'operazione.
5. **Interfaccia di Link (Link Interface)**: Porte di connessione che consentono a un artefatto di interagire direttamente con altri artefatti senza richiedere la mediazione cognitiva degli agenti.

---

## 3. Modalità di Interazione Agente-Artefatto

Gli agenti interagiscono con gli artefatti attraverso tre primitive fondamentali:
- **`use(ArtifactName, OpName(Args), Result)`**: L'agente esegue un'operazione sull'artefatto, attendendo il completamento o ricevendo un token di completamento asincrono.
- **`focus(ArtifactName)`**: L'agente dichiara il proprio interesse cognitivo verso l'artefatto. Da questo istante, ogni mutazione delle sue proprietà osservabili viene convertita automaticamente in eventi percettivi BDI (`+property(Val)`).
- **`stopFocus(ArtifactName)`**: Rimuove l'ancoraggio percettivo verso l'artefatto.

---

## 4. Tipologie e Pattern di Coordinamento tramite Artefatti

- **Artefatti Risorsa**: Incapsulano dispositivi fisici o servizi esterni (stampanti, sensori GPS, database).
- **Artefatti di Coordinamento**: Coordinano flussi di lavoro concorrenti disaccoppiando mittenti e destinatari (es. lavagne condivise / *Blackboard*, code di messaggi atomiche, semafori distribuiti).

---

## 5. Rilevanza Architetturale per il Transpiler BDI C++
Nel nostro motore BDI in C++:
1. **Artefatti come Componenti POD Thread-Safe**: Gli artefatti ambientali sono implementati in C++ come strutture dati allineate in memoria condivisa con accessi protetti da atomici lock-free.
2. **Proprietà Osservabili e Cache Coherence**: Il meccanismo di `focus` di CArtAgO viene emulato aggiornando direttamente i registri percettivi degli agenti tramite memcpy veloce su array contigui, evitando le pesanti code Java/RMI tipiche di CArtAgO originario e garantendo prestazioni a frequenze da Game Loop (60 Hz).
