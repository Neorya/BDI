// Waiter — Floor Service BDI Agent (VEsNA-ProC++ + LÖVE2D)
role(waiter).

+!start : my_home(H) <-
    move_to(H);
    say("Ready to serve!").

+!take_order(Item, Table) : true <-
    move_to(Table);
    say("Right away! Sending to kitchen.");
    move_to(pass_counter);
    .send(chef, achieve, cook(Item, Table)).

+dish_ready(Item, Table) : true <-
    move_to(pass_counter);
    pickup(Item);
    move_to(Table);
    serve_table(Table);
    say("Enjoy your order!");
    -dish_ready(Item, Table);
    !notify_customer(Item, Table).

+!notify_customer(Item, table_1) : true <-
    .send(alice, tell, served(Item));
    move_to(counter_1).

+!notify_customer(Item, table_2) : true <-
    .send(marco, tell, served(Item));
    move_to(counter_2).

+!notify_customer(Item, table_3) : true <-
    .send(clara, tell, served(Item));
    move_to(counter_1).
