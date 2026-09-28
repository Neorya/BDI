#ifndef BDI_STDLIB_BASIC_HPP
#define BDI_STDLIB_BASIC_HPP

#include "StdlibHelper.hpp"
#include <iostream>
#include <unistd.h>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <random>

namespace bdi {

/**
 * Esempio azione interna AgentSpeak: .print(arg1, arg2, ..., argN)
 * @brief Stampa in standard output tutti i termini passati come argomento.
 */
inline bool action_print(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    std::lock_guard<std::mutex> lock(global_io_mutex);
    for (size_t i = 0; i < args.size(); ++i) {
        Term r = find_root(args[i], subst);
        std::cout << r.to_string() << (i + 1 == args.size() ? "" : " ");
    }
    std::cout << std::endl;
    return true;
}

/**
 * Esempio azione interna AgentSpeak: .printf("format", arg1, arg2, ..., argN)
 * @brief Stampa formattata in standard output stile printf.
 */
inline bool action_printf(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    std::lock_guard<std::mutex> lock(global_io_mutex);
    std::string fmt = find_root(args[0], subst).as_string();
    size_t arg_idx = 1;
    
    for (size_t i = 0; i < fmt.length(); ++i) {
        if (fmt[i] == '%' && i + 1 < fmt.length() && arg_idx < args.size()) {
            Term r = find_root(args[arg_idx++], subst);
            std::cout << r.to_string();
            i++;
        } else {
            std::cout << fmt[i];
        }
    }
    std::cout << std::endl;
    return true;
}

/**
 * Esempio azione interna AgentSpeak: .wait(milliseconds)
 * @brief Sospende temporaneamente l'esecuzione del piano corrente.
 */
inline bool action_wait(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;

    Term t = find_root(args[0], subst);
    if (t.is_number()) {
        long long ms = static_cast<long long>(t.as_double());
        ctx.suspend_for(ms);
        return true;
    }

    if (t.is_literal()) {
        Literal query = t.as_literal();
        if (ctx.check_belief(query)) {
            return true;
        } else {
            ctx.suspend_for(10); 
            return false;
        }
    }
    return false;
}

/**
 * Esempio azione interna AgentSpeak: .random(X)
 * @brief Genera un numero pseudo-casuale decimale nell'intervallo [0.0, 1.0].
 */
inline bool action_random(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dis(0.0, 1.0);
    return unify_result(args, 0, Term::create_number(dis(gen)), subst);
}

/**
 * Esempio azione interna AgentSpeak: .time(X)
 * @brief Recupera l'ora corrente del sistema in formato stringa HH:MM:SS.
 */
inline bool action_time(const std::vector<Term>& args, Substitution& subst) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%H:%M:%S");
    return unify_result(args, 0, Term::create_string(ss.str()), subst);
}

/**
 * Esempio azione interna AgentSpeak: .date(X)
 * @brief Recupera la data corrente del sistema in formato stringa YYYY/MM/DD.
 */
inline bool action_date(const std::vector<Term>& args, Substitution& subst) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y/%m/%d");
    return unify_result(args, 0, Term::create_string(ss.str()), subst);
}

/**
 * Esempio azione interna AgentSpeak: .my_name(X)
 * @brief Unifica il primo argomento con il nome stringa dell'agente in esecuzione.
 */
inline bool action_my_name(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    return unify_result(args, 0, Term::create_string(ctx.get_agent_name()), subst);
}

/**
 * Esempio azione interna AgentSpeak: .wait_legacy(milliseconds)
 * @brief Azione legacy per la sospensione temporanea dell'esecuzione del piano corrente.
 */
inline bool action_wait_legacy(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    double seconds = resolve_num(args[0], subst);
    usleep(static_cast<useconds_t>(seconds * 1000000.0));
    return true;
}

/**
 * Esempio azione interna AgentSpeak: .drop_intention()
 * @brief Forza l'interruzione e la rimozione dell'intenzione BDI corrente dal ciclo di esecuzione.
 */
inline bool action_drop_intention(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    std::cout << "[BDI Core] .drop_intention eseguito per l'agente " << ctx.get_agent_name() << std::endl;
    return false; 
}

/**
 * Esempio azione interna AgentSpeak: .drop_event(Evento da rimuovere)
 */
inline bool action_drop_event(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    Term target = find_root(args[0], subst);
    std::string functor = target.is_literal() ? target.as_literal().functor : target.to_string();
    return ctx.drop_event(functor);
}

/**
 * Esempio azione interna AgentSpeak: .drop_desire(Obiettivo da cancellare)
 */
inline bool action_drop_desire(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    Term target = find_root(args[0], subst);
    std::string functor = target.is_literal() ? target.as_literal().functor : target.to_string();
    return ctx.drop_desire(functor);
}

/**
 * Esempio azione interna AgentSpeak: .suspend(Tempo)
 */
inline bool action_suspend(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (!args.empty()) {
        Term t = find_root(args[0], subst);
        if (t.is_number()) {
            long long ms = static_cast<long long>(t.as_double());
            ctx.suspend_for(ms);
            return true;
        }
    }
    ctx.suspend_for(999999999);
    return true;
}

/**
 * Esempio azione interna AgentSpeak: .resume()
 */
inline bool action_resume(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    ctx.suspend_for(0);
    return true;
}

/**
 * Esempio azione interna AgentSpeak: .current_intention(Spec)
 */
inline bool action_current_intention(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    return unify_result(args, 0, Term::create_string(ctx.get_agent_name()), subst);
}

}

#endif
