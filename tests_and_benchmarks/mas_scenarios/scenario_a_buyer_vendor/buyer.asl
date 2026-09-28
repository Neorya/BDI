// Buyer Agent
budget(100).
wanted("laptop", 80).

+!start : wanted(Item, Price) <-
    .print("Buyer: Richiedo preventivo per", Item, "a max", Price);
    .send("vendor", "achieve", request_quote(Item, Price)).

+!deal_accepted(Item, FinalPrice) : budget(B) & B >= FinalPrice <-
    .print("Buyer: Accetto l'offerta per", Item, "al prezzo di", FinalPrice);
    -budget(B);
    +budget(B - FinalPrice);
    .print("Buyer: Transazione completata. Nuovo budget:", B - FinalPrice).
