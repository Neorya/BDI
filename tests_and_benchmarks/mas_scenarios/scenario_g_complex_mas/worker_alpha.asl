// Worker Alpha ASL
+team_member[source(M)] : true <-
    .print("WorkerAlpha: Registrato segnale team dal coordinator: ", M).

+!esegui_task(T) : true <-
    .print("WorkerAlpha: Ricevuto task cons: ", T);
    .add_annot(T, completato, TAnnotato);
    .print("WorkerAlpha: Applicata annotazione al task: ", TAnnotato).
