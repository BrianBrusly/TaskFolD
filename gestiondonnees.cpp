#include "gestiondonnees.h"
#include "task.h"
#include "user.h"
#include "gestionException.h"

GestionDonnees::GestionDonnees() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("gestionapp.db");

    if (!db.open()) {
        throw DataException("Erreur de connexion à la base de données: " + db.lastError().text().toStdString());
    }

    // Création des tables au premier lancement
    QSqlQuery query;
    if (!query.exec("CREATE TABLE IF NOT EXISTS utilisateurs (id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "nom TEXT NOT NULL, prenom TEXT NOT NULL, email TEXT NOT NULL UNIQUE, mot_de_passe TEXT NOT NULL)")
        || !query.exec("CREATE TABLE IF NOT EXISTS taches (id INTEGER PRIMARY KEY AUTOINCREMENT, "
                       "titre TEXT NOT NULL, description TEXT, date_debut TEXT, date_fin TEXT, "
                       "statut INTEGER NOT NULL, priorite INTEGER NOT NULL)")) {
        throw DataException("Erreur lors de la création des tables: " + query.lastError().text().toStdString());
    }
}

// Un identifiant négatif laisse SQLite attribuer le suivant
static QVariant identifiant(int id) {
    return id < 0 ? QVariant() : QVariant(id);
}

GestionDonnees::~GestionDonnees() {
    db.close();
}

// Méthodes pour la gestion des utilisateurs

bool GestionDonnees::ajouterUtilisateur(int id, QString nom, QString prenom, QString email, QString motDePasse) {
    QSqlQuery query;
    query.prepare("INSERT INTO utilisateurs (id, nom, prenom, email, mot_de_passe) VALUES (:id, :nom, :prenom, :email, :mot_de_passe)");
    query.bindValue(":id", identifiant(id));
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":mot_de_passe", User::hacherMotDePasse(motDePasse));

    if (!query.exec()) {
        throw DataException("Erreur lors de l'ajout de l'utilisateur: " + query.lastError().text().toStdString());
    }
    return true;
}

bool GestionDonnees::modifierUtilisateur(int id, QString nom, QString prenom, QString email, QString motDePasse) {
    QSqlQuery query;
    query.prepare("UPDATE utilisateurs SET nom = :nom, prenom = :prenom, email = :email, mot_de_passe = :mot_de_passe WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":mot_de_passe", User::hacherMotDePasse(motDePasse));

    if (!query.exec()) {
        throw DataException("Erreur lors de la modification de l'utilisateur: " + query.lastError().text().toStdString());
    }
    return true;
}

bool GestionDonnees::supprimerUtilisateur(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM utilisateurs WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        throw DataException("Erreur lors de la suppression de l'utilisateur: " + query.lastError().text().toStdString());
    }
    return true;
}

QVector<User> GestionDonnees::afficherListeUtilisateurs() {
    QVector<User> utilisateurs;
    QSqlQuery query("SELECT * FROM utilisateurs");

    while (query.next()) {
        User utilisateur(
            query.value("id").toInt(),
            query.value("nom").toString(),
            query.value("prenom").toString(),
            query.value("email").toString(),
            query.value("mot_de_passe").toString()
            );
        utilisateurs.append(utilisateur);
    }

    if (query.lastError().isValid()) {
        throw DataException("Erreur lors de l'affichage de la liste des utilisateurs: " + query.lastError().text().toStdString());
    }

    return utilisateurs;
}

User GestionDonnees::rechercherUtilisateur(int id) {
    QSqlQuery query;
    query.prepare("SELECT * FROM utilisateurs WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        return User(
            query.value("id").toInt(),
            query.value("nom").toString(),
            query.value("prenom").toString(),
            query.value("email").toString(),
            query.value("mot_de_passe").toString()
            );
    } else {
        throw DataException("Erreur lors de la recherche de l'utilisateur: " + query.lastError().text().toStdString());
    }
}

// Méthodes pour la gestion des tâches

bool GestionDonnees::ajouterTache(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Task::Statut statut, Task::Priorite priorite) {
    QSqlQuery query;
    query.prepare("INSERT INTO taches (id, titre, description, date_debut, date_fin, statut, priorite) VALUES (:id, :titre, :description, :date_debut, :date_fin, :statut, :priorite)");
    query.bindValue(":id", identifiant(id));
    query.bindValue(":titre", titre);
    query.bindValue(":description", description);
    query.bindValue(":date_debut", dateDebut);
    query.bindValue(":date_fin", dateFin);
    query.bindValue(":statut", statut);
    query.bindValue(":priorite", priorite);

    if (!query.exec()) {
        throw DataException("Erreur lors de l'ajout de la tâche: " + query.lastError().text().toStdString());
    }
    return true;
}

bool GestionDonnees::modifierTache(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Task::Statut statut, Task::Priorite priorite) {
    QSqlQuery query;
    query.prepare("UPDATE taches SET titre = :titre, description = :description, date_debut = :date_debut, date_fin = :date_fin, statut = :statut, priorite = :priorite WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":titre", titre);
    query.bindValue(":description", description);
    query.bindValue(":date_debut", dateDebut);
    query.bindValue(":date_fin", dateFin);
    query.bindValue(":statut", statut);
    query.bindValue(":priorite", priorite);

    if (!query.exec()) {
        throw DataException("Erreur lors de la modification de la tâche: " + query.lastError().text().toStdString());
    }
    return true;
}

bool GestionDonnees::supprimerTache(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM taches WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        throw DataException("Erreur lors de la suppression de la tâche: " + query.lastError().text().toStdString());
    }
    return true;
}

QVector<Task> GestionDonnees::afficherListeTaches() {
    QVector<Task> taches;
    QSqlQuery query("SELECT * FROM taches");

    while (query.next()) {
        Task tache(
            query.value("id").toInt(),
            query.value("titre").toString(),
            query.value("description").toString(),
            query.value("date_debut").toDate(),
            query.value("date_fin").toDate(),
            static_cast<Task::Statut>(query.value("statut").toInt()),
            static_cast<Task::Priorite>(query.value("priorite").toInt())
            );
        taches.append(tache);
    }

    if (query.lastError().isValid()) {
        throw DataException("Erreur lors de l'affichage de la liste des tâches: " + query.lastError().text().toStdString());
    }

    return taches;
}

QVector<Task> GestionDonnees::rechercherTache(QString motif) {
    QVector<Task> taches;
    QSqlQuery query;
    query.prepare("SELECT * FROM taches WHERE titre LIKE :motif OR description LIKE :motif");
    query.bindValue(":motif", "%" + motif + "%");

    if (query.exec()) {
        while (query.next()) {
            Task tache(
                query.value("id").toInt(),
                query.value("titre").toString(),
                query.value("description").toString(),
                query.value("date_debut").toDate(),
                query.value("date_fin").toDate(),
                static_cast<Task::Statut>(query.value("statut").toInt()),
                static_cast<Task::Priorite>(query.value("priorite").toInt())
                );
            taches.append(tache);
        }
    } else {
        throw DataException("Erreur lors de la recherche de tâches: " + query.lastError().text().toStdString());
    }

    return taches;
}
