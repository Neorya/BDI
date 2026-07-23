// Logic & Lists Agent
valore(10).
valore(5).
valore(20).

maggiore_di_otto(X) :- valore(X) & X > 8 .

+!start : true <-
    .print("LogicAgent: Avvio test logica e liste...");
    !testa_findall;
    !testa_liste.

+!testa_findall : true <-
    .findall(X, maggiore_di_otto(X), Lista);
    .count(maggiore_di_otto(_), C);
    .print("LogicAgent: Elementi trovati > 8:", Lista, "Conteggio:", C).

+!testa_liste : true <-
    .length([10, 20, 30], L);
    .sort([30, 10, 20], Ordinata);
    .print("LogicAgent: Lunghezza lista:", L, "Lista ordinata:", Ordinata).
