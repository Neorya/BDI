// Fatti di base (Credenze esplicite)
battery_level(15).
dirt_detected("cucina").
dirt_detected("salotto").

// REGOLA 1: Deduce se l'agente è in stato di "low_battery" in base al livello numerico
low_battery :- battery_level(B) & B <= 20 .

// REGOLA 2: Una stanza necessita pulizia se c'è sporco E se NON siamo in low_battery
// Questa regola interroga un fatto (dirt_detected) e una regola (low_battery)
needs_cleaning(Room) :- dirt_detected(Room) & not low_battery.

// PIANI
+!start : true <-
    .print("Avvio dell'agente intelligente.");
    !clean_rooms.

// Se c'è una stanza che necessita pulizia, la puliamo
+!clean_rooms : needs_cleaning(R) <-
    .print("Vado a pulire la stanza: ", R);
    -dirt_detected(R); // Rimuovo il fatto "c'è sporco"
    !clean_rooms.      // Cerco la prossima stanza

// Se siamo in low_battery, la regola 'needs_cleaning' fallirà, 
// e il motore di risoluzione valuterà questa condizione.
+!clean_rooms : low_battery <-
    .print("Attenzione! La batteria e' troppo bassa. Ritorno alla base di ricarica.").

// Se non ci sono né stanze da pulire né la batteria è scarica
+!clean_rooms : true <-
    .print("Nessuna azione richiesta. Mi metto in standby.").
