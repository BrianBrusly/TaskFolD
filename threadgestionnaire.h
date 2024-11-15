#ifndef THREADGESTIONNAIRE_H
#define THREADGESTIONNAIRE_H

#include <QThread>  // Inclusion de la classe QThread de Qt
#include <QMutex>   // Inclusion de la classe QMutex de Qt
#include <QSemaphore>  // Inclusion de la classe QSemaphore de Qt

class ThreadGestionnaire : public QThread  // Déclaration de la classe ThreadGestionnaire héritant de QThread
{
    Q_OBJECT  // Macro de Qt pour la gestion des signaux et des slots

public:
    explicit ThreadGestionnaire(QObject *parent = nullptr);  // Constructeur avec un paramètre parent
    ~ThreadGestionnaire();  // Destructeur

protected:
    void run() override;  // Méthode run pour exécuter le code du thread

private:
    QMutex mutex;  // Mutex pour la synchronisation des threads
    QSemaphore semaphore;  // Sémaphore pour la gestion des ressources partagées
};

#endif // THREADGESTIONNAIRE_H
