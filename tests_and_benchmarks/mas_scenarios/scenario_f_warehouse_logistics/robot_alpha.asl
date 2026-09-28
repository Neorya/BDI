// Warehouse Robot Alpha
batteria(100).
stato("operativo").

+!trasporta(Pacco, Zona) : batteria(B) & B > 40 <-
    .print("RobotAlpha: Preso in carico", Pacco, "per", Zona, ". Batteria iniziale:", B);
    .wait(10);
    -batteria(B);
    +batteria(B - 35);
    .print("RobotAlpha: Consegna di", Pacco, "effettuata in", Zona, ". Batteria residua:", B - 35).

+!trasporta(Pacco, Zona) : batteria(B) & B <= 40 <-
    .print("RobotAlpha: Batteria critica (", B, "%). Inizio ricarica di emergenza.");
    !ricarica;
    !trasporta(Pacco, Zona).

+!ricarica : true <-
    .print("RobotAlpha: In ricarica rapida...");
    .wait(10);
    -batteria(_);
    +batteria(100);
    .print("RobotAlpha: Ricarica completata (100%).").
