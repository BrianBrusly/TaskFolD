#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <QMutex>
#include <QSemaphore>
#include <QThread>
#include <QVector>
#include "task.h"

class Scheduler {
public:
    Scheduler(); // Constructeur
    ~Scheduler(); // Destructeur

    void ajouterTache(Task task); // Méthode pour ajouter une tâche
    void demarrer(); // Méthode pour démarrer l'exécution des tâches

private:
    QVector<Task> tasks; // Vecteur de tâches
    QMutex taskMutex; // Mutex pour la synchronisation des tâches
    QSemaphore taskSemaphore; // Sémaphore pour la gestion des tâches

    void executerTache(int taskIndex); // Méthode pour exécuter une tâche
};
#endif // SCHEDULER_H
