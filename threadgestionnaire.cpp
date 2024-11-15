#include "threadgestionnaire.h"  // Inclusion du fichier d'en-tête de la classe ThreadGestionnaire

ThreadGestionnaire::ThreadGestionnaire(QObject *parent)
    : QThread(parent), semaphore(1)  // Initialisation du sémaphore avec 1 ressource disponible
{
}

ThreadGestionnaire::~ThreadGestionnaire()
{
    // Destructeur
}

void ThreadGestionnaire::run()
{
    while (true) {
        QMutexLocker locker(&mutex);  // Verrouillage du mutex pour la section critique

        // Code sécurisé par mutex
        // Par exemple, accéder à une ressource partagée

        semaphore.acquire();  // Acquisition du sémaphore pour accéder à la ressource partagée

        // Code géré par sémaphore
        // Par exemple, accès exclusif à une section du code

        // Simulation de travail (remplacez ceci par le vrai traitement de votre thread)
        QThread::sleep(1);

        semaphore.release();  // Libération du sémaphore
    }
}
