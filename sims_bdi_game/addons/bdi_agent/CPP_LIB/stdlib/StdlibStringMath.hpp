#ifndef BDI_STDLIB_STRING_MATH_HPP
#define BDI_STDLIB_STRING_MATH_HPP

#include "StdlibHelper.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace bdi {

/**
 * AgentSpeak internal action: .string_concat(String1, String2, ResultString)
 */
inline bool string_concat(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    std::string s1 = find_root(args[0], subst).as_string();
    std::string s2 = find_root(args[1], subst).as_string();
    return unify_result(args, 2, Term::create_string(s1 + s2), subst);
}

/**
 * AgentSpeak internal action: .string_length(String)
 */
inline bool string_length(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    std::string s = find_root(args[0], subst).as_string();
    return unify_result(args, 1, Term::create_number(static_cast<double>(s.length())), subst);
}

/**
 * AgentSpeak internal action: .arith_add(Number1, Number2, ResultNumber)
 */
inline bool arith_add(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    return unify_result(args, 2, Term::create_number(resolve_num(args[0], subst) + resolve_num(args[1], subst)), subst);
}

/**
 * AgentSpeak internal action: .arith_sub(Number1, Number2, ResultNumber)
 */
inline bool arith_sub(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    return unify_result(args, 2, Term::create_number(resolve_num(args[0], subst) - resolve_num(args[1], subst)), subst);
}

/**
 * AgentSpeak internal action: .arith_mul(Number1, Number2, ResultNumber)
 */
inline bool arith_mul(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    return unify_result(args, 2, Term::create_number(resolve_num(args[0], subst) * resolve_num(args[1], subst)), subst);
}

/**
 * AgentSpeak internal action: .arith_div(Number1, Number2, ResultNumber)
 */
inline bool arith_div(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    double denominator = resolve_num(args[1], subst);
    if (std::abs(denominator) < 1e-9) return false;
    return unify_result(args, 2, Term::create_number(resolve_num(args[0], subst) / denominator), subst);
}

/**
 * AgentSpeak internal action: .arith_min(Number1, Number2, ResultNumber)
 */
inline bool arith_min(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    double n1 = resolve_num(args[0], subst);
    double n2 = resolve_num(args[1], subst);
    return unify_result(args, 2, Term::create_number(std::min(n1, n2)), subst);
}

/**
 * AgentSpeak internal action: .arith_max(Number1, Number2, ResultNumber)
 */
inline bool arith_max(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    double n1 = resolve_num(args[0], subst);
    double n2 = resolve_num(args[1], subst);
    return unify_result(args, 2, Term::create_number(std::max(n1, n2)), subst);
}

/**
 * AgentSpeak internal action: .ground(Term)
 */
inline bool action_ground(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    Term r = find_root(args[0], subst);
    return !r.is_variable();
}

/**
 * AgentSpeak internal action: .term2string(SourceTerm, ResultString)
 */
inline bool action_term2string(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    Term t = find_root(args[0], subst);
    return unify_result(args, 1, Term::create_string(t.to_string()), subst);
}

/**
 * AgentSpeak internal action: .string2term(SourceString, ResultTerm)
 */
inline bool action_string2term(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    std::string s = find_root(args[0], subst).as_string();
    char* end_ptr = nullptr;
    double num = std::strtod(s.c_str(), &end_ptr);
    if (end_ptr != s.c_str() && *end_ptr == '\0') {
        return unify_result(args, 1, Term::create_number(num), subst);
    }
    return unify_result(args, 1, Term::create_string(s), subst);
}

/**
 * AgentSpeak internal action: .substring(Substring, FullString, (Optional) ResultPosition)
 */
inline bool action_substring(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 2) return false;
    std::string sub_str = find_root(args[0], subst).as_string();
    std::string full_str = find_root(args[1], subst).as_string();
    
    size_t pos = full_str.find(sub_str);
    if (pos == std::string::npos) return false;
    
    if (args.size() >= 3) {
        return unify_result(args, 2, Term::create_number(static_cast<double>(pos)), subst);
    }
    return true;
}

/**
 * AgentSpeak internal action: .add_annot(OriginalLiteral, AnnotationToAdd, ResultLiteral)
 */
inline bool action_add_annot(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 3) return false;
    Term lit_term = find_root(args[0], subst);
    Term annot_term = find_root(args[1], subst);
    
    if (lit_term.is_literal()) {
        Literal lit = lit_term.as_literal();
        lit.annotations.push_back(annot_term);
        return unify_result(args, 2, Term(lit), subst);
    } else if (lit_term.is_string()) {
        Literal lit(lit_term.as_string(), {});
        lit.annotations.push_back(annot_term);
        return unify_result(args, 2, Term(lit), subst);
    }
    return false;
}

/**
 * AgentSpeak internal action: .remove_annot(OriginalLiteral, AnnotationToRemove, ResultLiteral)
 */
inline bool action_remove_annot(const std::vector<Term>& args, Substitution& subst) {
    if (args.size() < 3) return false;
    Term lit_term = find_root(args[0], subst);
    Term annot_term = find_root(args[1], subst);
    if (lit_term.is_literal()) {
        Literal lit = lit_term.as_literal();
        auto& annots = lit.annotations;
        annots.erase(std::remove(annots.begin(), annots.end(), annot_term), annots.end());
        return unify_result(args, 2, Term(lit), subst);
    } else if (lit_term.is_string()) {
        Literal lit(lit_term.as_string(), {});
        auto& annots = lit.annotations;
        annots.erase(std::remove(annots.begin(), annots.end(), annot_term), annots.end());
        return unify_result(args, 2, Term(lit), subst);
    }
    return false;
}

}

#endif
