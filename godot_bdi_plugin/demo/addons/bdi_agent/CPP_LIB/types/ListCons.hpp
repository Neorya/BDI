/**
 * @file ListCons.hpp
 * @brief Struttura di supporto per coppie di celle Prolog [Head | Tail].
 */

#ifndef BDI_LIST_CONS_HPP
#define BDI_LIST_CONS_HPP

#include "Term.hpp"

namespace bdi {

/**
 * @struct ListCons
 * @brief Struttura di supporto per coppie di celle Prolog [Head | Tail].
 */
struct ListCons {
    /** 
     * @var head 
     * @brief La testa della lista (primo elemento)
    */
    Term head;

    /** 
     * @var tail 
     * @brief La coda della lista (resto della lista)
    */
    Term tail;

    ListCons(Term h, Term t);

    bool operator==(const ListCons& other) const;
};

} 

#endif 
