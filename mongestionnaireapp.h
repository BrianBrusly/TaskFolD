#ifndef MONGESTIONNAIREAPP_H
#define MONGESTIONNAIREAPP_H

#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QTabWidget>
#include <QSettings>
#include <QVector>
#include "task.h"
#include "user.h"
#include "gestiondonnees.h"

class MonGESTIONNAIREapp : public QMainWindow {
    Q_OBJECT

public:
    explicit MonGESTIONNAIREapp(QWidget *parent = nullptr);
    ~MonGESTIONNAIREapp();

private slots:
    void seConnecter(); // Méthode pour gérer la connexion d'un utilisateur
    void sInscrire(); // Méthode pour gérer l'inscription d'un nouvel utilisateur
    void seDeconnecter(); // Méthode pour gérer la déconnexion de l'utilisateur
    void ouvrirFenetreMonCompte(); // Méthode pour ouvrir la fenêtre de gestion des paramètres utilisateur

    void ajouterTacheBouton(); // Slot pour ajouter une tâche
    void modifierTacheBouton(); // Slot pour modifier une tâche
    void supprimerTacheBouton(); // Slot pour supprimer une tâche
    void rechercherTacheBouton(); // Slot pour rechercher une tâche

    void ajouterUtilisateurBouton(); // Slot pour ajouter un utilisateur
    void modifierUtilisateurBouton(); // Slot pour modifier un utilisateur
    void supprimerUtilisateurBouton(); // Slot pour supprimer un utilisateur

    void actualiserListeTaches(); // Méthode pour actualiser la liste des tâches
    void actualiserListeUtilisateurs(); // Méthode pour actualiser la liste des utilisateurs

private:
    void setupUI(); // Méthode pour configurer l'interface utilisateur
    void ajouterOngletsApresConnexion(); // Méthode pour ajouter les onglets après connexion réussie ou reconnexion
    void ajusterTailleBouton(QPushButton *bouton); // Méthode pour ajuster la taille des boutons

    void afficherMessage(QString message); // Méthode pour afficher un message à l'utilisateur
    void afficherErreur(QString message); // Méthode pour afficher un message d'erreur

    // Widgets de l'interface utilisateur
    QListWidget *listeTachesWidget;
    QListWidget *listeUtilisateursWidget;
    QPushButton *boutonAjouterTache;
    QPushButton *boutonModifierTache;
    QPushButton *boutonSupprimerTache;
    QPushButton *boutonRechercherTache;
    QPushButton *boutonAjouterUtilisateur;
    QPushButton *boutonModifierUtilisateur;
    QPushButton *boutonSupprimerUtilisateur;
    QPushButton *boutonMonCompte; // Nouveau bouton pour accéder aux paramètres utilisateur
    QPushButton *boutonDeconnexion; // Nouveau bouton pour se déconnecter
    QLineEdit *entreeTitreTache;
    QLineEdit *entreeDescriptionTache;
    QLineEdit *entreeEmailUtilisateur;
    QLineEdit *entreeMotDePasseUtilisateur;
    QLineEdit *entreeDateDebutTache; // Champ pour la date de début
    QLineEdit *entreeDateFinTache; // Champ pour la date de fin

    QTabWidget *tabWidget;
    QWidget *tabTaches;
    QWidget *tabUtilisateurs;
    QWidget *tabConnexion;

    QVector<Task> listeTaches; // Liste des tâches
    QVector<User> listeUtilisateurs; // Liste des utilisateurs
    GestionDonnees gestionDonnees; // Instance pour gérer les données
};

#endif // MONGESTIONNAIREAPP_H
