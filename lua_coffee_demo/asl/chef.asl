// Chef — Kitchen BDI Agent (VEsNA-ProC++ + LÖVE2D)
role(chef).

+!start : true <-
    move_to(stove);
    say("Kitchen is open!").

+!cook(Item, table_1) : true <-
    move_to(stove);
    cook_dish(Item);
    move_to(pass_counter);
    say("Order up for Table 1!");
    .send(waiter_1, tell, dish_ready(Item, table_1));
    move_to(stove).

+!cook(Item, table_2) : true <-
    move_to(stove);
    cook_dish(Item);
    move_to(pass_counter);
    say("Order up for Table 2!");
    .send(waiter_2, tell, dish_ready(Item, table_2));
    move_to(stove).

+!cook(Item, table_3) : true <-
    move_to(stove);
    cook_dish(Item);
    move_to(pass_counter);
    say("Order up for Table 3!");
    .send(waiter_1, tell, dish_ready(Item, table_3));
    move_to(stove).
