#ifndef GESTIONEXCEPTION_H
#define GESTIONEXCEPTION_H

#include <exception>
#include <string>

// Classe de base pour les exceptions personnalisées
class GestionException : public std::exception {
public:
    GestionException(const std::string& message); // Constructeur
    virtual const char* what() const noexcept override; // Méthode pour obtenir le message d'erreur

private:
    std::string message; // Message d'erreur
};

// Exception pour les tâches
class TaskException : public GestionException {
public:
    TaskException(const std::string& message); // Constructeur
};

// Exception pour les utilisateurs
class UserException : public GestionException {
public:
    UserException(const std::string& message); // Constructeur
};

// Exception pour les threads
class ThreadException : public GestionException {
public:
    ThreadException(const std::string& message); // Constructeur
};

// Exception pour la gestion des données
class DataException : public GestionException {
public:
    DataException(const std::string& message); // Constructeur
};

#endif // GESTIONEXCEPTION_H
