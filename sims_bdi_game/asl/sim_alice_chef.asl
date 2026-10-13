// ==============================================================================
// AgentSpeak(L) Specification for Sim: Alice
// Role: Executive Chef & Pantry Manager ("Chef di Casa")
// File: res://asl/sim_alice_chef.asl
// ==============================================================================

// Initial Beliefs
role("chef").
cooking_skill(5).
hunger(80).
energy(75).
hygiene(85).
fun(55).
social(65).
status("idle").
location("living_room").
fridge_stocked.

// Initial Goal
!live.

// ==============================================================================
// REGOLE DI INFERENZA DI RUOLO (AgentSpeak Inference Rules)
// Formula formale: Head :- Body.
// ==============================================================================

// 1. Regola: Dovere di cucinare se i coinquilini hanno fame e c'è cibo in casa
duty_cook :- household_hungry & fridge_stocked & kitchen_clean.

// 2. Regola: Coinquilini che necessitano di cibo
household_hungry :- hungry_roommates(N) & N >= 1.

// 3. Regola: La dispensa è vuota e necessita rifornimento tramite fondi familiari
needs_groceries :- fridge_empty & family_funds(F) & F >= 40.

// 4. Regola: La cucina è pulita e sicura per cucinare
kitchen_clean :- not stove_dirty.

// 5. Regola: Alice è esausta e deve riposare
exhausted :- energy(E) & E < 25.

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
// Priorità 1: Sopravvivenza personale urgente (fame critica)
+!evaluate_duties : hunger(H) & H < 30 <-
    !satisfy_personal_hunger.

// Priorità 2: Sonno critico
+!evaluate_duties : exhausted <-
    !satisfy_sleep.

// Priorità 3: RUOLO CHEF - Cucinare per tutta la casa se c'è fame
+!evaluate_duties : duty_cook <-
    !cook_family_feast.

// Priorità 4: RUOLO CHEF - Comprare provviste per la dispensa
+!evaluate_duties : needs_groceries <-
    !restock_pantry.

// Priorità 5: Igiene personale
+!evaluate_duties : hygiene(Hy) & Hy < 30 <-
    !satisfy_hygiene.

// Priorità 6: Svago e socialità
+!evaluate_duties : fun(F) & F < 40 <-
    !satisfy_fun.

// Fallback: Relax o girovagare
+!evaluate_duties : true <-
    !idle_activity.

// ==============================================================================
// PIANI ESECUTIVI DELLE AZIONI
// ==============================================================================

// Piano: Cucinare banchetto per tutta la casa
+!cook_family_feast : true <-
    interact_object("stove");
    serve_meal_on("dining_table");
    -household_hungry;
    +food_ready_on_table.

// Piano: Rifornire dispensa
+!restock_pantry : true <-
    buy_groceries(40);
    interact_object("fridge");
    -fridge_empty;
    +fridge_stocked.

// Piano: Fame personale
+!satisfy_personal_hunger : true <-
    interact_object("fridge");
    -hunger(_);
    +hunger(100).

// Piano: Sonno
+!satisfy_sleep : true <-
    interact_object("bed_alice");
    -energy(_);
    +energy(100).

// Piano: Igiene
+!satisfy_hygiene : true <-
    interact_object("shower");
    -hygiene(_);
    +hygiene(100).

// Piano: Svago
+!satisfy_fun : true <-
    interact_object("tv");
    -fun(_);
    +fun(100).

// Piano: Attività di svago in casa
+!idle_activity : true <-
    interact_object("sofa").

// Override comandi del giocatore
+!player_command(Action, Target) : true <-
    execute_player_task(Action, Target).
