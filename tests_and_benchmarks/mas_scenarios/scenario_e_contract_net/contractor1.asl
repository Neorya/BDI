// Contractor 1
distanza(40).
carico_lavoro(5).

+!cfp(TaskName, MaxBudget) : distanza(D) & carico_lavoro(C) <-
    .print("Contractor1: Valutazione CFP per", TaskName);
    .send("manager", "achieve", propose(TaskName, 45)).

+!accept_proposal(TaskName) : true <-
    .print("Contractor1: Aggiudicato task", TaskName, "- Inizio lavoro!");
    !esegui_task(TaskName).

+!esegui_task(TaskName) : true <-
    .print("Contractor1: Task", TaskName, "COMPLETATO con successo.").
