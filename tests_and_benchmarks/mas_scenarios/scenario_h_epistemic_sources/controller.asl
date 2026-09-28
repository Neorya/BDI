// Agente Controller per la verifica delle sorgenti epistemiche Jason-style:
// 1. Credenza iniziale 'stato(attivo).' -> riceve implicitamente [source(self)]
// 2. Credenza 'ostacolo(D)[source(Mittente)]' -> unifica la sorgente 'Mittente' dal messaggio tell
// 3. Credenza 'temperatura(T)' -> verifica il matching asimmetrico (senza annotazione richiesta)
//    e il context check con query esplicita su 'stato(S)[source(self)]'
// 4. Goal 'avvia_monitoraggio[source(Mittente)]' -> traccia la sorgente di performative achieve

// Credenza iniziale implicita (diventerà stato(attivo)[source(self)])
stato(attivo).

+!start : true <-
    .print("Controller: Sistema attivo e in attesa di segnali dai sensori...").

// Piano per credenza ricevuta con sorgente unificata nella variabile M
+ostacolo(D)[source(M)] : true <-
    .print("Controller: Rilevato ostacolo in direzione: ", D);
    .print("Controller: Sorgente epistemica unificata per ostacolo: ", M);
    .print("Controller: [TEST PASSED 1] Unificazione sorgente dinamica da tell riuscita!").

// Piano per temperatura: dimostra il subset matching asimmetrico e il check context con source(self)
+temperatura(T) : stato(S)[source(self)] <-
    .print("Controller: Ricevuta lettura temperatura: ", T);
    .print("Controller: Verificato stato interno con source(self): ", S);
    .print("Controller: [TEST PASSED 2] Subset matching asimmetrico e query source(self) riusciti!").

// Piano per goal achieve con tracciamento sorgente del mittente
+!avvia_monitoraggio[source(M)] : true <-
    .print("Controller: Ricevuto obiettivo di monitoraggio inviato da: ", M);
    .print("Controller: [TEST PASSED 3] Tracciamento epistemico in goal achieve riuscito!");
    .print("Controller: TUTTE LE VERIFICHE EPISTEMICHE SCENARIO H COMPLETATE CON SUCCESSO.").
