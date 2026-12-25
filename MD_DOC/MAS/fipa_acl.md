# Comunicazione tra Agenti: FIPA-ACL e FIPA-KQML in VEsNA-ProC++

Nei Sistemi Multi-Agente (MAS), la comunicazione è modellata sulla teoria degli **Atti Linguistici (Speech Acts)**. Gli standard di riferimento sono **FIPA-ACL** (*Agent Communication Language*) e **FIPA-KQML** (*Knowledge Query and Manipulation Language*), quest'ultimo adottato storicamente da Jason e riprodotto nel runtime **VEsNA-ProC++**.

---

## 1. Struttura di un Messaggio e Annotazione `[source(Origin)]`
Un messaggio `bdi::Message` non trasporta solo dati grezzi, ma una **performativa** (l'intenzione comunicativa del mittente), il **mittente**, il **destinatario** e il **contenuto** (un `bdi::Literal`).

```cpp
struct Message {
    std::string sender;
    std::string receiver;
    std::string performative; // es. "tell", "untell", "achieve", "askOne"
    Literal content;
};
```

Quando un agente riceve un messaggio nella propria `mailbox`, `Agent::reasoningCycle()` (Fase 1 — *Belief & Mail Ingestion*) timbra automaticamente il letterale con l'annotazione di provenienza **`[source(Sender)]`** (es. `dirty(kitchen)[source(smart_robot)]`), preservando l'epistemologia dell'agente:
* `[source(self)]`: credenza generata internamente dall'agente stesso;
* `[source(percept)]`: percezione sensoriale proveniente dall'ambiente (Godot);
* `[source(NomeAgente)]`: informazione ricevuta da un altro agente tramite `.send(...)`.

---

## 2. Mappatura Performative: FIPA-ACL vs. FIPA-KQML

| Categoria | FIPA-ACL | FIPA-KQML (Jason / VEsNA-ProC++) | Effetto sul destinatario |
| :--- | :--- | :--- | :--- |
| **Assertiva** | `inform` | `tell` | Aggiunge la credenza `+p[source(Sender)]` e genera l'evento corrispondente |
| **Negazione / Ritrattazione** | `disconfirm` | `untell` | Rimuove la credenza `-p[source(Sender)]` |
| **Direttiva** | `request` | `achieve` | Invia un obiettivo di raggiungimento `+!g[source(Sender)]` |
| **Interrogativa (stato/valore)** | `query-if` / `query-ref` | `askOne` | Interroga la `BeliefBase` del destinatario per un fatto/binding |
| **Interrogativa (piani)** | *(estensione)* | `askHow` | Richiede un piano (non supportata a runtime in VEsNA-ProC++ per via della compilazione AOT statica) |

---

## 3. Social Reasoning e Fiducia (Trust)
Grazie alle annotazioni `[source(...)]`, un piano AgentSpeak(L) può decidere **di chi fidarsi** direttamente nel contesto del piano:

```prolog
+enemy_spotted(Pos)[source(scout)] : trusted(scout) <-
    !move_to_intercept(Pos).
```

Se lo stesso fatto arriva da un agente non fidato, il contesto fallisce e l'agente può ignorarlo o verificarlo autonomamente.

---

## 4. Prestazioni in VEsNA-ProC++ (`WB3.4` Message Flooding)
Nel runtime C++17, i messaggi tra agenti locali viaggiano in memoria tramite la `directory` statica di `bdi::Agent` (zero socket IPC per comunicazioni intra-processo). Nel benchmark **`WB3.4`** (*Message Flooding* fino a $N = 5{,}000$ agenti), VEsNA-ProC++ e Jason 3.3.0 (dopo warm-up HotSpot C2 JIT) raggiungono tempi paragonabili (~1× a $N=5{,}000$: $11.00\,\text{ms}$ vs $10.86\,\text{ms}$), con VEsNA-ProC++ privo di allocazioni GC e con memoria deterministica RAII.
