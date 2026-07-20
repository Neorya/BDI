// Fatti di base (Credenze esplicite)
battery_level(80).
dirt_detected(cucina).
dirt_detected(soggiorno).

// REGOLA 1: Deduce se l'agente è in stato di "low_battery" in base al livello numerico
low_battery :- battery_level(B) & B <= 20 .

// REGOLA 2: Una stanza necessita pulizia se c'è sporco E se NON siamo in low_battery
needs_cleaning(Room) :- dirt_detected(Room) & not low_battery.

// PIANI
+!start : true <-
    .print("Avvio dell'agente Smart Robot.");
    !clean_rooms.

// Se c'è una stanza che necessita pulizia, la puliamo
+!clean_rooms : needs_cleaning(R) <-
    .print("Smart Robot: vado a pulire la stanza: ", R);
    muoviti(R);
    pulisci(R);
    -dirt_detected(R);
    !clean_rooms.

// Se siamo in low_battery, la regola 'needs_cleaning' fallirà, 
// e il motore di risoluzione valuterà questa condizione.
+!clean_rooms : low_battery <-
    .print("Attenzione! La batteria e' troppo bassa. Ritorno alla base di ricarica.");
    muoviti(caricabatterie);
    ricarica(100);
    -battery_level(_);
    +battery_level(100);
    !clean_rooms.

// Se non ci sono né stanze da pulire né la batteria è scarica
+!clean_rooms : true <-
    .print("Nessuna azione richiesta per Smart Robot. Mi metto in standby.");
    muoviti(caricabatterie).
