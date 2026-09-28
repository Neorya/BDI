// Initial beliefs
batteria(100).
posizione(caricabatterie).
stanza(cucina).
stanza(soggiorno).
sporco(soggiorno).

// Initial goal
+!start : true <- 
    .print("Robot ready for cleaning");
    !ispeziona.

// Plan: Inspect rooms
+!ispeziona : batteria(B) & B > 30 <-
    .print("Battery sufficient (", B, "%). Starting inspection...");
    !pulisci_se_sporco.

// Plan: Go recharge if battery low
+!ispeziona : batteria(B) & B <= 30 <-
    .print("Battery low (", B, "%). Going to recharge.");
    !ricarica.

// Plan: Search dirty rooms
+!pulisci_se_sporco : sporco(S) <-
    .print("Found dirt in: ", S);
    muoviti(S);
    -posizione(caricabatterie);
    +posizione(S);
    pulisci(S);
    -sporco(S);
    .print("Room ", S, " cleaned!");
    !ispeziona.

+!pulisci_se_sporco : not sporco(_) <-
    .print("All rooms are clean. Resting.");
    muoviti(caricabatterie);
    -posizione(soggiorno);
    -posizione(cucina);
    +posizione(caricabatterie).

// Plan: Recharge
+!ricarica : posizione(caricabatterie) <-
    .print("Charging...");
    -batteria(_);
    +batteria(100);
    .print("Recharge complete.");
    !ispeziona.

+!ricarica : not posizione(caricabatterie) <-
    muoviti(caricabatterie);
    -posizione(_);
    +posizione(caricabatterie);
    !ricarica.
