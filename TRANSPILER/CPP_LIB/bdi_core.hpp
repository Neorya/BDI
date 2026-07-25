/**
 * @file bdi_core.hpp
 * @brief Header principale della libreria C++ BDI Agent Core.
 * 
 * @mainpage BDI Agent Core & Godot GDExtension Framework
 * 
 * @section intro_sec Introduzione
 * Questo framework fornisce un'implementazione ad alte prestazioni, leggera e modulare di un motore di ragionamento
 * **BDI (Belief-Desire-Intention)** in C++17, ottimizzato per l'integrazione nativa nei Game Engine real-time (es. Godot Engine tramite GDExtension).
 * 
 * @section architecture_sec Architettura delle Classi e Diagramma UML
 * Di seguito viene illustrata la struttura generale delle classi principali del core C++ e del binding GDExtension per Godot:
 * 
 * @dot
 * digraph ArchitectureDiagram {
 *     fontname="Helvetica";
 *     fontsize="10";
 *     node [fontname="Helvetica", fontsize="10", shape=record, style=filled, fillcolor="#f8f9fa", color="#343a40"];
 *     edge [fontname="Helvetica", fontsize="9", color="#495057"];
 *     rankdir=LR;
 * 
 *     subgraph cluster_godot {
 *         label = "Godot Engine Binding (GDExtension)";
 *         style = dashed;
 *         color = "#007bff";
 *         
 *         BDIAgentNative [label="{godot::BDIAgentNative | + agent_name : String\l+ cycles_per_frame : int\l+ active : bool\l|+ _process(delta)\l+ add_belief()\l+ remove_belief()\l+ post_event()}", fillcolor="#e7f5ff"];
 *         BDIActionHandle [label="{godot::BDIActionHandle | - resolved : bool\l|+ complete()\l+ fail()}", fillcolor="#e7f5ff"];
 *     }
 * 
 *     subgraph cluster_bdi_core {
 *         label = "BDI Agent Core Framework (C++)";
 *         style = dashed;
 *         color = "#28a745";
 * 
 *         Agent [label="{bdi::Agent | - name : string\l- intentions : list\<Intention\>\l- event_queue : queue\<Event\>\l- plan_registry : vector\<Plan*\>\l|+ step()\l+ post_event()\l+ registerPlan()}", fillcolor="#d4edda"];
 *         BeliefBase [label="{bdi::BeliefBase | - beliefs : unordered_map\l|+ add()\l+ remove()\l+ check()}", fillcolor="#d4edda"];
 *         ResolutionEngine [label="{bdi::ResolutionEngine | - clauses : vector\<Clause\>\l|+ solve()\l+ add_clause()}", fillcolor="#d4edda"];
 *         Intention [label="{bdi::Intention | - stack : vector\<PlanFrame\>\l- is_waiting_action : bool\l|+ execute_step()\l+ set_action_completed()}", fillcolor="#d4edda"];
 *         Plan [label="{bdi::Plan | + trigger : Literal\l+ context : LogicalExpr\l|+ body_step(frame)\l+ check_context()}", fillcolor="#d4edda"];
 *         Event [label="{bdi::Event | + type : TriggerType\l+ literal : Literal\l}", fillcolor="#d4edda"];
 *         Term [label="{bdi::Term | + type : Type\l+ value : variant\l|+ is_var()\l+ to_string()}", fillcolor="#fff3cd"];
 *         Literal [label="{bdi::Literal | + functor : string\l+ args : vector\<Term\>\l|+ to_string()}", fillcolor="#fff3cd"];
 *     }
 * 
 *     BDIAgentNative -> Agent [label="holds", arrowhead="vee"];
 *     BDIActionHandle -> Intention [label="controls", arrowhead="vee"];
 *     Agent -> BeliefBase [label="owns", arrowhead="diamond"];
 *     Agent -> ResolutionEngine [label="owns", arrowhead="diamond"];
 *     Agent -> Intention [label="manages", arrowhead="vee"];
 *     Agent -> Event [label="queues", arrowhead="vee"];
 *     Agent -> Plan [label="registers", arrowhead="vee"];
 *     Intention -> Plan [label="executes", arrowhead="vee"];
 *     BeliefBase -> Literal [label="contains", arrowhead="vee"];
 *     Literal -> Term [label="has args", arrowhead="vee"];
 * }
 * @enddot
 * 
 * @section features_sec Caratteristiche Principali
 * - **Unificazione & Risoluzione SLD**: Motore logico basato su algoritmo Union-Find.
 * - **Belief Base Indicizzata**: Memorizzazione e ricupero rapido delle credenze.
 * - **Ciclo BDI Reattivo**: Gestione di intenzioni concorrenti e azioni ambientali asincrone.
 * - **Integrazione GDExtension**: Esposizione nativa degli agenti come nodi Godot 4.
 */

#ifndef BDI_CORE_HPP
#define BDI_CORE_HPP

#include "types/Types.hpp"
#include "stdlib/Stdlib.hpp"
#include "resolution/Resolution.hpp"
#include "agent/AgentContext.hpp"
#include "agent/BeliefBase.hpp"
#include "agent/Plan.hpp"
#include "agent/Agent.hpp"
#include "agent/Event.hpp"
#include "agent/Intention.hpp"

#endif
