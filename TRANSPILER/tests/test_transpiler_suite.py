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

from Transpiler import normalize_logic_expr, link_logic_nodes, compile_mas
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

if __name__ == "__main__":
    unittest.main()
