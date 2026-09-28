// Manager Agent (Contract Net Protocol)
task("trasporto_pesante", 100).

+!start : task(TaskName, MaxBudget) <-
    .print("Manager: Avvio Call For Proposal (CFP) per:", TaskName);
    .broadcast("achieve", cfp(TaskName, MaxBudget)).

+!propose(TaskName, BidAmount) : true <-
    .print("Manager: Ricevuta proposta con costo:", BidAmount);
    +offerta(TaskName, BidAmount);
    !controlla_offerte.

+!controlla_offerte : offerta(TaskName, Cost) & Cost <= 50 <-
    .print("Manager: Offerta eccellente ricevuta (", Cost, ") - Assegnazione immediata.");
    .broadcast("achieve", accept_proposal(TaskName)).

+!controlla_offerte : true <-
    .print("Manager: In attesa di ulteriori offerte...").
