/**
 * @file Unify.hpp
 * @brief Algoritmi di unificazione logica (MGU) per Term e Literal.
 */

#ifndef BDI_UNIFY_HPP
#define BDI_UNIFY_HPP

#include "Literal.hpp"
#include "UnionFind.hpp"

namespace bdi {

/**
 * @brief Risolve ricorsivamente i puntatori logici di un termine fino a trovare il valore reale o la variabile radice libera.
 * @param t Puntatore al termine di cui trovare la radice
 * @param uf Riferimento alla Substitution che contiene i legami delle variabili
 * @return Puntatore alla radice del termine
 */
inline const Term* find_root_ptr(const Term* t, Substitution& uf) {
    // finche il termine è una variabile
    while (t->is_variable()) {
        // se la variabile non è associata, fermati
        if (!uf.has_var(t->get_name())) break;
        
        // ottieni l'id della variabile
        int id = uf.get_id(t->get_name());
        
        // recupera il termine associato alla variabile
        const auto& val = uf.get_bound_value(id);
        
        // se non c'è un valore associato, fermati
        if (!val) break;
        t = val.get();
    }
    return t;
}

/**
 * @brief Trova la radice libera di un termine passando 
       una copia del termine invece di un puntatore.
 * @param t Termine da analizzare
 * @param uf Riferimento alla Substitution
 * @return Termine radice
 */
inline Term find_root(Term t, Substitution& uf) {
    const Term* root = find_root_ptr(&t, uf);
    return *root;
}

bool unify(const Term& t1, const Term& t2, Substitution& uf);

/**
 * @brief Esegue l'unificazione tra una lista (o struttura equivalente) e un pattern che può essere una lista o una lista-cons.
 * @param pattern Pattern da unificare (potrebbe essere una lista o una lista-cons)
 * @param other Struttura da confrontare (deve essere una lista)
 * @param uf Riferimento alla Substitution
 * @return true se l'unificazione ha successo, false altrimenti
 */
inline bool unify_list_cons(const Term& pattern, const Term& other, Substitution& uf) {

    // Se other è una lista normale
    if (other.is_list()) {
        const auto& lst = other.get_list();
        
        // se la lista è vuota, l'unificazione fallisce
        if (lst.empty()) return false;
        
        // Unifica la testa della lista (Head) con il primo elemento
        if (!unify(pattern.list_head(), lst[0], uf)) return false;

        // Costruisce la coda come lista normale per l'unificazione ricorsiva
        std::vector<Term> rest(lst.begin() + 1, lst.end());
        return unify(pattern.list_tail(), Term(rest), uf);
    }

    // Se other è una lista-cons, cioè una 
    // lista costruita con la notazione [head | tail]
    if (other.is_list_cons()) {
        // unifica la testa e la coda delle due liste passate in input
        return unify(pattern.list_head(), other.list_head(), uf) &&
               unify(pattern.list_tail(), other.list_tail(), uf);
    }
    return false;
}

/**
 * @brief Esegue l'unificazione logica standard (MGU) tra due termini, aggiornando le sostituzioni.
 * @param t1 Primo termine da unificare
 * @param t2 Secondo termine da unificare
 * @param uf Riferimento alla Substitution
 * @return true se l'unificazione ha successo, false altrimenti
 */
inline bool unify(const Term& t1, const Term& t2, Substitution& uf) {
    // si prenodono i termini passati come parametro
    const Term* r1 = find_root_ptr(&t1, uf);
    const Term* r2 = find_root_ptr(&t2, uf);

    // se i due termini sono uguali si restituisce true
    if (*r1 == *r2) return true;

    // se i due termini sono variabili si uniscono
    if (r1->is_variable() && r2->is_variable()) {
        uf.unite(uf.get_or_create(r1->as_variable()), uf.get_or_create(r2->as_variable()));
        return true;
    }

    // Se r1 è una variabile e r2 no viene unito r1 a r2 
    // il termine r2 in questo caso non può essere una variabile 
    // altrimenti sarebbe stato unito con r1 poco prima 
    if (r1->is_variable()) {
        uf.bind(uf.get_or_create(r1->as_variable()), *r2);
        return true;
    }

    // Se r2 è una variabile allora collega 
    // r2 a r1
    if (r2->is_variable()) {
        uf.bind(uf.get_or_create(r2->as_variable()), *r1);
        return true;
    }

    // se i due termini sono liste normali
    if (r1->is_list_cons() || r2->is_list_cons()) {
        // prendi il termine pattern e il termine da confrontare
        const Term& pattern = r1->is_list_cons() ? *r1 : *r2;
        const Term& other   = r1->is_list_cons() ? *r2 : *r1;
        return unify_list_cons(pattern, other, uf);
    }

    if (r1->is_compound() && r2->is_compound()) {
        return r1->as_compound().unify_with(r2->as_compound(), uf);
    }

    return false;
}

/**
 * @brief Esegue l'unificazione tra due letterali, aggiornando le sostituzioni.
 * @param other Altro letterale da unificare con il letterale corrente
 * @param uf Riferimento alla Substitution
 * @return true se l'unificazione ha successo, false altrimenti
 */
inline bool Literal::unify_with(const Literal& other, Substitution& uf) const {
    // Controllo del funtore ed arità degli argomenti posizionali (args)
    if (functor != other.functor || args.size() != other.args.size()) return false;
    for (size_t i = 0; i < args.size(); ++i) {
        if (!unify(args[i], other.args[i], uf)) return false;
    }

    /*
    if (annotations.size() != other.annotations.size()) return false;
    for (size_t i = 0; i < annotations.size(); ++i) {
        if (!unify(annotations[i], other.annotations[i], uf)) return false;
    }
    */
    for (const auto& req_ann : annotations) {
        bool matched = false;
        for (const auto& evt_ann : other.annotations) {
            Substitution temp_uf = uf;
            if (unify(req_ann, evt_ann, temp_uf)) {
                uf = temp_uf; 
                matched = true;
                break;
            }
        }
        if (!matched) return false; // L'annotazione richiesta dal piano non è presente nell'evento
    }

    return true;
}

} 

#endif 
