#ifndef USER_H
#define USER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QCryptographicHash>
#include <QDate>
#include <QDateTime>
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <QVector>

class User {
public:
    User(int id, QString nom, QString prenom, QString email, QString motDePasse);
    User(); // Constructeur par défaut

    // Getters et Setters
    void setId(int id);
    int getId() const;
    void setNom(QString nom);
    QString getNom() const;
    void setPrenom(QString prenom);
    QString getPrenom() const;
    void setEmail(QString email);
    QString getEmail() const;
    void setMotDePasse(QString motDePasse);
    QString getMotDePasse() const;

    // Méthodes de gestion des utilisateurs
    bool ajouterUtilisateur(int id, QString nom, QString prenom, QString email, QString motDePasse);
    bool modifierUtilisateur(int id, QString nom, QString prenom, QString email, QString motDePasse);
    bool supprimerUtilisateur(int id);
    QVector<User> afficherListeUtilisateurs();
    User rechercherUtilisateur(int id);

    // Méthodes d'authentification
    static bool connecterUtilisateur(QString email, QString motDePasse);
    static bool deconnecterUtilisateur();

    // Méthodes de gestion du mot de passe
    bool changerMotDePasse(QString ancienMotDePasse, QString nouveauMotDePasse);
    bool reinitialiserMotDePasse(QString email);

    // Méthodes de gestion des droits
    bool ajouterDroit(int id, QString role);
    bool supprimerDroit(int id);

    // Validation de l'email
    static bool validerAdresseEmail(const QString& email);

    static User utilisateurConnecte;

private:
    int id;
    QString nom;
    QString prenom;
    QString email;
    QString motDePasse;
};

#endif // USER_H
