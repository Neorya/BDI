// ==============================================================================
// AgentSpeak(L) Specification for Sim: Bob
// Role: Tech Freelancer & Software Engineer ("Programmatore Freelance")
// File: res://asl/sim_bob_coder.asl
// ==============================================================================

// Initial Beliefs
role("coder").
hunger(70).
energy(65).
hygiene(80).
fun(40).
social(40).
status("idle").
location("office").
sprint_progress(30).
coffee_consumed(0).

// Initial Goal
!live.

// ==============================================================================
// REGOLE DI INFERENZA DI RUOLO (AgentSpeak Inference Rules)
// Formula formale: Head :- Body.
// ==============================================================================

// 1. Regola: Scadenza di programmazione urgente
deadline_urgent :- sprint_progress(P) & P < 70.

// 2. Regola: Idoneità a lavorare al codice (energia sufficiente e non in burnout)
can_code :- energy(E) & E >= 20 & not mental_burnout.

// 3. Regola: Burnout mentale per carenza di svago
mental_burnout :- fun(F) & F < 25.

// 4. Regola: Necessità di caffeina per sostenere lo sprint notturno
needs_caffeine :- energy(E) & E < 50 & deadline_urgent.

// 5. Regola: Dovere primario di programmare e guadagnare simoleons
duty_work :- deadline_urgent & can_code.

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

// Priorità 2: Burnout mentale -> Pausa gaming obbligatoria
+!evaluate_duties : mental_burnout <-
    !recover_burnout.

// Priorità 3: Bisogno di caffeina prima di programmare
+!evaluate_duties : needs_caffeine <-
    !drink_espresso.

// Priorità 4: RUOLO CODER - Portare a termine lo sprint di codice
+!evaluate_duties : duty_work <-
    !develop_software_sprint.

// Priorità 5: Sonno
+!evaluate_duties : energy(E) & E < 20 <-
    !satisfy_sleep.

// Priorità 6: Igiene
+!evaluate_duties : hygiene(Hy) & Hy < 30 <-
    !satisfy_hygiene.

// Fallback: Lavoro continuo o relax
+!evaluate_duties : true <-
    !idle_activity.

// ==============================================================================
// PIANI ESECUTIVI DELLE AZIONI
// ==============================================================================

// Piano: Lavorare al computer e incassare fondi familiari
+!develop_software_sprint : true <-
    interact_object("computer");
    earn_funds(120);
    -sprint_progress(P);
    +sprint_progress(100).

// Piano: Bere caffè espresso per energia e focus
+!drink_espresso : true <-
    interact_object("coffee_machine");
    -energy(E);
    +energy(E + 35);
    -fun(F);
    +fun(F + 15).

// Piano: Pausa gaming per combattere il burnout
+!recover_burnout : true <-
    interact_object("tv");
    -fun(_);
    +fun(100).

// Piano: Mangiare al frigo o al tavolo
+!satisfy_hunger : true <-
    interact_object("fridge");
    -hunger(_);
    +hunger(100).

// Piano: Dormire nel proprio letto
+!satisfy_sleep : true <-
    interact_object("bed_bob");
    -energy(_);
    +energy(100).

// Piano: Doccia
+!satisfy_hygiene : true <-
    interact_object("shower");
    -hygiene(_);
    +hygiene(100).

// Piano: Attività di idle
+!idle_activity : true <-
    interact_object("computer").

// Override comandi del giocatore
+!player_command(Action, Target) : true <-
    execute_player_task(Action, Target).
