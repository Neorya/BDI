/**
 * @file ListCons.hpp
 * @brief Struttura di supporto per coppie di celle Prolog [Head | Tail].
 */

#ifndef BDI_LIST_CONS_HPP
#define BDI_LIST_CONS_HPP

#include "types/Term.hpp"

namespace bdi {

/**
 * @struct ListCons
 * @brief Struttura di supporto per coppie di celle Prolog [Head | Tail].
 */
struct ListCons {
    Term head;
    Term tail;

    ListCons(Term h, Term t);

    bool operator==(const ListCons& other) const;
};

} // namespace bdi

#endif // BDI_LIST_CONS_HPP
