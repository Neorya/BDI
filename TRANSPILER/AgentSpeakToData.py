from lark import Transformer

"""
@class AgentSpeakToData
@brief Converte l'albero sintattico (AST) generato da Lark in dizionari Python tipizzati.
Come funzione, per ogni volta che leggo nel testo funzione_x allora verrà chiamato il metodo funzione_x
Ad esmpio, se trovo, una regola chiamata literal allora verrà chiamato il metodo literal con 
gli elementi catturati dalla regola e return quello che viene ritornato dal metodo literal
"""

class AgentSpeakToData(Transformer):
    """
    @class AgentSpeakToData
    @brief Converte l'albero sintattico (AST) generato da Lark in dizionari Python tipizzati.
    
    Questa classe estende `lark.Transformer` e viene usata per processare i nodi
    del parse tree e trasformarli in una struttura dati più semplice.
    """
   
    def __init__(self):
        super().__init__()
        self.anon_counter = 0

    """
     @brief Estrae l'initial goal da un initial goal.
     @param m list Gli elementi/token catturati dal nodo del parser.
     @return dict Un dizionario che rappresenta l'initial goal.
     """
    def initial_goal(self, m):
        return {"type": "initial_goal", "trigger_type": str(m[0]), "literal": m[1]}

    """
     @brief Trasforma un nodo functor nel suo valore stringa.
     @param m Gli elementi del nodo.
     @return Il nome del funtore come stringa.
     """
    def functor(self, m):       return str(m[0])
    
    """
     @brief Trasforma un nodo variabile in un dizionario tipizzato.
     @param m Gli elementi del nodo.
     @return Un dizionario che rappresenta una variabile.
     """
    def var(self, m):
        name = str(m[0])
        if name == "_":
            self.anon_counter += 1
            name = f"__anon_{self.anon_counter}"
        return {"type": "variable", "name": name}
    
    """
    @brief Trasforma una costante stringa rimuovendo le virgolette.
    @param m Gli elementi del nodo.
    @return Un dizionario che rappresenta la stringa.
    """
    def string_const(self, m):  return {"type": "string", "value": str(m[0]).strip('"')}
    
    """
    @brief Trasforma un nodo numero in un valore float.
    @param m Gli elementi del nodo.
    @return Un dizionario che rappresenta il numero.
    """
    def num_const(self, m):     return {"type": "number", "value": float(m[0])}

    """
    @brief Colleziona le annotazioni associate a un letterale.
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return list Una lista contenente le annotazioni estratte.
    """
    def annotations(self, m):
        return list(m)

    """
    @brief Estrae il funtore, gli argomenti e le annotazioni da un letterale.
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return dict Un dizionario che rappresenta il letterale.
    """
    def literal(self, m):
        ## Per le regole della grammatica un literal è diviso nei seguenti elementi: 
        ## - funtore
        ## - argomenti
        ## - annotazioni
        functor, args, annots = m[0], [], []
        
        ## Scorre gli elementi del nodo del parser e assegna 
        ## il funtore, gli argomenti e le annotazioni
        for item in m[1:]:
            if isinstance(item, list):
                annots = item
            elif isinstance(item, dict):
                args.append(item)
            elif item is not None:
                args.append({"type": "literal", "functor": str(item), "args": [], "annotations": []})
        return {"type": "literal", "functor": functor, "args": args, "annotations": annots}

    """
    @brief Estrae il trigger da un trigger.
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return dict Un dizionario che rappresenta il trigger.
    """
    def trigger(self, m):
        return {"type": "trigger", "trigger_type": str(m[0]), "literal": m[1]}
        
    """
    @brief Estrae il belief check da un belief check.
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return dict Un dizionario che rappresenta il belief check.
    """
    def belief_check(self, m):
        return {"type": "belief_check", "literal": m[0]}

    """
    @brief Trasforma i letterali usati come condizioni booleane in controlli espliciti sulle credenze (`belief_check`).
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return dict Un dizionario che rappresenta il letterale.
    """
    def logical_or(self, m):   return {"type": "logical_or",   "left": m[0], "right": m[1]}

    """
    @brief Trasforma i letterali usati come condizioni booleane in controlli espliciti sulle credenze (`belief_check`).
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return dict Un dizionario che rappresenta il letterale.
    """
    def logical_and(self, m):  return {"type": "logical_and",  "left": m[0], "right": m[1]}
    
    """
    @brief Trasforma i letterali usati come condizioni booleane in controlli espliciti sulle credenze (`belief_check`).
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return dict Un dizionario che rappresenta il letterale.
    """
    def logical_not(self, m):  return {"type": "logical_not",  "expr": m[0]}
    
    """
    @brief Trasforma una comparazione in un dizionario tipizzato.
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return dict Un dizionario che rappresenta la comparazione.
    """
    def comparison(self, m):   return {"type": "comparison",   "left": m[0], "op": str(m[1]), "right": m[2]}
    
    """
    @brief Estrae il context da un context.
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return dict Un dizionario che rappresenta il context.
    """
    def context(self, m):      return m[0]
    
    """
    @brief Estrae il true da un true.
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return dict Un dizionario che rappresenta il true.
    """
    def true_context(self, m): return {"type": "true"}

    """
    @brief Estrae un belief.
    @param m list Gli elementi/token catturati dal nodo del parser.
    @return dict Un dizionario che rappresenta un belief.
    """
    def belief(self, m):
        literal = m[0]
        ctx = m[1] if len(m) > 1 else None
        return {"type": "belief", "functor": literal["functor"],
                "args": literal["args"], "annotations": literal["annotations"],
                "context": ctx}

    def achievement_goal(self, m):
        return {"type": "achievement_goal", "functor": m[0], "args": [x for x in m[1:] if x is not None]}

    def parallel_goal(self, m):
        return {"type": "parallel_goal", "functor": m[0], "args": [x for x in m[1:] if x is not None]}

    def test_goal(self, m):
        return {"type": "test_goal", "functor": m[0], "args": [x for x in m[1:] if x is not None]}

    def mental_update(self, m):
        return {"type": "mental_update", "op": str(m[0]), "functor": m[1], "args": [x for x in m[2:] if x is not None]}

    def internal_action(self, m):
        return {"type": "internal_action", "functor": m[0], "args": [x for x in m[1:] if x is not None]}

    def external_action(self, m):
        return {"type": "external_action", "functor": m[0], "args": [x for x in m[1:] if x is not None]}

    def list_contents(self, m):
        return list(m)

    def list_expr(self, m):
        contents = m[0] if m else []
        if contents is None:
            contents = []
        elif not isinstance(contents, list):
            contents = [contents]
        return {"type": "list", "elements": contents}

    def list_head_tail(self, m):
        return {"type": "list_head_tail", "head": m[0], "tail": m[1]}

    def arith_add(self, m): return {"type": "arith_add", "left": m[0], "right": m[1]}
    def arith_sub(self, m): return {"type": "arith_sub", "left": m[0], "right": m[1]}
    def arith_mul(self, m): return {"type": "arith_mul", "left": m[0], "right": m[1]}
    def arith_div(self, m): return {"type": "arith_div", "left": m[0], "right": m[1]}
    def arith_neg(self, m): return {"type": "arith_neg", "operand": m[0]}

    def body(self, m):   return list(m)
    def plan(self, m):   return {"type": "plan", "trigger": m[0], "context": m[1], "body": m[2]}
    def source(self, m): return m