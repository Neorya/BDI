"""
@file Transpiler.py
@brief Transpilation pipeline from AgentSpeak (.asl) sources to native C++ code for Godot and Standalone.

This script represents the core of the Python transpiler. It uses the Lark library to parse 
the AgentSpeak grammar, transform the .asl source code into an Abstract Syntax Tree (AST), 
and finally generate the corresponding C++ code using Jinja2 templates.
"""

import os
import sys

# Ensure the current transpiler directory is included in sys.path to import dependencies
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from jinja2 import Template
from lark import Lark, Transformer

from Cpp_template import cpp_main_template, cpp_plan_template_logic, gd_agent_template, gd_register_template
from Grammar import agentspeak_grammar
from AgentSpeakToData import AgentSpeakToData


def normalize_logic_expr(expr):
    """
    @brief Converts literals used as boolean conditions into explicit belief checks (`belief_check`).
    
    Traverses the logical expression tree and transforms each literal into a node of type 
    belief_check, recursively handling conjunctions (AND), disjunctions (OR), and negations (NOT).
    @param expr The logical expression to normalize.
    @return The normalized logical expression.
    """
    # If the expression is not a dictionary (e.g. primitive boolean), return it as is
    if not isinstance(expr, dict):
        return expr

    t = expr.get("type")
    
    # If the node is a literal, convert it into an explicit belief check (belief_check)
    if t == "literal":
        return {"type": "belief_check", **{k: v for k, v in expr.items() if k != "type"}}
        
    # If the node is a logical AND or OR operator, recursively normalize the left and right branches
    if t in ("logical_and", "logical_or"):
        expr["left"]  = normalize_logic_expr(expr["left"])
        expr["right"] = normalize_logic_expr(expr["right"])
    elif t == "logical_not":
        # If it is a logical negation, normalize the nested sub-expression
        expr["expr"] = normalize_logic_expr(expr["expr"])
    return expr


def link_logic_nodes(expr, parent_and=None):
    """
    @brief Adds a reference to the parent node to properly handle backtracking.
    
    Recursively links nodes in the logical expression tree, saving a reference 
    to the parent AND node to enable correct execution of C++ context evaluation.
    @param expr The current logical expression.
    @param parent_and Reference to the parent `logical_and` node, if present.
    """
    # If the expression is not a dictionary, terminate traversal
    if not isinstance(expr, dict):
        return

    # Store reference to the parent AND node
    expr["_parent_and"] = parent_and

    # If the current node is an AND, link left and right children
    if expr["type"] == "logical_and":
        link_logic_nodes(expr["left"],  expr)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_or":
        # If it is an OR, pass the parent AND to both branches
        link_logic_nodes(expr["left"],  parent_and)
        link_logic_nodes(expr["right"], parent_and)
    elif expr["type"] == "logical_not":
        # For logical negation, isolate the sub-node context
        link_logic_nodes(expr["expr"], None)


def ensure_source_annotation(target, default_source="self"):
    """
    @brief Ensures that a belief or list of annotations contains an epistemic [source(...)] annotation.
    If no source annotation is present, implicitly adds [source(default_source)] (default: 'self').
    Supports passing either a belief AST dictionary or an annotations list.
    """
    if isinstance(target, dict):
        annotations = target.get("annotations", [])
        for ann in annotations:
            if isinstance(ann, dict) and ann.get("functor") == "source":
                return annotations
        new_ann = {
            "type": "literal",
            "functor": "source",
            "args": [{"type": "string", "value": default_source}],
            "annotations": []
        }
        target["annotations"] = list(annotations) + [new_ann]
        return target["annotations"]
    elif isinstance(target, list):
        for ann in target:
            if isinstance(ann, dict) and ann.get("functor") == "source":
                return target
        new_ann = {
            "type": "literal",
            "functor": "source",
            "args": [{"type": "string", "value": default_source}],
            "annotations": []
        }
        return list(target) + [new_ann]
    return target


def compile_mas(file_paths, output_dir="generated_cpp_file", mode="standalone"):
    """
    @brief Compiles AgentSpeak (.asl) source files into native C++ implementations.
    
    Parses .asl files using Lark, extracts facts, rules, and plans for each agent, 
    normalizes logical contexts, and renders C++ sources and headers for Godot or Standalone.
    @param file_paths List of `.asl` file paths to compile.
    @param output_dir Destination directory for generated C++ files (default: "generated_cpp_file").
    @param mode Output mode ("standalone" or "godot").
    """
    # Initialize Lark LALR parser with the AgentSpeak grammar and the C++ transformer
    parser      = Lark(agentspeak_grammar, parser="lalr")
    transformer = AgentSpeakToData()
    agents      = []

    # Iterate through all .asl file paths passed as arguments
    for path in file_paths:

        # Check that the .asl file exists on disk
        if not os.path.exists(path):
            print(f"[ERROR] File not found: {path}")
            continue

        # Extract agent name by stripping file extension
        agent_name = os.path.splitext(os.path.basename(path))[0]
        with open(path, "r", encoding="utf-8") as f:
            asl_code = f.read()

        # Parse and transform syntax tree to produce agent data AST
        extracted = transformer.transform(parser.parse(asl_code))

        # Normalize logical expressions in contexts of all extracted plans
        for node in extracted:
            if node["type"] == "plan" and node["context"]["type"] != "true":
                node["context"] = normalize_logic_expr(node["context"])
                link_logic_nodes(node["context"])

        # Internal helper to flatten Horn rule bodies
        def flatten_rule_body(body_node):
            if not isinstance(body_node, dict): return []
            if body_node.get("type") == "logical_and":
                return flatten_rule_body(body_node["left"]) + flatten_rule_body(body_node["right"])
            elif body_node.get("type") == "belief_check":
                lit = body_node.get("literal", body_node)
                return [{"type": "literal", "functor": lit.get("functor", ""), "args": lit.get("args", []), "annotations": lit.get("annotations", [])}]
            elif body_node.get("type") == "literal":
                return [body_node]
            elif body_node.get("type") == "logical_not":
                inner = body_node["expr"]
                if inner.get("type") == "belief_check":
                    inner = inner.get("literal", inner)
                inner_lit = {"type": "literal", "functor": inner.get("functor", ""), "args": inner.get("args", []), "annotations": inner.get("annotations", [])}
                return [{"type": "literal", "functor": "~not~", "args": [inner_lit], "annotations": []}]
            return []

        rules = []
        beliefs = []
        
        # Separate simple facts from Horn rules with conditions in context
        for d in extracted:
            if d["type"] == "belief":
                annots = ensure_source_annotation(d.get("annotations", []))
                d["annotations"] = annots
                if d.get("context") is not None:
                    # If it has a context, it is a Horn rule
                    head = {
                        "functor": d["functor"],
                        "args": d["args"],
                        "annotations": annots
                    }
                    flat_body = flatten_rule_body(d["context"])
                    rules.append({"head": head, "body": flat_body})
                else:
                    # Otherwise it is a simple fact (initial belief)
                    beliefs.append(d)

        # Save processed agent and its plans, beliefs, and rules
        agents.append({
            "name":    agent_name,
            "plans":   [d for d in extracted if d["type"] == "plan"],
            "beliefs": beliefs,
            "rules":   rules,
        })

    # Create output directory if it does not already exist
    os.makedirs(output_dir, exist_ok=True)

    # Initialize Jinja2 template for C++ plan logic
    plan_tpl = Template(cpp_plan_template_logic)

    # Generate generated_agent_plans.cpp containing compiled plan functions
    with open(os.path.join(output_dir, "generated_agent_plans.cpp"), "w", encoding="utf-8") as f:
        if mode == "godot":
            f.write('#include <iostream>\n#include "../../TRANSPILER/CPP_LIB/bdi_core.hpp"\n\n')
        else:
            f.write('#include <iostream>\n#include "../CPP_LIB/bdi_core.hpp"\n\n')
        for agent in agents:
            for i, plan in enumerate(agent["plans"]):
                f.write(plan_tpl.render(plan_id=f"{agent['name']}_{i}", data=plan))
                f.write("\n\n")

    # Generate headers for Godot integration or standalone main.cpp
    if mode == "godot":
        with open(os.path.join(output_dir, "generated_agent_setup.hpp"), "w", encoding="utf-8") as f:
            f.write(Template(gd_agent_template).render(agents=agents))
        with open(os.path.join(output_dir, "generated_bdi_register.hpp"), "w", encoding="utf-8") as f:
            f.write(Template(gd_register_template).render(agents=agents))
    else:
        with open(os.path.join(output_dir, "main.cpp"), "w", encoding="utf-8") as f:
            f.write(Template(cpp_main_template).render(agents=agents))

    print(f"[TRANSPILER] Generation completed in '{output_dir}' ({len(agents)} agents, mode={mode}).")


if __name__ == "__main__":
    # Command-line argument handling when running script directly
    if len(sys.argv) < 2:
        print("Usage: python3 Transpiler.py [--godot] <file1.asl> [file2.asl ...]")
    else:
        args = sys.argv[1:]
        mode = "standalone"
        output_dir = "generated_cpp_file"
        
        # If --godot flag is passed, set output mode and target folder for Godot plugin
        if "--godot" in args:
            mode = "godot"
            args.remove("--godot")
            addon_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
            target_gen = os.path.join(addon_dir, "generated")
            if os.path.exists(addon_dir) and (os.path.basename(addon_dir) == "bdi_agent" or os.path.exists(target_gen)):
                output_dir = target_gen
            else:
                output_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "godot_bdi_plugin", "generated")
        
        # Run compilation on provided AgentSpeak files
        compile_mas(args, output_dir=output_dir, mode=mode)
