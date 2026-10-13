"""
@file cpp_template.py
@brief Jinja2 templates for generating C++ plans and main.cpp.
"""

import os

_DIR = os.path.dirname(os.path.abspath(__file__))

with open(os.path.join(_DIR, "templates", "Plan_template.j2"), "r") as f:
    cpp_plan_template_logic = f.read()

with open(os.path.join(_DIR, "templates", "Main_template.j2"), "r") as f:
    cpp_main_template = f.read()

with open(os.path.join(_DIR, "templates", "GDAgent_template.j2"), "r") as f:
    gd_agent_template = f.read()

with open(os.path.join(_DIR, "templates", "GDRegister_template.j2"), "r") as f:
    gd_register_template = f.read()
