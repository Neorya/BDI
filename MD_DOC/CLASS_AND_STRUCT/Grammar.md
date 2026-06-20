## Grammar 

AgentSpeak grammar used:


```
---- Ogni volta che si incontra un ? prima di una regola 
---- significa che la regola è facoltativa, non nel senso,
---- che può non esserci ma che nell'AST che viene creato 
---- dalla grammatica non ci sarà una radice di tipo start


---- Il punto interrogativo prima di start 
---- indica che start è facoltativo e che 
---- appena inizia a leggere il file viene 
---- chiamato il metodo start del transformer 
?start: source

---- indica che source è composto da una sequenza di 
---- plan o belief che va da zero a infinito
source: (plan | belief)*

---- indica che una belief è composta da un literal 
---- seguito da un punto
belief: literal "."

---- Indica che un plan è composto da un trigger, 
---- seguito da due punti, un context, 
---- una freccia, un body e PLAN_END.
---- All'interno di questa grammatica ci sono 
---- due tipi di punti diversi con diversa priorità
---- Il primo, quello di seguito, PLAN_END, ha priorità 3
---- è viene utilizzato per capire se il piano termina oppure no.
---- Il secondo, quello di seguito, INTERNAL_DOT, ha priorità 4
---- è viene utilizzato per parsare una azione interna.
---- Il ragionamento base è che il parser una volta trovato 
---- il punto verifica subito se è un'azione interna, in quel 
---- caso verrà riconosciuta e parsata l'azione. 
---- Altrimenti viene considerata la fine di un piano.
PLAN_END.3: "."
plan: trigger ":" context _LARROW body PLAN_END

---- Si da la priorità più alta, 2 invece di 1, 
---- alla sequenza di "<" seguita da "-" 
---- Questo serve a farsì che Lark appena vede 
---- una < prova subito a vedere se il carattere 
---- successivo è un "-" e in tal caso lo accetta 
---- altrimenti lo scarta.
---- Fatto per evitare conflitii con l'operatore 
---- di comparazione < 
_LARROW.2: "<-"

---- Un trigger è composto da un tipo di trigger e un literal
---- Possono esistere vari tipi di trigger:
---- +! : achievement goal
---- -! : deletion of an achievement goal
---- +? : test goal
---- -? : deletion of a test goal
---- + : belief
---- - : deletion of a belief
trigger: TRIGGER_TYPE literal
TRIGGER_TYPE: "+!" | "-!" | "+?" | "-?" | "+" | "-"

---- Un literal è composto da un functor e 
---- zero o più argomenti
---- Gli argomenti sono separati da virgole e 
---- racchiusi tra parentesi tonde
---- I letterali possono avere anche delle annotazioni
---- che sono racchiuse tra parentesi quadre
literal: functor ["(" argument ("," argument)* ")"] [annotations]
annotations: "[" literal ("," literal)* "]"

---- Il functor è un identificatore che segue le regole di CNAME
---- CNAME: una sequenza di lettere, numeri e underscore
---- che inizia con una lettera o un underscore
functor: CNAME

---- Il context è un'espressione logica
---- che deve essere vera affinchè il piano venga eseguito
---- Può essere anche "true" nel qual caso il piano viene eseguito sempre
context: logical_expr
       | "true" -> true_context

---- logical_expr è un'espressione logica che può essere composta da 
---- zero o più logical_conjunction separati da "|"
---- logical_conjunction è un'espressione logica che può essere composta da 
---- zero o più logical_negation separati da "&"
---- logical_negation è un'espressione logica che può essere composta da 
---- zero o più logical_negation separate da "not"
---- primary_expr è un'espressione logica che può essere composta da 
---- zero o più primary_expr separate da 
?logical_expr: logical_conjunction
             | logical_expr "|" logical_conjunction -> logical_or

?logical_conjunction: logical_negation
                    | logical_conjunction "&" logical_negation -> logical_and

?logical_negation: "not" logical_negation -> logical_not
                 | primary_expr

?primary_expr: literal -> belief_check
             | comparison
             | "(" logical_expr ")"

comparison: context_term COMPARE_OP context_term
COMPARE_OP: ">=" | "<=" | "==" | "\\==" | "\\=" | ">" | "<"

?context_term: VARIABLE -> var
             | literal
             | list_expr
             | NUMBER -> num_const

---- Il body è composto da una sequenza di step 
---- separati da ";"
body: step (";" step)*

---- step fa riferimento ai vari 
---- tipi di azioni che possono essere eseguite 
---- all'interno del body di un plan
?step: parallel_goal
     | achievement_goal
     | test_goal
     | mental_update
     | internal_action
     | external_action

parallel_goal:    "!!" functor ["(" argument ("," argument)* ")"]
achievement_goal: "!"  functor ["(" argument ("," argument)* ")"]
test_goal:        "?"  functor ["(" argument ("," argument)* ")"]
mental_update:    MENTAL_OP functor ["(" argument ("," argument)* ")"]
MENTAL_OP: "+" | "-"

INTERNAL_DOT.4: "."
internal_action: INTERNAL_DOT functor ["(" argument ("," argument)* ")"]
external_action:      functor ["(" argument ("," argument)* ")"]

?argument: arith_expr

?arith_expr: arith_term
           | arith_expr "+" arith_term -> arith_add
           | arith_expr "-" arith_term -> arith_sub

?arith_term: arith_factor
           | arith_term "*" arith_factor -> arith_mul
           | arith_term "/" arith_factor -> arith_div

?arith_factor: "-" arith_factor -> arith_neg
             | arith_atom

?arith_atom: VARIABLE -> var
           | literal
           | list_expr
           | ESCAPED_STRING -> string_const
           | NUMBER -> num_const

list_expr: "[" [list_contents] "]"
?list_contents: argument ("," argument)*
              | argument "|" argument -> list_head_tail

VARIABLE.2: /[A-Z_][a-zA-Z0-9_]*/

---- Importiamo le varie librerie per 
---- il parsing di tipi di dato specifici
---- CNAME: una sequenza di lettere, numeri e underscore
---- che inizia con una lettera o un underscore
---- ESCAPED_STRING: una stringa racchiusa tra 
---- virgolette doppie
---- NUMBER: un numero
---- WS: uno spazio bianco
---- CPP_COMMENT: un commento C++
%import common.CNAME
%import common.ESCAPED_STRING
%import common.NUMBER
%import common.WS
%import common.CPP_COMMENT
%ignore WS
%ignore CPP_COMMENT
```