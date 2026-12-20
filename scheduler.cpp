#include "scheduler.h"
#include <QDebug>

Scheduler::Scheduler() : taskSemaphore(1) {}

Scheduler::~Scheduler() {}

void Scheduler::ajouterTache(Task task) {
    QMutexLocker locker(&taskMutex); // Verrouiller le mutex
    tasks.append(task); // Ajouter la tâche au vecteur
}

void Scheduler::demarrer() {
    QVector<QThread*> threads(tasks.size()); // Vecteur de threads

    for (int i = 0; i < tasks.size(); ++i) {
        taskSemaphore.acquire(); // Acquérir le sémaphore

        threads[i] = QThread::create([this, i] { executerTache(i); });
        threads[i]->start(); // Démarrer le thread
    }

    for (int i = 0; i < tasks.size(); ++i) {
        threads[i]->wait(); // Attendre la fin du thread
        delete threads[i]; // Supprimer le thread
    }
}

void Scheduler::executerTache(int taskIndex) {
    QMutexLocker locker(&taskMutex); // Verrouiller le mutex

    if (tasks[taskIndex].getStatut() == Task::Terminee) {
        taskSemaphore.release(); // Rendre la place avant de sortir
        return; // Si la tâche est déjà terminée, sortir
    }

    qDebug() << "Exécution de la tâche:" << tasks[taskIndex].getTitre();
    tasks[taskIndex].setStatut(Task::Terminee); // Marquer la tâche comme terminée

    taskSemaphore.release(); // Libérer le sémaphore
}
