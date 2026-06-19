/**
 * @file Type.hpp
 * @brief Enum dei tipi di dati supportati da un Term in AgentSpeak.
 */

#ifndef BDI_TYPE_HPP
#define BDI_TYPE_HPP

namespace bdi {

/**
 * @enum Type
 * @brief Tipi di dati supportati da un `Term` in AgentSpeak:
 * @li STRING: Costanti stringa (es: `"hello"`)
 * @li NUMBER: Valori numerici (es: `42.0`, `3.14`)
 * @li VARIABLE: Variabili non ancora assegnate (es: `X`, `Y`)
 * @li LIST: Liste Prolog-style complete (es: `[1, 2, 3]`)
 * @li LIST_CONS: Coppie `Cons` per liste Prolog (es: `[Head|Tail]`)
 * @li COMPOUND: Funtori/Predicati strutturati (es: `temperature(room, 22.5)`)
 */
enum Type { STRING, NUMBER, VARIABLE, LIST, LIST_CONS, COMPOUND };

} // namespace bdi

#endif // BDI_TYPE_HPP
