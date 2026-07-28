/**
 * @file Term.hpp
 * @brief Mattoncino logico fondamentale dell'agente BDI.
 */

#ifndef BDI_TERM_HPP
#define BDI_TERM_HPP

#include "Type.hpp"
#include "TypesFwd.hpp"

#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace bdi {

/**
 * @struct Term
 * @brief  Serve come tipo principale per poter rapprensentare 
 * i vari termini presenti all'interno di AgentSpeak.  
 * Un `Term` è l'unità base di informazione. Può rappresentare:
 * - Variabili non ancora assegnate (`X`, `Y`)
 * - Costanti stringa (`"ciao"`) o numeriche (`42.0`)
 * - Liste (`[1, 2, 3]`) e pattern di destrutturazione liste Prolog-style (`[Head|Tail]`)
 * - Composti/Funtori (rappresentati internamente come un `Literal`)
 * -> Per le implementazioni di alcuni metodi presenti in questa classe 
 *    fare riferimento a TermImpl.hpp
 */
struct Term {
    /**
     * @brief Valore che può contenere un `Term`:
     * @li std::string: Per costanti stringa e nomi di variabili
     * @li double: Per valori numerici (supporto nativo per real)
     * @li std::vector<Term>: Per liste complete (es: `[1, 2, 3]`)
     * @li std::shared_ptr<ListCons>: Per liste Prolog costruite nodo per nodo (`[Head|Tail]`)
     * @li std::shared_ptr<Literal>: Per funtori/predicati strutturati
     */
    // std::variant a differenza di any crea un buffer con la 
    // dimensione del tipo più grande messo all'interno delle 
    // parentesi triangolari
    using Value = std::variant<
        std::string,
        double,
        std::vector<Term>,
        std::shared_ptr<ListCons>, 
        std::shared_ptr<Literal>
    >;

    /** 
     * @var type 
     * @brief Il tipo concreto del termine (STRING, NUMBER, VARIABLE, LIST, LIST_CONS, COMPOUND)
    */
    Type  type;

    /** 
     * @var value 
     * @brief Il valore effettivo del termine contenuto in una std::variant
    */
    Value value;

    /**
     * @brief Costruttore di default usato solo quando serve creare un termine vuoto
     */
    explicit Term();

    /**
     * @brief Costruttore esplicito per le variabili
     * @param var_name Nome della variabile.
     * @param is_var True se il termine è una variabile.
     */
    explicit Term(std::string var_name, bool is_var);

    /**
     * @brief Costruttore esplicito per le stringhe
     * @param str Stringa da memorizzare
     */
    explicit Term(std::string str);

    /**
     * @brief Costruttore esplicito per i numeri
     * @param num Numero da memorizzare
     */
    explicit Term(double num);

    /**
     * @brief Costruttore esplicito per le liste
     * @param lst Lista da memorizzare
     */
    explicit Term(std::vector<Term> lst);

    /**
     * @brief Costruttore esplicito per le liste Prolog-style
     * @param lc Lista Prolog da memorizzare
     */
    explicit Term(ListCons lc);

    /**
     * @brief Costruttore esplicito per i letterali
     * @param comp Letterale da memorizzare
     */
    explicit Term(Literal comp);

    bool is_string()    const { return type == STRING; }
    bool is_number()    const { return type == NUMBER; }
    bool is_variable()  const { return type == VARIABLE; }
    bool is_list()      const { return type == LIST; }
    bool is_list_cons() const { return type == LIST_CONS; }
    bool is_compound()  const { return type == COMPOUND; }
    bool is_literal()   const { return type == COMPOUND; }

    const std::string&       as_string()    const { return std::get<std::string>(value); }
    double                   as_double()    const { return std::get<double>(value); }
    const std::string&       get_name()     const { return std::get<std::string>(value); }
    const std::string&       as_variable()  const { return std::get<std::string>(value); }
    const std::vector<Term>& get_list()     const { return std::get<std::vector<Term>>(value); }
    const std::vector<Term>& as_list()      const { return std::get<std::vector<Term>>(value); }
    const ListCons&          as_list_cons() const { return *std::get<std::shared_ptr<ListCons>>(value); }
    const Literal&           as_compound()  const { return *std::get<std::shared_ptr<Literal>>(value); }
    const Literal&           as_literal()   const { return *std::get<std::shared_ptr<Literal>>(value); }

    /** @brief Restituisce la testa di una lista Prolog-style */
    const Term& list_head() const;

    /** @brief Restituisce la coda di una lista Prolog-style */
    const Term& list_tail() const;

    static Term create_variable(std::string name) { return Term(std::move(name), true); }
    static Term create_string(std::string str)    { return Term(std::move(str)); }
    static Term create_number(double num)         { return Term(num); }
    static Term create_list(std::vector<Term> l)  { return Term(std::move(l)); }

    /** @brief Converte il termine in una rappresentazione stringa leggibile (per debug o .print). */
    std::string to_string() const;

    bool operator==(const Term& other) const;
};

} 

#endif 