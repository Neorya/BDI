// ==============================================================================
// AgentSpeak(L) Specification for Sim: Charlie
// Role: Estate Caretaker & Housekeeper ("Addetto alle Pulizie & Manutentore")
// File: res://asl/sim_charlie_cleaner.asl
// ==============================================================================

// Initial Beliefs
role("housekeeper").
hunger(65).
energy(70).
hygiene(80).
fun(50).
social(55).
status("idle").
location("bathroom").
dirty_objects_count(0).

// Initial Goal
!live.

// ==============================================================================
// REGOLE DI INFERENZA DI RUOLO (AgentSpeak Inference Rules)
// Formula formale: Head :- Body.
// ==============================================================================

// 1. Regola: Emergenza igienica prioritaria (bagno sporco o stoviglie sporche)
urgent_sanitation :- bathroom_dirty | dirty_dishes.

// 2. Regola: Disordine diffuso rilevato nella casa
house_messy :- dirty_objects_count(D) & D >= 1.

// 3. Regola: Capacità fisica di eseguire pulizie (energia sufficiente)
ready_to_clean :- energy(E) & E >= 15.

// 4. Regola: Dovere primario di pulizia attiva
duty_clean :- (urgent_sanitation | house_messy) & ready_to_clean.

// 5. Regola: Coinquilino affamato (anche Charlie cerca cibo se servito a tavola)
food_served_ready :- food_ready_on_table.

// ==============================================================================
// PIANI COGNITIVI BDI (AgentSpeak Plans)
// Formula formale: TriggerEvent : ContextGuard <- PlanBody.
// ==============================================================================

// Ciclo di vita principale
+!live : true <-
    !evaluate_duties;
    .wait(1000);
    !live.

// Selezione priorità deliberativa:
// Priorità 1: Sopravvivenza personale (fame critica)
+!evaluate_duties : hunger(H) & H < 30 <-
    !satisfy_hunger.

// Priorità 2: RUOLO HOUSEKEEPER - Sanificazione urgente bagno o stoviglie
+!evaluate_duties : urgent_sanitation & ready_to_clean <-
    !sanitize_urgent_area.

// Priorità 3: RUOLO HOUSEKEEPER - Pulizia e riordino generale
+!evaluate_duties : duty_clean <-
    !clean_and_organize_house.

// Priorità 4: Cibo caldo servito a tavola dallo Chef Alice
+!evaluate_duties : food_served_ready & hunger(H) & H < 70 <-
    !eat_served_meal.

// Priorità 5: Sonno
+!evaluate_duties : energy(E) & E < 25 <-
    !satisfy_sleep.

// Priorità 6: Igiene personale
+!evaluate_duties : hygiene(Hy) & Hy < 35 <-
    !satisfy_hygiene.

// Fallback: Relax sul divano
+!evaluate_duties : true <-
    !relax_sofa.

// ==============================================================================
// PIANI ESECUTIVI DELLE AZIONI
// ==============================================================================

// Piano: Sanificazione urgente (doccia e lavandino)
+!sanitize_urgent_area : bathroom_dirty <-
    interact_object("shower");
    interact_object("sink");
    -bathroom_dirty.

+!sanitize_urgent_area : dirty_dishes <-
    interact_object("dining_table");
    interact_object("sink");
    -dirty_dishes.

// Piano: Pulizia generale e riordino della casa
+!clean_and_organize_house : true <-
    interact_object("dining_table");
    interact_object("sink");
    -dirty_objects_count(_);
    +dirty_objects_count(0).

// Piano: Mangiare il pasto preparato da Alice
+!eat_served_meal : true <-
    interact_object("dining_table");
    -hunger(_);
    +hunger(100);
    +dirty_dishes.

// Piano: Fame personale al frigo
+!satisfy_hunger : true <-
    interact_object("fridge");
    -hunger(_);
    +hunger(100).

// Piano: Dormire nel proprio letto
+!satisfy_sleep : true <-
    interact_object("bed_charlie");
    -energy(_);
    +energy(100).

// Piano: Doccia personale
+!satisfy_hygiene : true <-
    interact_object("shower");
    -hygiene(_);
    +hygiene(100).

// Piano: Relax
+!relax_sofa : true <-
    interact_object("sofa");
    -fun(F);
    +fun(F + 25).

// Override comandi del giocatore
+!player_command(Action, Target) : true <-
    execute_player_task(Action, Target).
