// Coordinator ASL
+!start : true <-
    .print("Coordinator: Avvio sistema complesso MAS...");
    .broadcast(tell, team_member);
    .length([10, 20, 30, 40], N);
    .print("Coordinator: Calcolata lunghezza lista input: ", N);
    .list_reverse([10, 20, 30, 40], RisInvertito);
    .print("Coordinator: Lista invertita tramite internal action: ", RisInvertito);
    !!supervisiona;
    !assegna_gruppo(["task_pesante", "task_leggero"]).

+!assegna_gruppo([H|T]) : true <-
    .print("Coordinator: Assegno task da testa lista cons: ", H);
    .send(worker_alpha, achieve, esegui_task(H));
    !assegna_gruppo(T).

+!assegna_gruppo([]) : true <-
    .print("Coordinator: Tutti i task della lista cons sono stati distribuiti!").

+!supervisiona : true <-
    .print("Coordinator: Supervisione in background attivata (parallel goal)!");
    .findall(W, team_member[source(W)], Membri);
    .length(Membri, Conteggio);
    .print("Coordinator: Trovati membri del gruppo tramite findall: ", Membri, " totale: ", Conteggio).
