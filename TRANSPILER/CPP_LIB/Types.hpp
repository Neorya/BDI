/**
 * @file Types.hpp
 * @brief Tipi base per il ragionamento logico dell'agente BDI.
 */

#ifndef BDI_TYPES_HPP
#define BDI_TYPES_HPP

#include <memory>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>
#include <cmath>

namespace bdi {

struct Literal;
struct Term;
struct ListCons;
struct UnionFind;

using Substitution = UnionFind;

/**
 * @struct Term
 * @brief Mattoncino logico fondamentale dell'agente BDI.
 * \n * Un `Term` è l'unità base di informazione. Può rappresentare:
 * - Variabili non ancora assegnate (`X`, `Y`)
 * - Costanti stringa (`"ciao"`) o numeriche (`42.0`)
 * - Liste (`[1, 2, 3]`) e pattern di destrutturazione liste Prolog-style (`[Head|Tail]`)
 * - Composti/Funtori (rappresentati internamente come un `Literal`)
 */
struct Term {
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

    /**
     * @brief Valore che può contenere un `Term`:
     * @li std::string: Per costanti stringa e nomi di variabili
     * @li double: Per valori numerici (supporto nativo per real)
     * @li std::vector<Term>: Per liste complete (es: `[1, 2, 3]`)
     * @li std::shared_ptr<ListCons>: Per liste Prolog costruite nodo per nodo (`[Head|Tail]`)
     * @li std::shared_ptr<Literal>: Per funtori/predicati strutturati
     */
    using Value = std::variant<
        std::string,
        double,
        std::vector<Term>,
        std::shared_ptr<ListCons>,
        std::shared_ptr<Literal>
    >;

    Type  type;
    Value value;

    /*
     * @brief Costruttore esplicito per variabili serve per far si che 
     * il compilatore non generi un costruttore di default e che quindi quest'ultimo non
     * possa essere chiamato per sbaglio e causare errori di runtime ma debba esserlo 
     * in modo esplicito o attraverso le varie factory che troviamo piú avanti.
     */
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

    /*
    * @brief Controlla se la cella corrente è una stringa
    */
    bool is_string()    const { return type == STRING; }
    
    /**
     * @brief Controlla se la cella corrente è un numero
     */
    bool is_number()    const { return type == NUMBER; }
    
    /**
     * @brief Controlla se la cella corrente è una variabile
     */
    bool is_variable()  const { return type == VARIABLE; }
    
    /**
     * @brief Controlla se la cella corrente è una lista
     */
    bool is_list()      const { return type == LIST; }

    /**
     * @brief Controlla se la cella corrente è una lista Prolog-style
     */
    bool is_list_cons() const { return type == LIST_CONS; }
    
    /**
     * @brief Controlla se la cella corrente è un composto
     */
    bool is_compound()  const { return type == COMPOUND; }
    
    /**
     * @brief Controlla se la cella corrente è un letterale
     */
    bool is_literal()   const { return type == COMPOUND; } 

    const std::string&      as_string()    const { return std::get<std::string>(value); }
    double                  as_double()    const { return std::get<double>(value); }
    const std::string&      get_name()     const { return std::get<std::string>(value); }
    const std::string&      as_variable()  const { return std::get<std::string>(value); } 
    const std::vector<Term>& get_list()     const { return std::get<std::vector<Term>>(value); } 
    const std::vector<Term>& as_list()      const { return std::get<std::vector<Term>>(value); } 
    const ListCons&         as_list_cons() const { return *std::get<std::shared_ptr<ListCons>>(value); }
    const Literal&          as_compound()  const { return *std::get<std::shared_ptr<Literal>>(value); }
    const Literal&          as_literal()   const { return *std::get<std::shared_ptr<Literal>>(value); } 

    /**
     * @brief Restituisce la testa di una lista Prolog-style
     */
    const Term& list_head() const;

    /**
     * @brief Restituisce la coda di una lista Prolog-style
     */
    const Term& list_tail() const;

    /**
        Tutti i metodi statici creti qui di seguito hanno l'unico 
        intento di comportarsi come delle factory per la creazione dei vari
        tipi di Term che abbiamo visto sopra.
    */

    /**
     * @brief Crea una variabile
     * @param name Nome della variabile
     * @return Term creato
     */
    static Term create_variable(std::string name) { return Term(std::move(name), true); }
    
    /**
     * @brief Crea una stringa
     * @param str Stringa da memorizzare
     * @return Term creato
     */
    static Term create_string(std::string str)    { return Term(std::move(str)); }
    
    /**
     * @brief Crea un numero
     * @param num Numero da memorizzare
     * @return Term creato
     */
    static Term create_number(double num)         { return Term(num); }
    
    /**
     * @brief Crea una lista
     * @param l Lista da memorizzare
     * @return Term creato
     */
    static Term create_list(std::vector<Term> l)  { return Term(std::move(l)); }

    /** @brief Converte il termine in una rappresentazione stringa leggibile (per debug o .print). */
    std::string to_string() const;

    bool operator==(const Term& other) const;
};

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

/**
 * @struct Literal
 * @brief Struttura complessa predicato/funtore logico.
 * \n * Rappresenta un atomo strutturato (es: `temperatura(stanza, 22.5)`).
 * Possiede un nome (`functor`) e una lista ordinata di sotto-argomenti (`args`).
 */
struct Literal {

    /*
    * @param functor Nome del letterale, che rappresenta il predicato del letterale stesso
    * @param args Lista di sotto-argomenti del letterale
    */
    std::string       functor;
    std::vector<Term> args;
    std::vector<Term> annotations;

    Literal(std::string f, std::vector<Term> a, std::vector<Term> ann = {})
        : functor(std::move(f)), args(std::move(a)), annotations(std::move(ann)) {}

    /*
    * @brief Converte il letterale in una stringa leggibile
    * @return Stringa leggibile del letterale
    */
    std::string to_string() const {
        std::string s = functor;
        if (!args.empty()) {
            s += "(";
            for (size_t i = 0; i < args.size(); ++i) s += args[i].to_string() + (i + 1 == args.size() ? "" : ", ");
            s += ")";
        }
        if (!annotations.empty()) {
            s += "[";
            for (size_t i = 0; i < annotations.size(); ++i) s += annotations[i].to_string() + (i + 1 == annotations.size() ? "" : ", ");
            s += "]";
        }
        return s;
    }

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

/**
 * @class UnionFind
 * @brief Motore di sostituzione ed equivalenza per le variabili logiche dell'agente.
 * \n * Implementa l'algoritmo Union-Find con compressione dei percorsi.
 * Tiene track di quali variabili logiche sono associate tra loro o vincolate a specifici valori Term fisici.
 */
class UnionFind {
private:
    struct Node {
        std::string               name;
        int                       parent;
        std::shared_ptr<Term>     bound_value;
        Node(std::string n, int p) : name(std::move(n)), parent(p), bound_value(nullptr) {}
    };

    std::vector<Node>                nodes;
    std::unordered_map<std::string, int> name_to_id;

public:
    int get_or_create(const std::string& name) {
        auto it = name_to_id.find(name);
        if (it != name_to_id.end()) return it->second;
        int id = static_cast<int>(nodes.size());
        nodes.emplace_back(name, id);
        name_to_id[name] = id;
        return id;
    }

    int find_set(int i) {
        int root = i;
        while (root != nodes[root].parent) {
            root = nodes[root].parent;
        }
        int curr = i;
        while (curr != root) {
            int next = nodes[curr].parent;
            nodes[curr].parent = root;
            curr = next;
        }
        return root;
    }

    void unite(int i, int j) {
        int root_i = find_set(i);
        int root_j = find_set(j);
        if (root_i != root_j) {
            if (nodes[root_i].bound_value && !nodes[root_j].bound_value) {
                nodes[root_j].parent = root_i;
            } else {
                nodes[root_i].parent = root_j;
            }
        }
    }

    void bind(int i, const Term& val) {
        int root = find_set(i);
        nodes[root].bound_value = std::make_shared<Term>(val);
    }

    std::shared_ptr<Term> get_bound_value(int i) {
        int root = find_set(i);
        return nodes[root].bound_value;
    }

    bool has_var(const std::string& name) const {
        return name_to_id.find(name) != name_to_id.end();
    }

    int get_id(const std::string& name) const {
        return name_to_id.at(name);
    }

    std::vector<std::pair<std::string, Term>> get_bindings() {
        std::vector<std::pair<std::string, Term>> res;
        for (const auto& pair : name_to_id) {
            auto val = get_bound_value(pair.second);
            if (val) {
                res.emplace_back(pair.first, *val);
            }
        }
        return res;
    }
};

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

inline ListCons::ListCons(Term h, Term t) : head(std::move(h)), tail(std::move(t)) {}

inline bool ListCons::operator==(const ListCons& other) const {
    return head == other.head && tail == other.tail;
}

inline Term::Term(std::string var_name, bool is_var) : type(VARIABLE), value(std::move(var_name)) {}
inline Term::Term(std::string str)  : type(STRING), value(std::move(str)) {}
inline Term::Term(double num)       : type(NUMBER), value(num) {}
inline Term::Term(std::vector<Term> lst) : type(LIST), value(std::move(lst)) {}
inline Term::Term(ListCons lc)      : type(LIST_CONS), value(std::make_shared<ListCons>(std::move(lc))) {}
inline Term::Term(Literal comp)     : type(COMPOUND), value(std::make_shared<Literal>(std::move(comp))) {}

inline const Term& Term::list_head() const { return std::get<std::shared_ptr<ListCons>>(value)->head; }
inline const Term& Term::list_tail() const { return std::get<std::shared_ptr<ListCons>>(value)->tail; }

inline std::string Term::to_string() const {
    switch (type) {
        case STRING:    return std::get<std::string>(value);
        case NUMBER: {
            double v = std::get<double>(value);
            // RISOLVE: std::floor ora compila correttamente grazie a <cmath>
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
        // RISOLVE: Adesso dereferenzia e confronta correttamente gli oggetti interni
        case LIST_CONS: return *std::get<std::shared_ptr<ListCons>>(value) == *std::get<std::shared_ptr<ListCons>>(other.value);
        case COMPOUND:  return *std::get<std::shared_ptr<Literal>>(value) == *std::get<std::shared_ptr<Literal>>(other.value);
    }
    return false;
}

} // namespace bdi

#endif // BDI_TYPES_HPP