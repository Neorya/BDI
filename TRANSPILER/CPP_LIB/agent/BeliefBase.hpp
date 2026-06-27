/**
 * @file BeliefBase.hpp
 * @brief Gestione della base di conoscenza (credenze) dell'agente.
 * 
 * Implementa una memoria indicizzata per permettere ricerche efficienti 
 * dei fatti tramite funtore e unificazione.
 */

#ifndef BDI_BELIEF_BASE_HPP
#define BDI_BELIEF_BASE_HPP

#include "../types/Types.hpp"
#include "../resolution/Resolution.hpp"
#include <map>

namespace bdi {

/**
 * @class BeliefBase
 * @brief Database indicizzato delle credenze dell'agente.
 * 
 * Rappresenta la memoria o "conoscenza del mondo" dell'agente.
 * Utilizza una `std::multimap` indicizzata sul funtore per velocizzare le query 
 * ed evitare ricerche lineari sull'intera base di conoscenza.
 * 
 * Fondamentale per il ragionamento BDI, supporta query multiple: una singola 
 * interrogazione può restituire diverse `Substitution` (una per ogni possibile modo 
 * di far corrispondere la query ai fatti noti), permettendo così il backtracking logico.
 */
class BeliefBase {
private:
    /** @var facts Contenitore indicizzato dei fatti (functor -> Literal). */
    std::multimap<std::string, Literal> facts;

    /** @var resolution_engine_ptr Puntatore opzionale al motore di risoluzione per le regole logiche. */
    ResolutionEngine* resolution_engine_ptr = nullptr;

public:
    /**
     * @brief Collega il motore di risoluzione alla BeliefBase.
     */
    void setResolutionEngine(ResolutionEngine* re) {
        resolution_engine_ptr = re;
    }
    /**
     * @brief Aggiunge una nuova credenza alla base di conoscenza.
     * @param functor Il nome del fatto.
     * @param args Gli argomenti del fatto.
     * @param annots Annotazioni opzionali (es: sorgente del dato).
     */
    void add(const std::string& functor, const std::vector<Term>& args, const std::vector<Term>& annots = {}) {
        // Semplicemente aggiunge il fatto alla lista associata 
        // al suo funtore usando emplace().
        facts.emplace(functor, Literal(functor, args, annots));
    }

    /**
     * @brief Interroga esclusivamente i fatti (ignorando le regole).
     * Utile per evitare ricorsione infinita quando il ResolutionEngine ha bisogno dei fatti.
     */
    std::vector<Substitution> query_facts(const Literal& q, const Substitution& initial_subst = {}) const {
        std::vector<Substitution> results;
        auto range = facts.equal_range(q.functor);
        for (auto it = range.first; it != range.second; ++it) {
            Substitution s = initial_subst;
            if (q.unify_with(it->second, s)) results.push_back(s);
        }
        return results;
    }

    /**
     * @brief Trova tutte le possibili sostituzioni che soddisfano una query (fatti + regole).
     * 
     * Implementa il cuore del ragionamento logico. Prima cerca tra i fatti espliciti.
     * Se non trova nulla (o per cercare ulteriori vie logiche), prova a risolvere
     * la query tramite le regole nel ResolutionEngine (se collegato).
     * 
     * @param q Il letterale da cercare (può contenere variabili).
     * @param initial_subst Eventuali legami di variabili già esistenti.
     * @return std::vector<Substitution> Lista di tutte le soluzioni trovate.
     */
    std::vector<Substitution> query(const Literal& q, const Substitution& initial_subst = {}) const {
        std::vector<Substitution> results = query_facts(q, initial_subst);
        
        // Se c'è un ResolutionEngine collegato e la query non ha trovato fatti,
        // o se vogliamo supportare anche le regole logiche, tentiamo la deduzione.
        // NOTA: Attualmente ResolutionEngine restituisce la prima soluzione utile (DFS) 
        // per ottimizzare le prestazioni.
        if (results.empty() && resolution_engine_ptr) {
            Substitution s = initial_subst;
            if (resolution_engine_ptr->query(q, s)) {
                results.push_back(s);
            }
        }
        
        return results;
    }

    /**
     * @brief Verifica l'esistenza di almeno un fatto che unifichi con la query.
     * @param q La query logica.
     * @return true Se esiste almeno una soluzione, false altrimenti.
     */
    bool contains(const Literal& q) const { return !query(q).empty(); }

    /**
     * @brief Rimuove i fatti che corrispondono esattamente al letterale fornito.
     * @param target_literal Il letterale da rimuovere (specifica nome e argomenti).
     */
    void remove(const Literal& target_literal) {
        auto range = facts.equal_range(target_literal.functor);
        for (auto it = range.first; it != range.second; ) {

            // Creo e uso un dizionario vuoto provvisorio 
            // per far avvenire l'unificazione con il letterale dato 
            // in input, in questo modo tengo separati i letterali 
            // precedentemente unificati 
            Substitution temp_subst;
            if (target_literal.unify_with(it->second, temp_subst)) it = facts.erase(it);
            else ++it;
        }
    }
};

} 

#endif
