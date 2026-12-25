// Customer — Café Guest BDI Agent (VEsNA-ProC++ + LÖVE2D)
role(customer).

+!start : my_table(T) <-
    move_to(T);
    say("Hi! Ready to order.");
    !order_food.

+!order_food : my_waiter(W) & my_order(Item) & my_table(T) <-
    say("Waiter, one order please!");
    .send(W, achieve, take_order(Item, T)).

+served(Item) : true <-
    say("Delicious! Thank you!");
    eat(Item);
    -served(Item).

+!order_again : my_waiter(W) & my_order(Item) & my_table(T) <-
    say("Another round, please!");
    .send(W, achieve, take_order(Item, T)).
