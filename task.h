#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QDate>
#include <QMutex>
#include <QSemaphore>

class Task {
public:
    enum Priorite { Faible, Moyenne, Elevee };
    enum Statut { EnAttente, EnCours, Terminee, Annulee };

    Task(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Statut statut, Priorite priorite);
    Task();

    // Getters et Setters
    void setId(int id);
    int getId() const;
    void setTitre(QString titre);
    QString getTitre() const;
    void setDescription(QString description);
    QString getDescription() const;
    void setDateDebut(QDate dateDebut);
    QDate getDateDebut() const;
    void setDateFin(QDate dateFin); // Vérifiez que cette ligne existe
    QDate getDateFin() const;
    void setStatut(Statut statut);
    Statut getStatut() const;
    void setPriorite(Priorite priorite);
    Priorite getPriorite() const;

private:
    int id;
    QString titre;
    QString description;
    QDate dateDebut;
    QDate dateFin;
    Statut statut;
    Priorite priorite;

    static QMutex mutex;
    static QSemaphore semaphore;
};

#endif // TASK_H
