#ifndef USER_H
#define USER_H

#include <QString>
#include <QVector>
#include <QMutex>
#include <QSemaphore>

// Déclaration de la classe User
class User {
public:
    // Définition des rôles possibles pour un utilisateur
    enum Role { Admin, Utilisateur };

    // Constructeur avec paramètres pour initialiser un utilisateur
    User(int id, QString nom, QString prenom, QString email, QString motDePasse, Role role = Utilisateur);

    // Constructeur par défaut
    User();

    // Getters et Setters pour les attributs de la classe
    void setId(int id); // Définir l'identifiant de l'utilisateur
    int getId() const; // Obtenir l'identifiant de l'utilisateur

    void setNom(QString nom); // Définir le nom de l'utilisateur
    QString getNom() const; // Obtenir le nom de l'utilisateur

    void setPrenom(QString prenom); // Définir le prénom de l'utilisateur
    QString getPrenom() const; // Obtenir le prénom de l'utilisateur

    void setEmail(QString email); // Définir l'email de l'utilisateur
    QString getEmail() const; // Obtenir l'email de l'utilisateur

    void setMotDePasse(QString motDePasse); // Définir le mot de passe de l'utilisateur
    QString getMotDePasse() const; // Obtenir le mot de passe de l'utilisateur

    void setRole(Role role); // Définir le rôle de l'utilisateur
    Role getRole() const; // Obtenir le rôle de l'utilisateur

    // Méthodes de gestion des utilisateurs
    static bool ajouterUtilisateur(QString nom, QString prenom, QString email, QString motDePasse, Role role = Utilisateur); // Ajouter un nouvel utilisateur
    bool modifierUtilisateur(int id, QString nom, QString prenom, QString email, QString motDePasse); // Modifier un utilisateur existant
    bool supprimerUtilisateur(int id); // Supprimer un utilisateur par son identifiant
    QVector<User> afficherListeUtilisateurs(); // Afficher la liste de tous les utilisateurs
    User rechercherUtilisateur(int id); // Rechercher un utilisateur par son identifiant

    // Méthodes d'authentification
    static bool connecterUtilisateur(QString email, QString motDePasse); // Connecter un utilisateur avec email et mot de passe
    static bool deconnecterUtilisateur(); // Déconnecter l'utilisateur actuel

    // Méthodes de gestion du mot de passe
    bool changerMotDePasse(QString ancienMotDePasse, QString nouveauMotDePasse); // Changer le mot de passe de l'utilisateur
    bool reinitialiserMotDePasse(QString email); // Réinitialiser le mot de passe de l'utilisateur

    // Méthodes de gestion des droits
    bool ajouterDroit(int id, QString role); // Ajouter un droit à un utilisateur
    bool supprimerDroit(int id); // Supprimer un droit d'un utilisateur

    // Mots de passe : seule une empreinte salée est conservée
    static QString hacherMotDePasse(const QString& motDePasse);
    static bool verifierMotDePasse(const QString& motDePasse, const QString& empreinte);

    // Méthode statique pour valider une adresse email
    static bool validerAdresseEmail(const QString& email);

    // Attribut statique pour l'utilisateur actuellement connecté
    static User utilisateurConnecte;

private:
    // Attributs privés de la classe User
    int id; // Identifiant de l'utilisateur
    QString nom; // Nom de l'utilisateur
    QString prenom; // Prénom de l'utilisateur
    QString email; // Email de l'utilisateur
    QString motDePasse; // Mot de passe de l'utilisateur
    Role role; // Rôle de l'utilisateur

    // Attributs statiques pour gérer tous les utilisateurs et les accès concurrents
    static QVector<User> utilisateurs; // Liste de tous les utilisateurs
    static QMutex mutex; // Mutex pour synchroniser l'accès aux utilisateurs
    static QSemaphore semaphore; // Sémaphore pour gérer l'accès concurrentiel
};

#endif // USER_H
