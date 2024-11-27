#include "gestionException.h"

// Implémentation du constructeur de GestionException
GestionException::GestionException(const std::string& message)
    : message(message) {}

// Implémentation de la méthode what()
const char* GestionException::what() const noexcept {
    return message.c_str();
}

// Implémentation du constructeur de TaskException
TaskException::TaskException(const std::string& message)
    : GestionException(message) {}

// Implémentation du constructeur de UserException
UserException::UserException(const std::string& message)
    : GestionException(message) {}

// Implémentation du constructeur de ThreadException
ThreadException::ThreadException(const std::string& message)
    : GestionException(message) {}

// Implémentation du constructeur de DataException
DataException::DataException(const std::string& message)
    : GestionException(message) {}
