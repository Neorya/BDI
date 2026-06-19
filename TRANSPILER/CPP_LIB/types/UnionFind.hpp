/**
 * @file UnionFind.hpp
 * @brief Motore di sostituzione ed equivalenza per le variabili logiche dell'agente.
 */

#ifndef BDI_UNION_FIND_HPP
#define BDI_UNION_FIND_HPP

#include "types/Term.hpp"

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
        std::string               name;
        int                       parent;
        std::shared_ptr<Term>     bound_value;
        Node(std::string n, int p) : name(std::move(n)), parent(p), bound_value(nullptr) {}
    };

    std::vector<Node>                    nodes;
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

using Substitution = UnionFind;

} // namespace bdi

#endif // BDI_UNION_FIND_HPP
