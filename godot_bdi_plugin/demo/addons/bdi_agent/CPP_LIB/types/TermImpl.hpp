/**
 * @file TermImpl.hpp
 * @brief Implementazioni inline di Term e ListCons (richiede tipi completi).
 */

#ifndef BDI_TERM_IMPL_HPP
#define BDI_TERM_IMPL_HPP

#include "ListCons.hpp"
#include "Literal.hpp"
#include "Term.hpp"

#include <cmath>

namespace bdi {

inline ListCons::ListCons(Term h, Term t) : head(std::move(h)), tail(std::move(t)) {}

inline bool ListCons::operator==(const ListCons& other) const {
    return head == other.head && tail == other.tail;
}

inline Term::Term() : type(STRING), value(std::string("")) {}
inline Term::Term(std::string var_name, bool is_var) : type(VARIABLE), value(std::move(var_name)) {}
inline Term::Term(std::string str)  : type(STRING), value(std::move(str)) {}
inline Term::Term(double num)       : type(NUMBER), value(num) {}
inline Term::Term(std::vector<Term> lst) : type(LIST), value(std::move(lst)) {}
inline Term::Term(ListCons lc)      : type(LIST_CONS), value(std::make_shared<ListCons>(std::move(lc))) {}
inline Term::Term(Literal comp)     : type(COMPOUND), value(std::make_shared<Literal>(std::move(comp))) {}

inline const Term& Term::list_head() const { return std::get<std::shared_ptr<ListCons>>(value)->head; }
inline const Term& Term::list_tail() const { return std::get<std::shared_ptr<ListCons>>(value)->tail; }

/*
 * @brief Converte il termine Term passato in una stringa 
 * leggebile, utilizza e prende in considerazione i vari 
 * tipi che possono essere contenuti e presenti all'interno 
 * di Term
*/
inline std::string Term::to_string() const {
    switch (type) {
        case STRING:    return std::get<std::string>(value);
        case NUMBER: {
            double v = std::get<double>(value);
            return (v == std::floor(v)) ? std::to_string(static_cast<long long>(v)) : std::to_string(v);
        }
        case VARIABLE:  return std::get<std::string>(value);
        case LIST: {
            std::string s = "[";
            const auto& l = std::get<std::vector<Term>>(value);
            for (size_t i = 0; i < l.size(); ++i) {
                s += l[i].to_string() + (i + 1 == l.size() ? "" : ", ");
            }
            return s + "]";
        }
        case LIST_CONS: {
            auto lc = std::get<std::shared_ptr<ListCons>>(value);
            return "[" + lc->head.to_string() + "|" + lc->tail.to_string() + "]";
        }
        case COMPOUND:  return std::get<std::shared_ptr<Literal>>(value)->to_string();
    }
    return "unknown";
}

inline bool Term::operator==(const Term& other) const {
    if (type != other.type) return false;
    switch (type) {
        case STRING:    return std::get<std::string>(value) == std::get<std::string>(other.value);
        case NUMBER:    return std::get<double>(value) == std::get<double>(other.value);
        case VARIABLE:  return std::get<std::string>(value) == std::get<std::string>(other.value);
        case LIST:      return std::get<std::vector<Term>>(value) == std::get<std::vector<Term>>(other.value);
        case LIST_CONS: return *std::get<std::shared_ptr<ListCons>>(value) == *std::get<std::shared_ptr<ListCons>>(other.value);
        case COMPOUND:  return *std::get<std::shared_ptr<Literal>>(value) == *std::get<std::shared_ptr<Literal>>(other.value);
    }
    return false;
}

} 

#endif 
