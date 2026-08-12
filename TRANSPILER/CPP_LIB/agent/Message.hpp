#ifndef BDI_MESSAGE_HPP
#define BDI_MESSAGE_HPP

#include "../types/Term.hpp"
#include <string>

namespace bdi {

/**
 * @brief Struttura che rappresenta un messaggio inviato tra agenti (FIPA-ACL style).
 */
struct Message {
    std::string sender;         // Nome del mittente
    std::string receiver;       // Nome del destinatario
    std::string performative;   // Performativa FIPA (es. "tell", "untell", "achieve", "askOne")
    Term content;               // Contenuto del messaggio
};

}

#endif
