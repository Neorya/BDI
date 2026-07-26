/**
 * @file UnionFind.hpp
 * @brief Motore di sostituzione ed equivalenza per le variabili logiche dell'agente.
 */

#ifndef BDI_UNION_FIND_HPP
#define BDI_UNION_FIND_HPP

#include "Term.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace bdi {

/**
 * @class UnionFind
 * @brief Motore di sostituzione ed equivalenza per le variabili logiche dell'agente.
 * \n * Implementa l'algoritmo Union-Find con compressione dei percorsi.
 * Tiene track di quali variabili logiche sono associate tra loro o vincolate a specifici valori Term fisici.
 */
class UnionFind {
private:
    struct Node {
        /** 
         * @var name 
         * @brief Nome del nodo / variabile
        */
        std::string               name;

        /** 
         * @var parent 
         * @brief Indice del nodo padre nella struttura Union-Find
        */
        int                       parent;

        /** 
         * @var bound_value 
         * @brief Termine vincolato/associato al nodo
        */
        std::shared_ptr<Term>     bound_value;

        Node(std::string n, int p) : name(std::move(n)), parent(p), bound_value(nullptr) {}
    };

    /** 
     * @var nodes 
     * @brief Vettore dei vari nodi della struttura Union-Find
    */
    std::vector<Node>                    nodes;

    /** 
     * @var name_to_id 
     * @brief Mappa dei nomi delle variabili agli indici dei nodi
    */
    std::unordered_map<std::string, int> name_to_id;

public:

    /**
     * @brief Ottiene o crea un nodo con il nome specificato.
     * @param name Nome del nodo
     * @return Id del nodo
     * Se il nodo non esiste, viene creato, sennò il nodo 
     * viene creato in modo da non interferire con le altre sostituzioni
     */
    int get_or_create(const std::string& name) {
        // Controllo se il nome esiste già, 
        // in quel caso prendo il suo id, sennò aggiungo
        // un nuovo nodo all'interno della struttura dati
        auto it = name_to_id.find(name);
        if (it != name_to_id.end()) return it->second;
        
        // se il nome non esiste, creo un nuovo nodo con il nome specificato
        int id = static_cast<int>(nodes.size());
        nodes.emplace_back(name, id);
        name_to_id[name] = id;
        
        // ritorno l'id del nodo appena creato
        return id;
    }

    /**
     * @brief Trova l'insieme a cui appartiene il nodo.
     * @param i Indice del nodo.
     * @return Id del nodo.
     * Implementa la compressione dei percorsi.
     */
    int find_set(int i) {
        int root = i;
        while (root != nodes[root].parent) { root = nodes[root].parent; }
        int curr = i;
        while (curr != root) {
            int next = nodes[curr].parent;
            nodes[curr].parent = root;
            curr = next;
        }
        return root;
    }

    /**
     * @brief Unisce due insiemi.
     * @param i Indice del primo nodo.
     * @param j Indice del secondo nodo.
     * Se i due nodi non appartengono allo stesso insieme, vengono uniti.
     * Se uno dei due nodi ha un valore associato, viene mantenuto.
     * Altrimenti viene mantenuto il valore del nodo con indice più grande.
     */
    void unite(int i, int j) {
        int root_i = find_set(i);
        int root_j = find_set(j);
        if (root_i != root_j) {
            if (nodes[root_i].bound_value && !nodes[root_j].bound_value) { nodes[root_j].parent = root_i;} 
            else { nodes[root_i].parent = root_j;}
        }
    }

    void bind(int i, const Term& val) {
        int root = find_set(i);
        nodes[root].bound_value = std::make_shared<Term>(val);
    }

    const std::shared_ptr<Term>& get_bound_value(int i) {
        int root = find_set(i);
        return nodes[root].bound_value;
    }

    bool has_var(const std::string& name) const {
        return name_to_id.find(name) != name_to_id.end();
    }

    int get_id(const std::string& name) const {
        return name_to_id.at(name);
    }

    /**
     * @brief Ottiene le sostituzioni
     * @return Vettore di coppie
     * Viene preso in input il nome della variabile
     * e stampato in output solo se ha un valore associato.
     */
    std::vector<std::pair<std::string, Term>> get_bindings() {
        std::vector<std::pair<std::string, Term>> res;
        for (const auto& pair : name_to_id) {
            const auto& val = get_bound_value(pair.second);
            if (val) res.emplace_back(pair.first, *val);
        }
        return res;
    }
};

using Substitution = UnionFind;

} 

#endif 
