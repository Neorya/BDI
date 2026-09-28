// Agente sensore che comunica con il controller trasmettendo credenze e richieste
// Invia messaggi tell (con sorgente tracciata nel destinatario come source(sensor_agent))
// e richieste achieve.

+!start : true <-
    .print("SensorAgent: Inizializzazione sensori completata.");
    .send(controller, tell, ostacolo(nord));
    .send(controller, tell, temperatura(23.5));
    .send(controller, achieve, avvia_monitoraggio).
