// Autonomous BDI Crewmate — "Among BDI" (VEsNA-ProC++ -> LuaJIT FFI)
// Features: Vision Witnesses, Alibi Trust (refusing FIPA accusations!),
//           Buddy System (grouping up when suspicious), and Emergency Quorum!
role(crewmate).

+!start : true <-
    say("Patrolling solo...");
    patrol_next.

// Saw the player doing a legit/fake task -> builds ALIBI trust!
+!see_alibi : not suspect(player) <-
    +alibi(player);
    say("Saw you working — I trust you!");
    mark_alibi.

// Witnessed the player sabotaging -> breaks any alibi and runs to warn peers!
+!witness_sabotage(Room) : not emergency_called <-
    -alibi(player);
    +suspect(player);
    say("WAIT! Sabotage! Warning the crew!");
    seek_peer_to_report(Room).

// Reached a peer -> share suspicion via real FIPA-KQML, then buddy up!
+!report_to_peer(Peer) : suspect(player) & not emergency_called <-
    say("Told crewmate via FIPA! Staying together!");
    .send(Peer, tell, suspect(player));
    buddy_up.

// Received FIPA-KQML accusation, BUT this crewmate has an ALIBI for the player!
+suspect(player) : alibi(player) & not emergency_called <-
    -suspect(player);
    say("No way! Player has an alibi with me!").

// Received FIPA-KQML accusation (no alibi) -> becomes suspicious & buddies up!
+suspect(player) : not alibi(player) & not emergency_called <-
    say("Player is SUS! Staying with the group!");
    mark_suspicious;
    buddy_up.

// Quorum of 3 crewmates reached -> call Emergency Meeting!
+!call_meeting : not emergency_called <-
    +emergency_called;
    say("EMERGENCY MEETING! Eject the impostor!");
    trigger_meeting.

// Player distracted witness before they reported!
+!distract_witness : true <-
    -suspect(player);
    say("Oh... must have been a glitch.");
    patrol_next.
