#ifndef TASK_H
#define TASK_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QDate>



class Task {
public:

    enum Priorite{
        Faible,
        Moyenne,
        Elevee
    };
    enum Statut{
        EnAttente,
        EnCours,
        Terminee,
        Annulee
    };

    Task(int id,
         QString titre,
         QString description,
         QDate dateDebut,
         QDate dateFin,
         Statut statut,
         Priorite priorite);

    //Methodes

    void setId(int id);
    int getId() const;

    void setTitre(QString titre);
    QString getTitre() const;

    void setDescription(QString description);
    QString getDescription() const;

    void setDateDebut( QDate dateDebut);
    QDate getDateDebut() const;

    void setDateFin( QDate dateFin);
    QDate getDateFin() const;

    void setStatut(Statut statut);
    Statut getStatut() const;

    void setPriorite(Priorite priorite);
    Priorite getPriorite() const;

// Methodes pour transfomer les enumerations en chaines de caractères
    QString getStatutString() const;

    QString getPrioriteString() const;

// Methodes de gestion de taches
    bool ajouterTache(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Statut statut, Priorite priorite);

    bool modifierTache(int id, QString titre, QString description, QDate dateDebut, QDate dateFin, Statut statut, Priorite priorite);

    bool supprimerTache(int id);

    bool changerStatutTache(int id, Statut nouveauStatut);

    bool changerPrioriteTache(int id, Priorite nouvellePriorite);

    QVector<Task> afficherListeTaches();

    QVector<Task> rechercherTache(QString motif);

    Task();

private:
    int id;
    QString titre;
    QString description;
    QDate dateDebut;
    QDate dateFin;
    Statut statut;
    Priorite priorite;
};

#endif // TASK_H
