#include "task.h"
#include <QDate>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

// Constructeur par défaut
Task::Task() {}

// Constructeur avec paramètres
Task::Task(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Statut statut, Priorite priorite)
    : id(id), titre(titre), description(description), dateDebut(dateDebut), dateFin(dateFin), statut(statut), priorite(priorite) {
    // Connexion à la base de données SQLite
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("mongestionnaireapp.db");

    if (db.open()) {
        qDebug() << "Connexion réussie";
    } else {
        qDebug() << "Erreur de connexion" << db.lastError().text();
    }
}

// Getters
int Task::getId() const {
    return id;
}

QString Task::getTitre() const {
    return titre;
}

QString Task::getDescription() const {
    return description;
}

QDate Task::getDateDebut() const {
    return dateDebut;
}

QDate Task::getDateFin() const {
    return dateFin;
}

Task::Statut Task::getStatut() const {
    return statut;
}

Task::Priorite Task::getPriorite() const {
    return priorite;
}

// Setters
void Task::setId(int id) {
    this->id = id;
}

void Task::setTitre(QString titre) {
    this->titre = titre;
}

void Task::setDescription(QString description) {
    this->description = description;
}

void Task::setDateDebut(QDate dateDebut) {
    this->dateDebut = dateDebut;
}

void Task::setDateFin(QDate dateFin) {
    this->dateFin = dateFin;
}

void Task::setStatut(Task::Statut statut) {
    this->statut = statut;
}

void Task::setPriorite(Task::Priorite priorite) {
    this->priorite = priorite;
}

// Méthode pour obtenir une chaîne de caractères représentant le statut
QString Task::getStatutString() const {
    switch (statut) {
    case Statut::EnAttente:
        return "En attente";
    case Statut::EnCours:
        return "En cours";
    case Statut::Terminee:
        return "Terminée";
    case Statut::Annulee:
        return "Annulée";
    default:
        return "Inconnu";
    }
}

// Méthode pour obtenir une chaîne de caractères représentant la priorité
QString Task::getPrioriteString() const {
    switch (priorite) {
    case Priorite::Faible:
        return "Faible";
    case Priorite::Moyenne:
        return "Moyenne";
    case Priorite::Elevee:
        return "Élevée";
    default:
        return "Inconnue";
    }
}

// Méthode pour ajouter une tâche dans la base de données
bool Task::ajouterTache(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Statut statut, Priorite priorite) {
    QSqlQuery query;
    query.prepare("INSERT INTO taches (id, titre, description, date_debut, date_fin, statut, priorite) VALUES (:id, :titre, :description, :date_debut, :date_fin, :statut, :priorite)");
    query.bindValue(":id", id);
    query.bindValue(":titre", titre);
    query.bindValue(":description", description);
    query.bindValue(":date_debut", dateDebut);
    query.bindValue(":date_fin", dateFin);
    query.bindValue(":statut", statut);
    query.bindValue(":priorite", priorite);
    return query.exec();
}

// Méthode pour modifier une tâche dans la base de données
bool Task::modifierTache(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Statut statut, Priorite priorite) {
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
        qDebug() << "Erreur modification tâche : " << query.lastError().text();
        return false;
    }

    return true;
}

// Méthode pour supprimer une tâche de la base de données
bool Task::supprimerTache(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM taches WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Erreur suppression tâche : " << query.lastError().text();
        return false;
    }

    return true;
}

// Méthode pour afficher la liste des tâches depuis la base de données
QVector<Task> Task::afficherListeTaches() {
    QVector<Task> taches;
    QSqlQuery query("SELECT * FROM taches");

    while (query.next()) {
        Task tache;
        tache.setId(query.value("id").toInt());
        tache.setTitre(query.value("titre").toString());
        tache.setDescription(query.value("description").toString());
        tache.setDateDebut(query.value("date_debut").toDate());
        tache.setDateFin(query.value("date_fin").toDate());
        tache.setStatut(static_cast<Statut>(query.value("statut").toInt()));
        tache.setPriorite(static_cast<Priorite>(query.value("priorite").toInt()));

        taches.append(tache);
    }

    return taches;
}

// Méthode pour rechercher des tâches dans la base de données
QVector<Task> Task::rechercherTache(QString motif) {
    QVector<Task> taches;
    QSqlQuery query;
    query.prepare("SELECT * FROM taches WHERE titre LIKE :motif OR description LIKE :motif");
    query.bindValue(":motif", "%" + motif + "%");

    if (query.exec()) {
        while (query.next()) {
            Task tache;
            tache.setId(query.value("id").toInt());
            tache.setTitre(query.value("titre").toString());
            tache.setDescription(query.value("description").toString());
            tache.setDateDebut(query.value("date_debut").toDate());
            tache.setDateFin(query.value("date_fin").toDate());
            tache.setStatut(static_cast<Statut>(query.value("statut").toInt()));
            tache.setPriorite(static_cast<Priorite>(query.value("priorite").toInt()));

            taches.append(tache);
        }
    } else {
        qDebug() << "Erreur recherche tâche : " << query.lastError().text();
    }

    return taches;
}

// Méthode pour changer le statut d'une tâche dans la base de données
bool Task::changerStatutTache(int id, Statut nouveauStatut) {
    QSqlQuery query;
    query.prepare("UPDATE taches SET statut = :statut WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":statut", nouveauStatut);

    if (!query.exec()) {
        qDebug() << "Erreur changement statut tâche : " << query.lastError().text();
        return false;
    }

    return true;
}

// Méthode pour changer la priorité d'une tâche dans la base de données
bool Task::changerPrioriteTache(int id, Priorite nouvellePriorite) {
    QSqlQuery query;
    query.prepare("UPDATE taches SET priorite = :priorite WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":priorite", nouvellePriorite);

    if (!query.exec()) {
        qDebug() << "Erreur changement priorité tâche : " << query.lastError().text();
        return false;
    }

    return true;
}
