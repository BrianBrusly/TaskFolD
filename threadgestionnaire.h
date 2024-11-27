#ifndef THREADGESTIONNAIRE_H
#define THREADGESTIONNAIRE_H

#include <QThread>
#include <QMutex>
#include <QSemaphore>

class ThreadGestionnaire : public QThread {
    Q_OBJECT

public:
    explicit ThreadGestionnaire(QObject *parent = nullptr); // Constructeur avec un paramètre parent
    ~ThreadGestionnaire(); // Destructeur

protected:
    void run() override; // Méthode run pour exécuter le code du thread

private:
    QMutex mutex; // Mutex pour la synchronisation des threads
    QSemaphore semaphore; // Sémaphore pour la gestion des ressources partagées
};

#endif // THREADGESTIONNAIRE_H
