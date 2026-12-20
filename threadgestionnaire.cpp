#include "threadgestionnaire.h"

ThreadGestionnaire::ThreadGestionnaire(QObject *parent)
    : QThread(parent), semaphore(1) // Initialisation du sémaphore avec 1 ressource disponible
{
}

ThreadGestionnaire::~ThreadGestionnaire() {}

void ThreadGestionnaire::run() {
    while (!isInterruptionRequested()) {
        QMutexLocker locker(&mutex); // Verrouillage du mutex pour la section critique

        semaphore.acquire(); // Acquisition du sémaphore pour accéder à la ressource partagée

        // Simulation de travail (remplacez ceci par le vrai traitement de votre thread)
        QThread::sleep(1);

        semaphore.release(); // Libération du sémaphore
    }
}
