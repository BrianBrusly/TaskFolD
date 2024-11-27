#include "task.h"
#include <QDebug>
#include <QMutex>
#include <QSemaphore>
// Initialisation des variables statiques
QMutex Task::mutex;
QSemaphore Task::semaphore(1);

// Constructeur par défaut
Task::Task() {}

// Constructeur avec paramètres
Task::Task(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Statut statut, Priorite priorite)
    : id(id), titre(titre), description(description), dateDebut(dateDebut), dateFin(dateFin), statut(statut), priorite(priorite) {}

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

void Task::setDateFin(QDate dateFin)  {
    this->dateFin = dateFin;
}

void Task::setStatut(Task::Statut statut) {
    this->statut = statut;
}

void Task::setPriorite(Task::Priorite priorite) {
    this->priorite = priorite;
}
