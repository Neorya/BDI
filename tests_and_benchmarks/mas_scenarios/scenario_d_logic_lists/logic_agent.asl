// Logic & Lists Agent
valore(10).
valore(5).
valore(20).

greater_than_eight(X) :- valore(X) & X > 8 .

+!start : true <-
    .print("LogicAgent: Starting logic and lists test...");
    !test_findall;
    !test_lists.

+!test_findall : true <-
    .findall(X, greater_than_eight(X), Lista);
    .count(greater_than_eight(_), C);
    .print("LogicAgent: Elements found > 8:", Lista, "Count:", C).

+!test_lists : true <-
    .length([10, 20, 30], L);
    .sort([30, 10, 20], Sorted);
    .print("LogicAgent: List length:", L, "Sorted list:", Sorted).
