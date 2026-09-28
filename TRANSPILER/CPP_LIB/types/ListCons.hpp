/**
 * @file ListCons.hpp
 * @brief Helper structure for Prolog cell pairs [Head | Tail].
 */

#ifndef BDI_LIST_CONS_HPP
#define BDI_LIST_CONS_HPP

#include "Term.hpp"

namespace bdi {

/**
 * @struct ListCons
 * @brief Helper structure for Prolog-style cell pairs [Head | Tail].
 */
struct ListCons {
    /** 
     * @var head 
     * @brief The head of the list (first element)
     */
    Term head;

    /** 
     * @var tail 
     * @brief The tail of the list (remaining elements)
     */
    Term tail;

    ListCons(Term h, Term t);

    bool operator==(const ListCons& other) const;
};

} 

#endif 
