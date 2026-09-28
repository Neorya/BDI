// Contractor 2
distanza(80).
carico_lavoro(10).

+!cfp(TaskName, MaxBudget) : distanza(D) & carico_lavoro(C) <-
    .print("Contractor2: Valutazione CFP per", TaskName);
    .send("manager", "achieve", propose(TaskName, 90)).

+!accept_proposal(TaskName) : true <-
    .print("Contractor2: Aggiudicato task", TaskName, "- Inizio lavoro!");
    !esegui_task(TaskName).

+!esegui_task(TaskName) : true <-
    .print("Contractor2: Task", TaskName, "COMPLETATO con successo.").
