/**
 * @file TypesFwd.hpp
 * @brief Forward declarations per i tipi logici dell'agente BDI.
 */

#ifndef BDI_TYPES_FWD_HPP
#define BDI_TYPES_FWD_HPP

namespace bdi {

struct Literal;
struct Term;
struct ListCons;
class UnionFind;

using Substitution = UnionFind;

} // namespace bdi

#endif // BDI_TYPES_FWD_HPP
