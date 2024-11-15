#ifndef MONGESTIONNAIREAPP_H
#define MONGESTIONNAIREAPP_H

#include <QMainWindow>
#include <QVector>
#include <QListWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QMessageBox>
#include <QInputDialog>
#include "task.h"
#include "user.h"

class MonGESTIONNAIREapp : public QMainWindow
{
    Q_OBJECT

public:
    explicit MonGESTIONNAIREapp(QWidget *parent = nullptr);
    ~MonGESTIONNAIREapp();

private slots:
    void ajouterTacheBouton(); // Slot pour ajouter une tâche
    void modifierTacheBouton(); // Slot pour modifier une tâche
    void supprimerTacheBouton(); // Slot pour supprimer une tâche
    void rechercherTacheBouton(); // Slot pour rechercher une tâche
    void connecterUtilisateurBouton(); // Slot pour connecter un utilisateur
    void deconnecterUtilisateurBouton(); // Slot pour déconnecter un utilisateur
    void ajouterUtilisateurBouton(); // Slot pour ajouter un utilisateur
    void modifierUtilisateurBouton(); // Slot pour modifier un utilisateur
    void supprimerUtilisateurBouton(); // Slot pour supprimer un utilisateur

private:
    QListWidget* listeTachesWidget; // Widget de liste pour afficher les tâches
    QListWidget* listeUtilisateursWidget; // Widget de liste pour afficher les utilisateurs
    QPushButton* boutonAjouterTache; // Bouton pour ajouter une tâche
    QPushButton* boutonModifierTache; // Bouton pour modifier une tâche
    QPushButton* boutonSupprimerTache; // Bouton pour supprimer une tâche
    QPushButton* boutonRechercherTache; // Bouton pour rechercher une tâche
    QPushButton* boutonConnecterUtilisateur; // Bouton pour connecter un utilisateur
    QPushButton* boutonDeconnecterUtilisateur; // Bouton pour déconnecter un utilisateur
    QPushButton* boutonAjouterUtilisateur; // Bouton pour ajouter un utilisateur
    QPushButton* boutonModifierUtilisateur; // Bouton pour modifier un utilisateur
    QPushButton* boutonSupprimerUtilisateur; // Bouton pour supprimer un utilisateur
    QLineEdit* entreeTitreTache; // Champ d'entrée pour le titre de la tâche
    QLineEdit* entreeDescriptionTache; // Champ d'entrée pour la description de la tâche
    QLineEdit* entreeEmailUtilisateur; // Champ d'entrée pour l'email de l'utilisateur
    QLineEdit* entreeMotDePasseUtilisateur; // Champ d'entrée pour le mot de passe de l'utilisateur

    // Ajout des champs pour nom et prénom
    QLineEdit* entreeNomUtilisateur;
    QLineEdit* entreePrenomUtilisateur;

    QVector<Task> listeTaches; // Liste des tâches
    QVector<User> listeUtilisateurs; // Liste des utilisateurs
    User utilisateurConnecte; // Utilisateur connecté
    void setupUI(); // Méthode pour configurer l'interface utilisateur
    void actualiserListeTaches(); // Méthode pour actualiser la liste des tâches
    void actualiserListeUtilisateurs(); // Méthode pour actualiser la liste des utilisateurs
    void afficherMessage(QString message);
    void afficherErreur(QString message);
};

#endif // MONGESTIONNAIREAPP_H
