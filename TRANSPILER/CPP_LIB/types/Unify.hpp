/**
 * @file Unify.hpp
 * @brief Algoritmi di unificazione logica (MGU) per Term e Literal.
 */

#ifndef BDI_UNIFY_HPP
#define BDI_UNIFY_HPP

#include "types/Literal.hpp"
#include "types/TermImpl.hpp"
#include "types/UnionFind.hpp"

namespace bdi {

/**
 * @brief Risolve ricorsivamente i puntatori logici di un termine fino a trovare il valore reale o la variabile radice libera.
 */
inline Term find_root(Term t, Substitution& uf) {
    while (t.is_variable()) {
        if (!uf.has_var(t.get_name())) break;
        int id = uf.get_id(t.get_name());
        auto val = uf.get_bound_value(id);
        if (!val) break;
        t = *val;
    }
    return t;
}

bool unify(Term t1, Term t2, Substitution& uf);

inline bool unify_list_cons(const Term& pattern, const Term& other, Substitution& uf) {
    if (other.is_list()) {
        const auto& lst = other.get_list();
        if (lst.empty()) return false;
        if (!unify(pattern.list_head(), lst[0], uf)) return false;

        std::vector<Term> rest(lst.begin() + 1, lst.end());
        return unify(pattern.list_tail(), Term(rest), uf);
    }
    if (other.is_list_cons()) {
        return unify(pattern.list_head(), other.list_head(), uf) &&
               unify(pattern.list_tail(), other.list_tail(), uf);
    }
    return false;
}

/**
 * @brief Esegue l'unificazione logica standard (MGU) tra due termini, aggiornando le sostituzioni.
 */
inline bool unify(Term t1, Term t2, Substitution& uf) {
    t1 = find_root(t1, uf);
    t2 = find_root(t2, uf);

    if (t1 == t2) return true;

    if (t1.is_variable() && t2.is_variable()) {
        uf.unite(uf.get_or_create(t1.as_variable()), uf.get_or_create(t2.as_variable()));
        return true;
    }

    if (t1.is_variable()) {
        uf.bind(uf.get_or_create(t1.as_variable()), t2);
        return true;
    }

    if (t2.is_variable()) {
        uf.bind(uf.get_or_create(t2.as_variable()), t1);
        return true;
    }

    if (t1.is_list_cons() || t2.is_list_cons()) {
        Term pattern = t1.is_list_cons() ? t1 : t2;
        Term other   = t1.is_list_cons() ? t2 : t1;
        return unify_list_cons(pattern, other, uf);
    }

    if (t1.is_compound() && t2.is_compound()) {
        return t1.as_compound().unify_with(t2.as_compound(), uf);
    }

    return false;
}

inline bool Literal::unify_with(const Literal& other, Substitution& uf) const {
    if (functor != other.functor || args.size() != other.args.size() || annotations.size() != other.annotations.size()) return false;
    for (size_t i = 0; i < args.size(); ++i) {
        if (!unify(args[i], other.args[i], uf)) return false;
    }
    for (size_t i = 0; i < annotations.size(); ++i) {
        if (!unify(annotations[i], other.annotations[i], uf)) return false;
    }
    return true;
}

} // namespace bdi

#endif // BDI_UNIFY_HPP
