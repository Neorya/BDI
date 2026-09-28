// Leader Agent
+!start : true <-
    .print("Leader: Inizio trasmissione broadcast a tutti i worker...");
    .broadcast("achieve", task("ispezione_area")).
