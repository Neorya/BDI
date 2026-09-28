/**
 * @file Type.hpp
 * @brief Enumeration of data types supported by a Term in AgentSpeak.
 */

#ifndef BDI_TYPE_HPP
#define BDI_TYPE_HPP

namespace bdi {

/**
 * @enum Type
 * @brief Data types supported by a `Term` in AgentSpeak:
 * @li STRING: String constants (e.g. `"hello"`)
 * @li NUMBER: Numerical values (e.g. `42.0`, `3.14`)
 * @li VARIABLE: Unbound or bound variables (e.g. `X`, `Y`)
 * @li LIST: Complete Prolog-style lists (e.g. `[1, 2, 3]`)
 * @li LIST_CONS: `Cons` pairs for Prolog lists (e.g. `[Head|Tail]`)
 * @li COMPOUND: Structured predicates/functors (e.g. `temperature(room, 22.5)`)
 */
enum Type { STRING, NUMBER, VARIABLE, LIST, LIST_CONS, COMPOUND };

} 

#endif 
