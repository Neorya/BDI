# Ecosistema VEsNA: VEsNA, VEsNA-Pro e Regia
**Autori:** A. Ferrando, A. Gatti, V. Mascardi, L. Casale, S. Stucchi, E. Vassallo (Università di Genova — DIBRIS, in collaborazione con *Untold Games*)  
**Anni:** 2023–2026  
**Riferimenti in `bib.bib`:** `ferrando2026vesnafast`, `gatti2026vesnapro`, `vassallo2026regia`  
**Sintesi dei Concetti Chiave ad Uso Tesi**

---

## 1. VEsNA (*Virtual Environments via Natural Language Agents*)
- **Architettura Mind–Body:** separa la mente cognitiva dell'agente BDI (eseguita su **JVM / Jason / JaCaMo**) dal corpo situato nell'ambiente 3D (**Unity**, poi **Godot**).
- **Comunicazione:** percezioni e direttive di azione viaggiano in modo asincrono come messaggi **JSON su WebSocket**.
- **Focus:** integrare agenti BDI, ambienti virtuali/VR e interazione in linguaggio naturale (chatbot).

---

## 2. VEsNA-Pro (`gatti2026vesnapro`)
- **Estensione narrativa:** estende i piani AgentSpeak(L) di VEsNA con **propensioni psicologiche e tratti di personalità** per generare narrazione emergente.
- **Validazione:** applicato a scenari ispirati al titolo *City 20* di *Untold Games*, dimostrando NPC con atteggiamenti riconoscibili, permanenza dell'identità e autonomia decisionale senza scripting rigido.

---

## 3. Regia (`vassallo2026regia`)
- **Obiettivo:** tesi magistrale (UniGe, ottobre 2026) che introduce un **Domain-Specific Language (DSL)** per rendere l'authoring di *VEsNA-ProC* accessibile ai game designer senza dover scrivere direttamente codice AgentSpeak(L)/Java complesso.

---

## 4. Posizionamento di *VESNAPRO C++* rispetto alla Linea VEsNA
- *VEsNA*, *VEsNA-Pro* e *Regia* dimostrano il valore **espressivo e narrativo** degli agenti BDI nei videogiochi, ma restano vincolati all'esecuzione su **Jason (JVM) + bridge WebSocket/JSON**.
- **VESNAPRO C++** completa la filiera sul versante **prestazionale e runtime**: sostituisce l'interprete JVM e il bridge IPC compilando i piani AgentSpeak(L) **Ahead-Of-Time in C++17 nativo** direttamente dentro Godot 4 (via GDExtension), eliminando pause GC e latenza di serializzazione.
