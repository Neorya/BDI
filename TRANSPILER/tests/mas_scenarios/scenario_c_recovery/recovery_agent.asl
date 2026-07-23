// Recovery Agent
connessione(down).

+!start : true <-
    .print("RecoveryAgent: Avvio sistema...");
    !collega.

// Tentativo primario: fallisce se la connessione è down
+!collega : connessione(up) <-
    .print("RecoveryAgent: Connessione primaria attiva.").

// Piano di fallback: scatta quando la primaria è down
+!collega : connessione(down) <-
    .print("RecoveryAgent: Connessione primaria FALLITA. Attivo rete di emergenza.");
    !attiva_emergenza.

+!attiva_emergenza : true <-
    -connessione(down);
    +connessione(up);
    .print("RecoveryAgent: Rete di emergenza ATTIVATA con successo.").
