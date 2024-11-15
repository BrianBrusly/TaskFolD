#include "mongestionnaireapp.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>

MonGESTIONNAIREapp::MonGESTIONNAIREapp(QWidget *parent) :
    QMainWindow(parent),
    listeTachesWidget(new QListWidget(this)),
    listeUtilisateursWidget(new QListWidget(this)),
    boutonAjouterTache(new QPushButton("Ajouter Tâche", this)),
    boutonModifierTache(new QPushButton("Modifier Tâche", this)),
    boutonSupprimerTache(new QPushButton("Supprimer Tâche", this)),
    boutonRechercherTache(new QPushButton("Rechercher Tâche", this)),
    boutonConnecterUtilisateur(new QPushButton("Connecter Utilisateur", this)),
    boutonDeconnecterUtilisateur(new QPushButton("Déconnecter Utilisateur", this)),
    boutonAjouterUtilisateur(new QPushButton("Ajouter Utilisateur", this)),
    boutonModifierUtilisateur(new QPushButton("Modifier Utilisateur", this)),
    boutonSupprimerUtilisateur(new QPushButton("Supprimer Utilisateur", this)),
    entreeTitreTache(new QLineEdit(this)),
    entreeDescriptionTache(new QLineEdit(this)),
    entreeEmailUtilisateur(new QLineEdit(this)),
    entreeMotDePasseUtilisateur(new QLineEdit(this))
{
    setupUI(); // Appel de la méthode pour configurer l'interface utilisateur
}

MonGESTIONNAIREapp::~MonGESTIONNAIREapp()
{
    // Les widgets sont automatiquement supprimés par Qt
}

void MonGESTIONNAIREapp::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout; // Layout vertical principal
    QFormLayout* tachesFormLayout = new QFormLayout; // Layout de formulaire pour les tâches
    QVBoxLayout* tachesLayout = new QVBoxLayout; // Layout vertical pour les tâches
    QVBoxLayout* utilisateursLayout = new QVBoxLayout; // Layout vertical pour les utilisateurs

    tachesFormLayout->addRow("Titre:", entreeTitreTache); // Champ pour le titre de la tâche
    tachesFormLayout->addRow("Description:", entreeDescriptionTache); // Champ pour la description de la tâche

    tachesLayout->addLayout(tachesFormLayout); // Ajout du formulaire au layout des tâches
    tachesLayout->addWidget(listeTachesWidget); // Widget de liste pour afficher les tâches
    tachesLayout->addWidget(boutonAjouterTache); // Bouton pour ajouter une tâche
    tachesLayout->addWidget(boutonModifierTache); // Bouton pour modifier une tâche
    tachesLayout->addWidget(boutonSupprimerTache); // Bouton pour supprimer une tâche
    tachesLayout->addWidget(boutonRechercherTache); // Bouton pour rechercher une tâche

    utilisateursLayout->addWidget(listeUtilisateursWidget); // Widget de liste pour afficher les utilisateurs
    utilisateursLayout->addWidget(boutonAjouterUtilisateur); // Bouton pour ajouter un utilisateur
    utilisateursLayout->addWidget(boutonModifierUtilisateur); // Bouton pour modifier un utilisateur
    utilisateursLayout->addWidget(boutonSupprimerUtilisateur); // Bouton pour supprimer un utilisateur
    utilisateursLayout->addWidget(boutonConnecterUtilisateur); // Bouton pour connecter un utilisateur
    utilisateursLayout->addWidget(boutonDeconnecterUtilisateur); // Bouton pour déconnecter un utilisateur

    mainLayout->addLayout(tachesLayout); // Ajout du layout des tâches au layout principal
    mainLayout->addLayout(utilisateursLayout); // Ajout du layout des utilisateurs au layout principal

    QWidget* centralWidget = new QWidget(this); // Création d'un widget central
    centralWidget->setLayout(mainLayout); // Définition du layout principal pour le widget central
    setCentralWidget(centralWidget); // Définition du widget central comme widget principal de la fenêtre

    // Connexion des boutons aux slots correspondants
    connect(boutonRechercherTache, &QPushButton::clicked, this, &MonGESTIONNAIREapp::rechercherTacheBouton);
    connect(boutonAjouterTache, &QPushButton::clicked, this, &MonGESTIONNAIREapp::ajouterTacheBouton);
    connect(boutonModifierTache, &QPushButton::clicked, this, &MonGESTIONNAIREapp::modifierTacheBouton);
    connect(boutonSupprimerTache, &QPushButton::clicked, this, &MonGESTIONNAIREapp::supprimerTacheBouton);
    connect(boutonConnecterUtilisateur, &QPushButton::clicked, this, &MonGESTIONNAIREapp::connecterUtilisateurBouton);
    connect(boutonDeconnecterUtilisateur, &QPushButton::clicked, this, &MonGESTIONNAIREapp::deconnecterUtilisateurBouton);
    connect(boutonAjouterUtilisateur, &QPushButton::clicked, this, &MonGESTIONNAIREapp::ajouterUtilisateurBouton);
    connect(boutonModifierUtilisateur, &QPushButton::clicked, this, &MonGESTIONNAIREapp::modifierUtilisateurBouton);
    connect(boutonSupprimerUtilisateur, &QPushButton::clicked, this, &MonGESTIONNAIREapp::supprimerUtilisateurBouton);

    actualiserListeTaches(); // Actualisation de la liste des tâches
    actualiserListeUtilisateurs(); // Actualisation de la liste des utilisateurs
}

// Méthode pour actualiser la liste des tâches
void MonGESTIONNAIREapp::actualiserListeTaches()
{
    Task tacheInstance; // Création d'une instance de Task
    listeTaches = tacheInstance.afficherListeTaches(); // Utilisation de l'instance pour appeler afficherListeTaches
    listeTachesWidget->clear(); // Vider le widget de la liste des tâches

    for (const Task& tache : listeTaches) {
        QListWidgetItem* item = new QListWidgetItem(tache.getTitre()); // Créer un nouvel élément de liste pour chaque tâche
        item->setData(Qt::UserRole, tache.getId()); // Stocker l'identifiant de la tâche dans l'élément de liste
        listeTachesWidget->addItem(item); // Ajouter l'élément de liste au widget
    }
}




// Méthode pour actualiser la liste des utilisateurs
void MonGESTIONNAIREapp::actualiserListeUtilisateurs()
{
    listeUtilisateurs = User().afficherListeUtilisateurs();  // Obtenir la liste des utilisateurs depuis la base de données
    listeUtilisateursWidget->clear();  // Vider le widget de la liste des utilisateurs
    for (const User& utilisateur : listeUtilisateurs) {
        QListWidgetItem* item = new QListWidgetItem(utilisateur.getNom());  // Créer un nouvel élément de liste pour chaque utilisateur
        item->setData(Qt::UserRole, utilisateur.getId());  // Stocker l'identifiant de l'utilisateur dans l'élément de liste
        listeUtilisateursWidget->addItem(item);  // Ajouter l'élément de liste au widget
    }
}


// Méthode pour afficher un message à l'utilisateur
void MonGESTIONNAIREapp::afficherMessage(QString message) {
    QMessageBox::information(this, "Information", message); // Affichage d'un message d'information
}

// Méthode pour afficher un message d'erreur
void MonGESTIONNAIREapp::afficherErreur(QString message) {
    QMessageBox::critical(this, "Erreur", message); // Affichage d'un message d'erreur
}

// Slot pour ajouter une tâche
void MonGESTIONNAIREapp::ajouterTacheBouton()
{
    QString titre = entreeTitreTache->text(); // Récupération du titre de la tâche depuis le champ d'entrée
    QString description = entreeDescriptionTache->text(); // Récupération de la description de la tâche depuis le champ d'entrée
    QDate dateDebut = QDate::currentDate(); // Exemple : Date de début
    QDate dateFin = dateDebut.addDays(7); // Exemple : Date de fin (7 jours après la date de début)
    Task::Statut statut = Task::EnAttente; // Exemple : Statut de la tâche par défaut
    Task::Priorite priorite = Task::Moyenne; // Exemple : Priorité de la tâche par défaut

    if (titre.isEmpty() || description.isEmpty()) { // Vérification que les champs ne sont pas vides
        afficherErreur("Le titre et la description de la tâche doivent être remplis."); // Affichage d'un message d'erreur si les champs sont vides
        return;
    }

    // Création d'une instance de Task
    Task nouvelleTache;

    // Ajout de la tâche dans la base de données
    if (nouvelleTache.ajouterTache(-1, titre, description, dateDebut, dateFin, statut, priorite)) { // -1 pour laisser la base de données gérer l'ID automatiquement
        afficherMessage("Tâche ajoutée avec succès."); // Affichage d'un message de succès
        actualiserListeTaches(); // Actualisation de la liste des tâches
    } else {
        afficherErreur("Erreur lors de l'ajout de la tâche."); // Affichage d'un message d'erreur si l'ajout échoue
    }
}



// Slot pour modifier une tâche
void MonGESTIONNAIREapp::modifierTacheBouton()
{
    QListWidgetItem* item = listeTachesWidget->currentItem(); // Récupération de l'élément sélectionné dans la liste des tâches
    if (!item) {
        afficherErreur("Veuillez sélectionner une tâche à modifier."); // Affichage d'un message d'erreur si aucune tâche n'est sélectionnée
        return;
    }

    QString titre = QInputDialog::getText(this, "Modifier Tâche", "Titre:", QLineEdit::Normal, item->text()); // Demande du nouveau titre
    QString description = QInputDialog::getText(this, "Modifier Tâche", "Description:", QLineEdit::Normal); // Demande de la nouvelle description
    QDate dateDebut = QDate::currentDate(); // Exemple : Date de début
    QDate dateFin = dateDebut.addDays(7); // Exemple : Date de fin (7 jours après la date de début)
    Task::Statut statut = Task::EnCours; // Exemple : Statut de la tâche
    Task::Priorite priorite = Task::Moyenne; // Exemple : Priorité de la tâche

    if (titre.isEmpty() || description.isEmpty()) {
        afficherErreur("Le titre et la description doivent être remplis."); // Affichage d'un message d'erreur si les champs sont vides
        return;
    }

    // Création d'une instance de Task
    Task tacheInstance;

    // Mise à jour de la tâche dans la base de données
    int idTache = item->data(Qt::UserRole).toInt(); // Extraction de l'identifiant de la tâche à partir des données de l'élément
    if (tacheInstance.modifierTache(idTache, titre, description, dateDebut, dateFin, statut, priorite)) {
        afficherMessage("Tâche modifiée avec succès."); // Affichage d'un message de succès
        actualiserListeTaches(); // Actualisation de la liste des tâches
    } else {
        afficherErreur("Erreur lors de la modification de la tâche."); // Affichage d'un message d'erreur si la modification échoue
    }
}


// Slot pour supprimer une tâche
void MonGESTIONNAIREapp::supprimerTacheBouton()
{
    QListWidgetItem* item = listeTachesWidget->currentItem();  // Récupération de l'élément sélectionné dans la liste des tâches
    if (!item) {
        afficherErreur("Veuillez sélectionner une tâche à supprimer.");  // Affichage d'un message d'erreur si aucune tâche n'est sélectionnée
        return;
    }

    // Extraction de l'identifiant de la tâche à partir des données de l'élément
    int idTache = item->data(Qt::UserRole).toInt();

    // Création d'une instance de Task
    Task tacheInstance;

    // Suppression de la tâche dans la base de données
    if (tacheInstance.supprimerTache(idTache)) {
        afficherMessage("Tâche supprimée avec succès.");  // Affichage d'un message de succès
        actualiserListeTaches();  // Actualisation de la liste des tâches
    } else {
        afficherErreur("Erreur lors de la suppression de la tâche.");  // Affichage d'un message d'erreur si la suppression échoue
    }
}



// Slot pour rechercher une tâche
void MonGESTIONNAIREapp::rechercherTacheBouton()
{
    QString motif = entreeTitreTache->text(); // Récupération du motif de recherche depuis le champ d'entrée
    QVector<Task> resultats = Task().rechercherTache(motif); // Obtenir les résultats de la recherche depuis la base de données

    listeTachesWidget->clear(); // Vider le widget de la liste des tâches
    for (const Task &tache : resultats) {
        listeTachesWidget->addItem(tache.getTitre()); // Ajouter chaque titre de tâche correspondant à la recherche au widget de la liste des tâches
    }
}

// Slot pour connecter un utilisateur
void MonGESTIONNAIREapp::connecterUtilisateurBouton()
{
    QString email = entreeEmailUtilisateur->text(); // Récupération de l'email de l'utilisateur depuis le champ d'entrée
    QString motDePasse = entreeMotDePasseUtilisateur->text(); // Récupération du mot de passe de l'utilisateur depuis le champ d'entrée

    if (email.isEmpty() || motDePasse.isEmpty()) {
        afficherErreur("L'email et le mot de passe doivent être remplis."); // Affichage d'un message d'erreur si les champs sont vides
        return;
    }

    // Connexion de l'utilisateur
    if (User::connecterUtilisateur(email, motDePasse)) {
        afficherMessage("Utilisateur connecté avec succès."); // Affichage d'un message de succès
    } else {
        afficherErreur("Erreur lors de la connexion de l'utilisateur."); // Affichage d'un message d'erreur si la connexion échoue
    }
}

// Slot pour déconnecter un utilisateur
void MonGESTIONNAIREapp::deconnecterUtilisateurBouton()
{
    // Déconnexion de l'utilisateur
    if (User::deconnecterUtilisateur()) {
        afficherMessage("Utilisateur déconnecté avec succès."); // Affichage d'un message de succès
    } else {
        afficherErreur("Erreur lors de la déconnexion de l'utilisateur."); // Affichage d'un message d'erreur si la déconnexion échoue
    }
}

// Slot pour ajouter un utilisateur
void MonGESTIONNAIREapp::ajouterUtilisateurBouton()
{
    int id = QInputDialog::getInt(this, "Ajouter Utilisateur", "ID:"); // Demande de l'ID
    QString nom = QInputDialog::getText(this, "Ajouter Utilisateur", "Nom:"); // Demande du nom
    QString prenom = QInputDialog::getText(this, "Ajouter Utilisateur", "Prénom:"); // Demande du prénom
    QString email = QInputDialog::getText(this, "Ajouter Utilisateur", "Email:"); // Demande de l'email
    QString motDePasse = QInputDialog::getText(this, "Ajouter Utilisateur", "Mot de Passe:", QLineEdit::Password); // Demande du mot de passe

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || motDePasse.isEmpty()) {
        afficherErreur("Tous les champs doivent être remplis."); // Affichage d'un message d'erreur si les champs sont vides
        return;
    }

    // Création d'une instance de User
    User utilisateurInstance;

    // Ajout de l'utilisateur dans la base de données
    if (utilisateurInstance.ajouterUtilisateur(id, nom, prenom, email, motDePasse)) {
        afficherMessage("Utilisateur ajouté avec succès."); // Affichage d'un message de succès
        actualiserListeUtilisateurs(); // Actualisation de la liste des utilisateurs
    } else {
        afficherErreur("Erreur lors de l'ajout de l'utilisateur."); // Affichage d'un message d'erreur si l'ajout échoue
    }
}



// Slot pour modifier un utilisateur
void MonGESTIONNAIREapp::modifierUtilisateurBouton()
{
    QListWidgetItem* item = listeUtilisateursWidget->currentItem(); // Récupération de l'élément sélectionné dans la liste des utilisateurs
    if (!item) {
        afficherErreur("Veuillez sélectionner un utilisateur à modifier."); // Affichage d'un message d'erreur si aucun utilisateur n'est sélectionné
        return;
    }

    int idUtilisateur = item->data(Qt::UserRole).toInt(); // Extraction de l'identifiant de l'utilisateur à partir des données de l'élément
    QString nom = QInputDialog::getText(this, "Modifier Utilisateur", "Nom:"); // Demande du nom
    QString prenom = QInputDialog::getText(this, "Modifier Utilisateur", "Prénom:"); // Demande du prénom
    QString email = QInputDialog::getText(this, "Modifier Utilisateur", "Email:", QLineEdit::Normal, item->text()); // Demande du nouvel email
    QString motDePasse = QInputDialog::getText(this, "Modifier Utilisateur", "Mot de passe:", QLineEdit::Password); // Demande du nouveau mot de passe

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || motDePasse.isEmpty()) {
        afficherErreur("Tous les champs doivent être remplis."); // Affichage d'un message d'erreur si les champs sont vides
        return;
    }

    // Création d'une instance de User
    User utilisateurInstance;

    // Mise à jour de l'utilisateur dans la base de données
    if (utilisateurInstance.modifierUtilisateur(idUtilisateur, nom, prenom, email, motDePasse)) {
        afficherMessage("Utilisateur modifié avec succès."); // Affichage d'un message de succès
        actualiserListeUtilisateurs(); // Actualisation de la liste des utilisateurs
    } else {
        afficherErreur("Erreur lors de la modification de l'utilisateur."); // Affichage d'un message d'erreur si la modification échoue
    }
}



// Slot pour supprimer un utilisateur
void MonGESTIONNAIREapp::supprimerUtilisateurBouton()
{
    QListWidgetItem* item = listeUtilisateursWidget->currentItem(); // Récupération de l'élément sélectionné dans la liste des utilisateurs
    if (!item) {
        afficherErreur("Veuillez sélectionner un utilisateur à supprimer."); // Affichage d'un message d'erreur si aucun utilisateur n'est sélectionné
        return;
    }

    // Création d'une instance de User
    User utilisateurInstance;

    // Suppression de l'utilisateur dans la base de données
    int idUtilisateur = item->data(Qt::UserRole).toInt(); // Extraction de l'identifiant de l'utilisateur à partir des données de l'élément
    if (utilisateurInstance.supprimerUtilisateur(idUtilisateur)) {
        afficherMessage("Utilisateur supprimé avec succès."); // Affichage d'un message de succès
        actualiserListeUtilisateurs(); // Actualisation de la liste des utilisateurs
    } else {
        afficherErreur("Erreur lors de la suppression de l'utilisateur."); // Affichage d'un message d'erreur si la suppression échoue
    }
}
