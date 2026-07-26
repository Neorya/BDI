/**
 * @file Literal.hpp
 * @brief Struttura complessa predicato/funtore logico.
 */

#ifndef BDI_LITERAL_HPP
#define BDI_LITERAL_HPP

#include "Term.hpp"
#include "TypesFwd.hpp"

#include <string>
#include <vector>

namespace bdi {

/**
 * @struct Literal
 * @brief Struttura complessa predicato/funtore logico.
 * \n * Rappresenta un atomo strutturato (es: `temperatura(stanza, 22.5)`).
 * Possiede un nome (`functor`) e una lista ordinata di sotto-argomenti (`args`).
 */
struct Literal {
    /** 
     * @var functor 
     * @brief Il nome del funtore o predicato logico
    */
    std::string       functor;

    /** 
     * @var args 
     * @brief Lista degli argomenti del letterale
    */
    std::vector<Term> args;

    /** 
     * @var annotations 
     * @brief Lista delle annotazioni del letterale (es: [source(self)])
    */
    std::vector<Term> annotations;

    Literal() = default;

    /**
     * @brief Costruttore del letterale.
     * @param f Il nome del funtore.
     * @param a Gli argomenti del letterale.
     * @param ann Le annotazioni del letterale.
     */
    Literal(std::string f, std::vector<Term> a, std::vector<Term> ann = {})
        : functor(std::move(f)), args(std::move(a)), annotations(std::move(ann)) {}

    /**
     * @brief Converte il letterale in una stringa leggibile.
     * @return La stringa leggibile del letterale.
     */
    std::string to_string() const {
        std::string s = functor;

        // Se l'argomento non è vuoto, aggiungi la parentesi 
        // di apertura e chiudi la parentesi di chiusura
        if (!args.empty()) {
            s += "(";
            for (size_t i = 0; i < args.size(); ++i) s += args[i].to_string() + (i + 1 == args.size() ? "" : ", ");
            s += ")";
        }

        // Se l'annotazione non è vuota, aggiungi la parentesi 
        // di apertura e chiudi la parentesi di chiusura
        if (!annotations.empty()) {
            s += "[";
            for (size_t i = 0; i < annotations.size(); ++i) s += annotations[i].to_string() + (i + 1 == annotations.size() ? "" : ", ");
            s += "]";
        }
        return s;
    }

    /**
     * @brief Confronta due letterali per uguaglianza.
     * @param other Il letterale con cui confrontare.
     * @return true se i due letterali sono uguali, false altrimenti.
     */
    bool operator==(const Literal& other) const {
        return functor == other.functor && args == other.args && annotations == other.annotations;
    }

    /**
     * @brief Tenta l'unificazione logica strutturale bidirezionale tra due letterali.
     * @param other Il letterale con cui tentare il matching.
     * @param uf La struttura UnionFind/Substitution in cui salvare i vincoli delle variabili.
     * @return true se i due letterali unificano strutturalmente, false altrimenti.
     */
    bool unify_with(const Literal& other, Substitution& uf) const;
};

} 

#endif 
