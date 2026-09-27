"""
@file grammar.py
@brief AgentSpeak EBNF grammar for the Lark parser.
"""

import os

_DIR = os.path.dirname(os.path.abspath(__file__))
_GRAMMAR_FILE = os.path.join(_DIR, "Grammar.lark")

with open(_GRAMMAR_FILE, "r") as f:
    agentspeak_grammar = f.read()
