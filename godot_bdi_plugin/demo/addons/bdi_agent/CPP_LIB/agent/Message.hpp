#include "../types/Term.hpp"
#include <string>


struct Message {
    std::string sender;         // mittente
    std::string receiver;       // destinatario
    std::string performative;   // performativa
    bdi::Term content;          // contenuto
};