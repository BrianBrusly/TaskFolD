// Essais sans interface : base SQLite, mots de passe et ordonnanceur
#include <QCoreApplication>
#include <QFile>
#include <QDebug>
#include "gestiondonnees.h"
#include "user.h"
#include "scheduler.h"
static int echecs = 0;
#define VERIFIE(c) do { if (!(c)) { qWarning() << "ÉCHEC" << #c; ++echecs; } else qInfo() << "ok" << #c; } while (0)
int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);
    QFile::remove("gestionapp.db");
    {
        GestionDonnees g;
        VERIFIE(g.ajouterTache(-1, "Rapport", "Rédiger", QDate(2024,11,20), QDate(2024,11,27), Task::EnAttente, Task::Elevee));
        VERIFIE(g.ajouterTache(-1, "Soutenance", "Préparer", QDate(2024,11,28), QDate(2024,11,30), Task::EnAttente, Task::Moyenne));
        auto t = g.afficherListeTaches();
        VERIFIE(t.size() == 2 && t[0].getId() == 1 && t[1].getId() == 2);
        VERIFIE(t[0].getDateFin() == QDate(2024,11,27));
        VERIFIE(g.rechercherTache("Soutenance").size() == 1);
        VERIFIE(g.modifierTache(1, "Rapport final", "Relire", QDate(2024,11,20), QDate(2024,11,28), Task::EnCours, Task::Elevee));
        VERIFIE(g.afficherListeTaches()[0].getTitre() == "Rapport final");
        VERIFIE(g.supprimerTache(2) && g.afficherListeTaches().size() == 1);
        VERIFIE(g.ajouterUtilisateur(-1, "Doe", "Ana", "ana@exemple.org", "secret123"));
        auto u = g.afficherListeUtilisateurs();
        VERIFIE(u.size() == 1 && u[0].getMotDePasse() != "secret123" && User::verifierMotDePasse("secret123", u[0].getMotDePasse()));
    }
    { GestionDonnees g2; VERIFIE(g2.afficherListeTaches().size() == 1); } // la base survit à la fermeture
    VERIFIE(User::ajouterUtilisateur("Doe", "Ana", "ana@exemple.org", "secret123"));
    VERIFIE(User::connecterUtilisateur("ana@exemple.org", "secret123"));
    VERIFIE(!User::connecterUtilisateur("ana@exemple.org", "mauvais"));
    VERIFIE(User::hacherMotDePasse("x") != User::hacherMotDePasse("x")); // sel différent à chaque fois
    VERIFIE(!User::verifierMotDePasse("x", "pas-une-empreinte"));
    Scheduler s; for (int i = 1; i <= 5; ++i) s.ajouterTache(Task(i, QString("T%1").arg(i), "", QDate(), QDate(), i == 3 ? Task::Terminee : Task::EnAttente, Task::Faible));
    s.demarrer(); VERIFIE(true); // aucune attente sans fin, même avec une tâche déjà terminée
    qInfo() << (echecs ? "ÉCHECS" : "TOUT EST BON") << echecs;
    return echecs;
}
