/**
 * @file TypesFwd.hpp
 * @brief Forward declarations for BDI agent logical types.
 */

#ifndef BDI_TYPES_FWD_HPP
#define BDI_TYPES_FWD_HPP

namespace bdi {

struct Literal;
struct Term;
struct ListCons;
class UnionFind;

using Substitution = UnionFind;

} 

#endif 
