"""
@file test_transpiler_suite.py
@brief Suite estesa di test unitari Python per la validazione del transpiler AgentSpeak -> C++.
"""

import unittest
import os
import sys
import shutil
from lark import Lark

# Aggiunge la cartella TRANSPILER al path di importazione
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from Transpiler import normalize_logic_expr, link_logic_nodes, compile_mas, ensure_source_annotation
from Grammar import agentspeak_grammar
from AgentSpeakToData import AgentSpeakToData

class TestTranspilerSuite(unittest.TestCase):
    """
    @class TestTranspilerSuite
    @brief Test case approfondito per verficare parsing, AST, espressioni logiche e generazione C++.
    """

    def setUp(self):
        self.parser = Lark(agentspeak_grammar, parser="lalr")
        self.transformer = AgentSpeakToData()
        self.test_dir = os.path.join(os.path.dirname(__file__), "tmp_output")
        os.makedirs(self.test_dir, exist_ok=True)

    def tearDown(self):
        if os.path.exists(self.test_dir):
            shutil.rmtree(self.test_dir)

    def test_belief_and_annotations_parsing(self):
        """Verifica il parsing di credenze con argomenti multipli e annotazioni."""
        code = 'valore("temperatura", 25.5)[source(sensore1), priority(high)].'
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        
        self.assertEqual(len(ast), 1)
        self.assertEqual(ast[0]["type"], "belief")
        self.assertEqual(ast[0]["functor"], "valore")
        self.assertEqual(len(ast[0]["args"]), 2)
        self.assertEqual(ast[0]["args"][0]["value"], "temperatura")
        self.assertEqual(ast[0]["args"][1]["value"], 25.5)
        self.assertEqual(len(ast[0]["annotations"]), 2)
        self.assertEqual(ast[0]["annotations"][0]["functor"], "source")

    def test_prolog_rule_parsing(self):
        """Verifica il parsing di regole logiche deduttive (head :- body)."""
        code = 'nonno(X, Y) :- padre(X, Z) & padre(Z, Y).'
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        
        self.assertEqual(len(ast), 1)
        self.assertEqual(ast[0]["type"], "belief")
        self.assertEqual(ast[0]["functor"], "nonno")
        self.assertIsNotNone(ast[0].get("context"))
        self.assertEqual(ast[0]["context"]["type"], "logical_and")

    def test_complex_logic_expressions(self):
        """Verifica la normalizzazione di contesti complessi con AND, OR, NOT e comparazioni."""
        code = '+!test : (a(X) | b(Y)) & not c(Z) & X > 10 <- .print(X).'
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        
        plan = ast[0]
        self.assertEqual(plan["type"], "plan")
        ctx = normalize_logic_expr(plan["context"])
        link_logic_nodes(ctx)
        self.assertIn(ctx["type"], ["logical_and", "logical_or"])

    def test_internal_actions_and_stdlib_parsing(self):
        """Verifica il parsing delle chiamate a libreria standard ed azioni esterne."""
        code = '''
        +!run : true <-
            .print("Avvio", 123);
            .send(receiver, tell, msg("ciao"));
            .broadcast(achieve, task);
            .findall(X, item(X), List);
            .count(item(_), Count);
            .length(List, Len);
            .sort(List, Sorted);
            -belief(1);
            +belief(2);
            do_external_action("param1", 42).
        '''
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        
        body = ast[0]["body"]
        self.assertTrue(len(body) >= 9)
        self.assertEqual(body[0]["functor"], "print")
        self.assertEqual(body[1]["functor"], "send")
        self.assertEqual(body[2]["functor"], "broadcast")
        self.assertEqual(body[3]["functor"], "findall")
        self.assertEqual(body[4]["functor"], "count")

    def test_list_head_tail_parsing(self):
        """Verifica la sintassi delle liste con testa e coda [H|T]."""
        code = '+!process_list([H|T]) : true <- .print(H); !process_list(T).'
        tree = self.parser.parse(code)
        ast = self.transformer.transform(tree)
        
        trigger_args = ast[0]["trigger"]["literal"]["args"]
        self.assertEqual(len(trigger_args), 1)
        self.assertEqual(trigger_args[0]["type"], "list")
        ht = trigger_args[0]["elements"][0]
        self.assertEqual(ht["type"], "list_head_tail")
        self.assertEqual(ht["head"]["name"], "H")
        self.assertEqual(ht["tail"]["name"], "T")

    def test_full_compilation_standalone(self):
        """Verifica che la funzione compile_mas generi correttamente main.cpp e generated_agent_plans.cpp."""
        mock_asl = os.path.join(self.test_dir, "test_agent.asl")
        with open(mock_asl, "w") as f:
            f.write('fact(1).\n+!start : fact(X) <- .print("Fatto:", X).\n')
            
        compile_mas([mock_asl], output_dir=self.test_dir, mode="standalone")
        
        self.assertTrue(os.path.exists(os.path.join(self.test_dir, "main.cpp")))
        self.assertTrue(os.path.exists(os.path.join(self.test_dir, "generated_agent_plans.cpp")))

    def test_implicit_epistemic_source_annotations(self):
        """
        Verifica che credenze iniziali prive di annotazione [source(...)]
        ricevano implicitamente l'annotazione epistemica [source(self)] in conformità a Jason.
        """
        # 1. Credenza semplice senza argomenti
        item_simple = {"type": "belief", "functor": "fatto_base", "args": [], "annotations": []}
        ensure_source_annotation(item_simple)
        self.assertEqual(len(item_simple["annotations"]), 1)
        self.assertEqual(item_simple["annotations"][0]["functor"], "source")
        self.assertEqual(item_simple["annotations"][0]["args"][0]["value"], "self")

        # 2. Credenza con argomenti
        item_with_args = {
            "type": "belief",
            "functor": "posizione",
            "args": [{"type": "string", "value": "sala"}],
            "annotations": []
        }
        ensure_source_annotation(item_with_args)
        self.assertEqual(len(item_with_args["annotations"]), 1)
        self.assertEqual(item_with_args["annotations"][0]["functor"], "source")
        self.assertEqual(item_with_args["annotations"][0]["args"][0]["value"], "self")

    def test_explicit_source_annotation_preserved(self):
        """
        Verifica che un'annotazione esplicita come [source(percept)] o [source(agente1)]
        venga rigorosamente preservata e non sovrascritta con source(self).
        """
        item_percept = {
            "type": "belief",
            "functor": "temperatura",
            "args": [{"type": "number", "value": 24.5}],
            "annotations": [
                {
                    "type": "literal",
                    "functor": "source",
                    "args": [{"type": "string", "value": "percept"}]
                }
            ]
        }
        ensure_source_annotation(item_percept)
        self.assertEqual(len(item_percept["annotations"]), 1)
        self.assertEqual(item_percept["annotations"][0]["args"][0]["value"], "percept")

    def test_horn_rule_implicit_source_annotation(self):
        """
        Verifica che la testa di una regola logica di Horn (regola :- premesse)
        riceva l'annotazione implicita [source(self)].
        """
        rule_item = {
            "type": "belief",
            "functor": "pronto",
            "args": [{"type": "variable", "name": "X"}],
            "annotations": [],
            "context": {"type": "belief_check", "functor": "connesso", "args": []}
        }
        ensure_source_annotation(rule_item)
        self.assertEqual(len(rule_item["annotations"]), 1)
        self.assertEqual(rule_item["annotations"][0]["functor"], "source")
        self.assertEqual(rule_item["annotations"][0]["args"][0]["value"], "self")

    def test_full_compilation_with_epistemic_sources(self):
        """
        Verifica che il transpiler end-to-end generi codice C++ per le credenze iniziali
        includendo il costruttore del letterale con il termine bdi::Literal("source", { bdi::Term("self") }).
        """
        mock_asl = os.path.join(self.test_dir, "epistemic_agent.asl")
        with open(mock_asl, "w") as f:
            f.write('fatto_implicito(42).\n+!start : fatto_implicito(X)[source(self)] <- .print(X).\n')
            
        compile_mas([mock_asl], output_dir=self.test_dir, mode="standalone")
        
        target_file = os.path.join(self.test_dir, "main.cpp")
        self.assertTrue(os.path.exists(target_file))
        with open(target_file, "r") as f:
            content = f.read()
        self.assertIn('"source"', content)
        self.assertIn('"self"', content)


if __name__ == "__main__":
    unittest.main()
