// Fatti di base (Credenze esplicite)
battery_level(80).
dirt_detected(cucina).
dirt_detected(soggiorno).

+!start : true <-
    .print("Avvio dell'agente Smart Robot.");
    !clean_rooms.

+!clean_rooms : dirt_detected(R) & battery_level(B) & B > 20 <-
    .print("Smart Robot: vado a pulire la stanza: ", R);
    muoviti(R);
    pulisci(R);
    -dirt_detected(R);
    !clean_rooms.

+!clean_rooms : battery_level(B) & B <= 20 <-
    .print("Attenzione! La batteria e' troppo bassa. Ritorno alla base di ricarica.");
    muoviti(caricabatterie);
    ricarica(100);
    -battery_level(_);
    +battery_level(100);
    !clean_rooms.

+!clean_rooms : true <-
    .print("Nessuna azione richiesta per Smart Robot. Mi metto in standby.");
    muoviti(caricabatterie).
