#ifndef GESTIONDONNEES_H
#define GESTIONDONNEES_H

#include "user.h"
#include "task.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>

class GestionDonnees {
public:
    GestionDonnees(); // Constructeur
    ~GestionDonnees(); // Destructeur

    // Méthodes pour la gestion des utilisateurs
    bool ajouterUtilisateur(int id, QString nom, QString prenom, QString email, QString motDePasse);
    bool modifierUtilisateur(int id, QString nom, QString prenom, QString email, QString motDePasse);
    bool supprimerUtilisateur(int id);
    QVector<User> afficherListeUtilisateurs();
    User rechercherUtilisateur(int id);

    // Méthodes pour la gestion des tâches
    bool ajouterTache(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Task::Statut statut, Task::Priorite priorite);
    bool modifierTache(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Task::Statut statut, Task::Priorite priorite);
    bool supprimerTache(int id);
    QVector<Task> afficherListeTaches();
    QVector<Task> rechercherTache(QString motif);

private:
    QSqlDatabase db; // Base de données
};

#endif // GESTIONDONNEES_H
