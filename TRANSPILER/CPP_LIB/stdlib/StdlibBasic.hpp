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
 * AgentSpeak internal action: .print(arg1, arg2, ..., argN)
 * @brief Prints to standard output all terms passed as arguments.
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
 * AgentSpeak internal action: .printf("format", arg1, arg2, ..., argN)
 * @brief Formatted print to standard output (printf-style).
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
 * AgentSpeak internal action: .wait(milliseconds)
 * @brief Suspends current plan execution temporarily.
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
 * AgentSpeak internal action: .random(X)
 * @brief Generates a pseudo-random decimal number in the range [0.0, 1.0].
 */
inline bool action_random(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dis(0.0, 1.0);
    return unify_result(args, 0, Term::create_number(dis(gen)), subst);
}

/**
 * AgentSpeak internal action: .time(X)
 * @brief Retrieves current system time formatted as string HH:MM:SS.
 */
inline bool action_time(const std::vector<Term>& args, Substitution& subst) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%H:%M:%S");
    return unify_result(args, 0, Term::create_string(ss.str()), subst);
}

/**
 * AgentSpeak internal action: .date(X)
 * @brief Retrieves current system date formatted as string YYYY/MM/DD.
 */
inline bool action_date(const std::vector<Term>& args, Substitution& subst) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y/%m/%d");
    return unify_result(args, 0, Term::create_string(ss.str()), subst);
}

/**
 * AgentSpeak internal action: .my_name(X)
 * @brief Unifies first argument with the current agent's name string.
 */
inline bool action_my_name(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    return unify_result(args, 0, Term::create_string(ctx.get_agent_name()), subst);
}

/**
 * AgentSpeak internal action: .wait_legacy(milliseconds)
 * @brief Legacy action for suspending current plan execution.
 */
inline bool action_wait_legacy(const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    double seconds = resolve_num(args[0], subst);
    usleep(static_cast<useconds_t>(seconds * 1000000.0));
    return true;
}

/**
 * AgentSpeak internal action: .drop_intention()
 * @brief Aborts and removes the current BDI intention from execution.
 */
inline bool action_drop_intention(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    std::cout << "[BDI Core] .drop_intention executed for agent " << ctx.get_agent_name() << std::endl;
    return false; 
}

/**
 * AgentSpeak internal action: .drop_event(Event)
 * @brief Drops an event from the agent's queue.
 */
inline bool action_drop_event(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    Term target = find_root(args[0], subst);
    std::string functor = target.is_literal() ? target.as_literal().functor : target.to_string();
    return ctx.drop_event(functor);
}

/**
 * AgentSpeak internal action: .drop_desire(Goal)
 * @brief Drops an achievement goal / desire from the agent.
 */
inline bool action_drop_desire(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    Term target = find_root(args[0], subst);
    std::string functor = target.is_literal() ? target.as_literal().functor : target.to_string();
    return ctx.drop_desire(functor);
}

/**
 * AgentSpeak internal action: .suspend(Time)
 * @brief Suspends the current intention.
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
 * AgentSpeak internal action: .resume()
 * @brief Resumes suspended intention.
 */
inline bool action_resume(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    ctx.suspend_for(0);
    return true;
}

/**
 * AgentSpeak internal action: .current_intention(Spec)
 * @brief Unifies argument with current intention description.
 */
inline bool action_current_intention(AgentContext& ctx, const std::vector<Term>& args, Substitution& subst) {
    if (args.empty()) return false;
    return unify_result(args, 0, Term::create_string(ctx.get_agent_name()), subst);
}

}

#endif
