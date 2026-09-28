// Warehouse Dispatcher
pacco("Pacco_A", "Zona_North").
pacco("Pacco_B", "Zona_South").

+!start : true <-
    .print("Dispatcher: Assegnazione ordini di magazzino in corso...");
    !assegna_ordini.

+!assegna_ordini : pacco(P, Z) <-
    .print("Dispatcher: Assegno ordine:", P, "destinato a:", Z);
    .send("robot_alpha", "achieve", trasporta(P, Z));
    -pacco(P, Z);
    !assegna_ordini.

+!assegna_ordini : not pacco(_, _) <-
    .print("Dispatcher: Tutti i pacchi di magazzino sono stati assegnati.").
