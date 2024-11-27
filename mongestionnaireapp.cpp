#include "mongestionnaireapp.h"
#include <QFormLayout>
#include <QLabel>
#include <QInputDialog>
#include <QMessageBox>
#include <QSettings> // Pour la persistance des utilisateurs connectés
#include <QDebug>
#include "gestionException.h"
#include "gestiondonnees.h"
#include "user.h"

// Constructeur de la classe MonGESTIONNAIREapp
MonGESTIONNAIREapp::MonGESTIONNAIREapp(QWidget *parent) :
    QMainWindow(parent),
    listeTachesWidget(new QListWidget(this)),
    listeUtilisateursWidget(new QListWidget(this)),
    boutonAjouterTache(new QPushButton("Ajouter Tâche", this)),
    boutonModifierTache(new QPushButton("Modifier Tâche", this)),
    boutonSupprimerTache(new QPushButton("Supprimer Tâche", this)),
    boutonRechercherTache(new QPushButton("Rechercher Tâche", this)),
    boutonAjouterUtilisateur(new QPushButton("Ajouter Utilisateur", this)),
    boutonModifierUtilisateur(new QPushButton("Modifier Utilisateur", this)),
    boutonSupprimerUtilisateur(new QPushButton("Supprimer Utilisateur", this)),
    boutonMonCompte(new QPushButton("Mon Compte", this)), // Nouveau bouton pour accéder aux paramètres utilisateur
    boutonDeconnexion(new QPushButton("Se Déconnecter", this)), // Nouveau bouton pour se déconnecter
    entreeTitreTache(new QLineEdit(this)),
    entreeDescriptionTache(new QLineEdit(this)),
    entreeEmailUtilisateur(new QLineEdit(this)),
    entreeMotDePasseUtilisateur(new QLineEdit(this)),
    entreeDateDebutTache(new QLineEdit(this)), // Initialisation du champ pour la date de début
    entreeDateFinTache(new QLineEdit(this)), // Initialisation du champ pour la date de fin
    tabWidget(new QTabWidget(this)),
    tabTaches(new QWidget(this)),
    tabUtilisateurs(new QWidget(this)),
    tabConnexion(new QWidget(this))
{
    setWindowTitle("TAskFolD"); // Définir le titre de la fenêtre
    setupUI(); // Appel de la méthode pour configurer l'interface utilisateur

    // Vérifier si un utilisateur est resté connecté lors de la fermeture de l'application
    QSettings settings("MyCompany", "TAskFolD");
    if (settings.contains("user/email")) {
        QString email = settings.value("user/email").toString();
        QString motDePasse = settings.value("user/motDePasse").toString();
        if (User::connecterUtilisateur(email, motDePasse)) {
            afficherMessage("Reconnexion réussie");
            ajouterOngletsApresConnexion(); // Ajoute les onglets après une reconnexion réussie
        }
    }
}

MonGESTIONNAIREapp::~MonGESTIONNAIREapp() {}

// Méthode pour configurer l'interface utilisateur

void MonGESTIONNAIREapp::setupUI() {
    // Créer un QLabel pour le titre
    QLabel* titleLabel = new QLabel("TAskFolD", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(20); // Taille de la police
    titleFont.setBold(true); // Police en gras
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter); // Centrer le texte

    setCentralWidget(tabWidget);
    setWindowTitle("TAskFolD");
    setMinimumSize(800, 600);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Configuration de l'onglet de connexion
    QVBoxLayout* layoutConnexion = new QVBoxLayout;
    QLabel* labelEmail = new QLabel("Email:", this);
    QLabel* labelMotDePasse = new QLabel("Mot de passe:", this);
    QPushButton* boutonSeConnecter = new QPushButton("Se connecter", this);
    QPushButton* boutonSInscrire = new QPushButton("S'enregistrer", this);

    layoutConnexion->addWidget(labelEmail);
    layoutConnexion->addWidget(entreeEmailUtilisateur);
    layoutConnexion->addWidget(labelMotDePasse);
    layoutConnexion->addWidget(entreeMotDePasseUtilisateur);
    layoutConnexion->addWidget(boutonSeConnecter);
    layoutConnexion->addWidget(boutonSInscrire);
    tabConnexion->setLayout(layoutConnexion);

    connect(boutonSeConnecter, &QPushButton::clicked, this, &MonGESTIONNAIREapp::seConnecter);
    connect(boutonSInscrire, &QPushButton::clicked, this, &MonGESTIONNAIREapp::sInscrire);

    // Ajuster la taille des boutons en fonction du texte
    ajusterTailleBouton(boutonSeConnecter);
    ajusterTailleBouton(boutonSInscrire);

    // Ajout de l'onglet de connexion seulement au démarrage
    tabWidget->addTab(tabConnexion, "Connexion");

    // Configuration de l'onglet de gestion des tâches (ne pas ajouter au démarrage)
    QVBoxLayout* tachesLayout = new QVBoxLayout;
    tachesLayout->addWidget(new QLabel("Titre de la tâche:", this));
    tachesLayout->addWidget(entreeTitreTache);
    tachesLayout->addWidget(new QLabel("Description de la tâche:", this));
    tachesLayout->addWidget(entreeDescriptionTache);
    tachesLayout->addWidget(new QLabel("Date de début (dd-MM-yyyy):", this));
    tachesLayout->addWidget(entreeDateDebutTache);
    tachesLayout->addWidget(new QLabel("Date de fin (dd-MM-yyyy):", this));
    tachesLayout->addWidget(entreeDateFinTache);
    tachesLayout->addWidget(boutonAjouterTache);
    tachesLayout->addWidget(boutonModifierTache);
    tachesLayout->addWidget(boutonSupprimerTache);
    tachesLayout->addWidget(boutonRechercherTache);
    tachesLayout->addWidget(listeTachesWidget);
    tachesLayout->addWidget(boutonMonCompte);
    tachesLayout->addWidget(boutonDeconnexion);
    tabTaches->setLayout(tachesLayout);

    // Ajuster la taille des boutons en fonction du texte
    ajusterTailleBouton(boutonAjouterTache);
    ajusterTailleBouton(boutonModifierTache);
    ajusterTailleBouton(boutonSupprimerTache);
    ajusterTailleBouton(boutonRechercherTache);
    ajusterTailleBouton(boutonMonCompte);
    ajusterTailleBouton(boutonDeconnexion);

    boutonAjouterTache->setStyleSheet("background-color: #4CAF50; color: white;");
    boutonModifierTache->setStyleSheet("background-color: #FF9800; color: white;");
    boutonSupprimerTache->setStyleSheet("background-color: #F44336; color: white;");
    boutonRechercherTache->setStyleSheet("background-color: #2196F3; color: white;");
    boutonMonCompte->setStyleSheet("background-color: #607D8B; color: white;");
    boutonDeconnexion->setStyleSheet("background-color: #9E9E9E; color: white;");

    connect(boutonRechercherTache, &QPushButton::clicked, this, &MonGESTIONNAIREapp::rechercherTacheBouton);
    connect(boutonAjouterTache, &QPushButton::clicked, this, &MonGESTIONNAIREapp::ajouterTacheBouton);
    connect(boutonModifierTache, &QPushButton::clicked, this, &MonGESTIONNAIREapp::modifierTacheBouton);
    connect(boutonSupprimerTache, &QPushButton::clicked, this, &MonGESTIONNAIREapp::supprimerTacheBouton);
    connect(boutonMonCompte, &QPushButton::clicked, this, &MonGESTIONNAIREapp::ouvrirFenetreMonCompte);
    connect(boutonDeconnexion, &QPushButton::clicked, this, &MonGESTIONNAIREapp::seDeconnecter);

    QVBoxLayout* utilisateursLayout = new QVBoxLayout;
    utilisateursLayout->addWidget(listeUtilisateursWidget);
    utilisateursLayout->addWidget(boutonAjouterUtilisateur);
    utilisateursLayout->addWidget(boutonModifierUtilisateur);
    utilisateursLayout->addWidget(boutonSupprimerUtilisateur);
    tabUtilisateurs->setLayout(utilisateursLayout);

    connect(boutonAjouterUtilisateur, &QPushButton::clicked, this, &MonGESTIONNAIREapp::ajouterUtilisateurBouton);
    connect(boutonModifierUtilisateur, &QPushButton::clicked, this, &MonGESTIONNAIREapp::modifierUtilisateurBouton);
    connect(boutonSupprimerUtilisateur, &QPushButton::clicked, this, &MonGESTIONNAIREapp::supprimerUtilisateurBouton);

    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(tabWidget);

    QWidget* centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);
}

// Méthode pour ajuster la taille des boutons en fonction du texte

void MonGESTIONNAIREapp::ajusterTailleBouton(QPushButton* bouton) {
    QFontMetrics fm(bouton->font());
    int width = fm.horizontalAdvance(bouton->text()) + 20; // Ajout d'une marge de 20 pixels
    int height = fm.height() + 10; // Ajout d'une marge de 10 pixels
    bouton->setFixedSize(width, height);
}




// Méthode pour gérer la connexion d'un utilisateur
void MonGESTIONNAIREapp::seConnecter() {
    QString email = entreeEmailUtilisateur->text();
    QString motDePasse = entreeMotDePasseUtilisateur->text();

    if (User::connecterUtilisateur(email, motDePasse)) {
        afficherMessage("Connexion réussie");

        // Enregistrer les informations de connexion pour persistance
        QSettings settings("MyCompany", "TAskFolD");
        settings.setValue("user/email", email);
        settings.setValue("user/motDePasse", motDePasse);

        ajouterOngletsApresConnexion(); // Ajouter les onglets après une connexion réussie
    } else {
        afficherErreur("Échec de la connexion. Veuillez vérifier vos informations.");
    }
}

// Méthode pour ajouter les onglets après connexion réussie ou reconnexion
void MonGESTIONNAIREapp::ajouterOngletsApresConnexion() {
    qDebug() << "Utilisateur connecté avec succès : " << User::utilisateurConnecte.getNom();

    // Ajouter l'onglet Tâches après connexion réussie
    if (tabWidget->indexOf(tabTaches) == -1) {
        tabWidget->addTab(tabTaches, "Tâches");
        qDebug() << "Onglet Tâches ajouté.";
    }

    // Ajouter l'onglet Utilisateurs uniquement pour les administrateurs
    if (User::utilisateurConnecte.getRole() == User::Admin) {
        if (tabWidget->indexOf(tabUtilisateurs) == -1) {
            tabWidget->addTab(tabUtilisateurs, "Utilisateurs");
            qDebug() << "Onglet Utilisateurs ajouté.";
        }
    }

    tabWidget->setCurrentWidget(tabTaches); // Changer l'onglet courant à "Tâches" après la connexion
}

// Méthode pour gérer l'inscription d'un nouvel utilisateur
void MonGESTIONNAIREapp::sInscrire() {
    QString nom = QInputDialog::getText(this, "S'enregistrer", "Nom:");
    QString prenom = QInputDialog::getText(this, "S'enregistrer", "Prénom:");
    QString email = QInputDialog::getText(this, "S'enregistrer", "Email:");
    QString motDePasse = QInputDialog::getText(this, "S'enregistrer", "Mot de passe:", QLineEdit::Password);

    if (!nom.isEmpty() && !prenom.isEmpty() && !email.isEmpty() && !motDePasse.isEmpty()) {
        if (User::ajouterUtilisateur(nom, prenom, email, motDePasse, User::Utilisateur)) {
            afficherMessage("Enregistrement réussi. Vous pouvez maintenant vous connecter.");
        } else {
            afficherErreur("Échec de l'enregistrement. L'email existe déjà.");
        }
    } else {
        afficherErreur("Veuillez remplir tous les champs.");
    }
}

// Méthode pour actualiser la liste des tâches
void MonGESTIONNAIREapp::actualiserListeTaches() {
    try {
        listeTaches = gestionDonnees.afficherListeTaches(); // Obtenir la liste des tâches depuis la base de données
        listeTachesWidget->clear(); // Vider le widget de la liste des tâches

        for (const Task& tache : listeTaches) {
            QListWidgetItem* item = new QListWidgetItem(tache.getTitre()); // Créer un nouvel élément de liste pour chaque tâche
            item->setData(Qt::UserRole, tache.getId()); // Stocker l'identifiant de la tâche dans l'élément de liste
            listeTachesWidget->addItem(item); // Ajouter l'élément de liste au widget
        }
    } catch (const DataException& e) {
        afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
    }
}

// Méthode pour actualiser la liste des utilisateurs
void MonGESTIONNAIREapp::actualiserListeUtilisateurs() {
    try {
        listeUtilisateurs = gestionDonnees.afficherListeUtilisateurs(); // Obtenir la liste des utilisateurs depuis la base de données
        listeUtilisateursWidget->clear(); // Vider le widget de la liste des utilisateurs

        for (const User& utilisateur : listeUtilisateurs) {
            QListWidgetItem* item = new QListWidgetItem(utilisateur.getNom()); // Créer un nouvel élément de liste pour chaque utilisateur
            item->setData(Qt::UserRole, utilisateur.getId()); // Stocker l'identifiant de l'utilisateur dans l'élément de liste
            listeUtilisateursWidget->addItem(item); // Ajouter l'élément de liste au widget
        }
    } catch (const DataException& e) {
        afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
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
void MonGESTIONNAIREapp::ajouterTacheBouton() {
    QString titre = entreeTitreTache->text(); // Récupération du titre de la tâche depuis le champ d'entrée
    QString description = entreeDescriptionTache->text(); // Récupération de la description de la tâche depuis le champ d'entrée
    QString dateDebutStr = entreeDateDebutTache->text(); // Récupération de la date de début depuis le champ d'entrée
    QString dateFinStr = entreeDateFinTache->text(); // Récupération de la date de fin depuis le champ d'entrée

    QDate dateDebut = QDate::fromString(dateDebutStr, "dd-MM-yyyy"); // Conversion de la chaîne en QDate
    QDate dateFin = QDate::fromString(dateFinStr, "dd-MM-yyyy"); // Conversion de la chaîne en QDate

    Task::Statut statut = Task::EnAttente; // Statut de la tâche par défaut
    Task::Priorite priorite = Task::Moyenne; // Priorité de la tâche par défaut

    if (titre.isEmpty() || description.isEmpty() || !dateDebut.isValid() || !dateFin.isValid()) { // Vérification que les champs ne sont pas vides et que les dates sont valides
        afficherErreur("Le titre, la description et les dates de la tâche doivent être remplis correctement."); // Affichage d'un message d'erreur si les champs sont vides ou si les dates ne sont pas valides
        return;
    }

    try {
        gestionDonnees.ajouterTache(-1, titre, description, dateDebut, dateFin, statut, priorite); // Ajout de la tâche dans la base de données (-1 pour laisser la base de données gérer l'ID automatiquement)
        afficherMessage("Tâche ajoutée avec succès."); // Affichage d'un message de succès
        actualiserListeTaches(); // Actualisation de la liste des tâches
    } catch (const DataException& e) {
        afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
    }
}

// Slot pour modifier une tâche
void MonGESTIONNAIREapp::modifierTacheBouton() {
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

    int idTache = item->data(Qt::UserRole).toInt(); // Extraction de l'identifiant de la tâche à partir des données de l'élément
    try {
        gestionDonnees.modifierTache(idTache, titre, description, dateDebut, dateFin, statut, priorite); // Modification de la tâche dans la base de données

        afficherMessage("Tâche modifiée avec succès."); // Affichage d'un message de succès
        actualiserListeTaches(); // Actualisation de la liste des tâches
    } catch (const DataException& e) {
        afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
    }
}

// Slot pour supprimer une tâche
void MonGESTIONNAIREapp::supprimerTacheBouton() {
    QListWidgetItem* item = listeTachesWidget->currentItem(); // Récupération de l'élément sélectionné dans la liste des tâches
    if (!item) {
        afficherErreur("Veuillez sélectionner une tâche à supprimer."); // Affichage d'un message d'erreur si aucune tâche n'est sélectionnée
        return;
    }

    int idTache = item->data(Qt::UserRole).toInt(); // Extraction de l'identifiant de la tâche à partir des données de l'élément
    try {
        gestionDonnees.supprimerTache(idTache); // Suppression de la tâche dans la base de données
        afficherMessage("Tâche supprimée avec succès."); // Affichage d'un message de succès
        actualiserListeTaches(); // Actualisation de la liste des tâches
    } catch (const DataException& e) {
        afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
    }
}

// Slot pour rechercher une tâche
void MonGESTIONNAIREapp::rechercherTacheBouton() {
    QString motif = entreeTitreTache->text(); // Récupération du motif de recherche depuis le champ d'entrée
    try {
        QVector<Task> resultats = gestionDonnees.rechercherTache(motif); // Obtenir les résultats de la recherche depuis la base de données

        listeTachesWidget->clear(); // Vider le widget de la liste des tâches
        for (const Task &tache : resultats) {
            QListWidgetItem* item = new QListWidgetItem(tache.getTitre());
            item->setData(Qt::UserRole, tache.getId()); // Ajouter chaque tâche avec son ID pour une référence ultérieure
            listeTachesWidget->addItem(item); // Ajouter chaque titre de tâche correspondant à la recherche au widget de la liste des tâches
        }
    } catch (const DataException& e) {
        afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
    }
}

// Slot pour ajouter un utilisateur
void MonGESTIONNAIREapp::ajouterUtilisateurBouton() {
    QString nom = QInputDialog::getText(this, "Ajouter Utilisateur", "Nom:"); // Demande du nom
    QString prenom = QInputDialog::getText(this, "Ajouter Utilisateur", "Prénom:"); // Demande du prénom
    QString email = QInputDialog::getText(this, "Ajouter Utilisateur", "Email:"); // Demande de l'email
    QString motDePasse = QInputDialog::getText(this, "Ajouter Utilisateur", "Mot de Passe:", QLineEdit::Password); // Demande du mot de passe

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || motDePasse.isEmpty()) {
        afficherErreur("Tous les champs doivent être remplis."); // Affichage d'un message d'erreur si les champs sont vides
        return;
    }

    try {
        int id = gestionDonnees.ajouterUtilisateur(-1,nom, prenom, email, motDePasse); // Ajout de l'utilisateur dans la base de données
        afficherMessage("Utilisateur ajouté avec succès. ID attribué: " + QString::number(id)); // Affichage d'un message de succès avec l'ID attribué
        actualiserListeUtilisateurs(); // Actualisation de la liste des utilisateurs
    } catch (const DataException& e) {
        afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
    }
}

// Slot pour modifier un utilisateur
void MonGESTIONNAIREapp::modifierUtilisateurBouton() {
    if (User::utilisateurConnecte.getRole() == User::Admin) {
        // Logique pour les administrateurs : modification de n'importe quel utilisateur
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

        try {
            gestionDonnees.modifierUtilisateur(idUtilisateur, nom, prenom, email, motDePasse); // Modification de l'utilisateur dans la base de données
            afficherMessage("Utilisateur modifié avec succès."); // Affichage d'un message de succès
            actualiserListeUtilisateurs(); // Actualisation de la liste des utilisateurs
        } catch (const DataException& e) {
            afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
        }
    } else {
        // Logique pour les utilisateurs standards : modification de leurs propres informations uniquement
        int idUtilisateur = User::utilisateurConnecte.getId();
        QString nom = QInputDialog::getText(this, "Modifier Informations", "Nom:", QLineEdit::Normal, User::utilisateurConnecte.getNom());
        QString prenom = QInputDialog::getText(this, "Modifier Informations", "Prénom:", QLineEdit::Normal, User::utilisateurConnecte.getPrenom());
        QString email = QInputDialog::getText(this, "Modifier Informations", "Email:", QLineEdit::Normal, User::utilisateurConnecte.getEmail());
        QString motDePasse = QInputDialog::getText(this, "Modifier Informations", "Mot de passe:", QLineEdit::Password);

        if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || motDePasse.isEmpty()) {
            afficherErreur("Tous les champs doivent être remplis."); // Affichage d'un message d'erreur si les champs sont vides
            return;
        }

        try {
            User::utilisateurConnecte.modifierUtilisateur(idUtilisateur, nom, prenom, email, motDePasse);
            afficherMessage("Informations mises à jour avec succès."); // Affichage d'un message de succès
        } catch (const DataException& e) {
            afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
        }
    }
}

// Slot pour supprimer un utilisateur
void MonGESTIONNAIREapp::supprimerUtilisateurBouton() {
    QListWidgetItem* item = listeUtilisateursWidget->currentItem(); // Récupération de l'élément sélectionné dans la liste des utilisateurs
    if (!item) {
        afficherErreur("Veuillez sélectionner un utilisateur à supprimer."); // Affichage d'un message d'erreur si aucun utilisateur n'est sélectionné
        return;
    }

    int idUtilisateur = item->data(Qt::UserRole).toInt(); // Extraction de l'identifiant de l'utilisateur à partir des données de l'élément
    try {
        gestionDonnees.supprimerUtilisateur(idUtilisateur); // Suppression de l'utilisateur dans la base de données
        afficherMessage("Utilisateur supprimé avec succès."); // Affichage d'un message de succès
        actualiserListeUtilisateurs(); // Actualisation de la liste des utilisateurs
    } catch (const DataException& e) {
        afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
    }
}

// Slot pour gérer la déconnexion de l'utilisateur
void MonGESTIONNAIREapp::seDeconnecter() {
    QSettings settings("MyCompany", "TAskFolD");
    settings.remove("user/email");
    settings.remove("user/motDePasse");

    User::deconnecterUtilisateur();
    afficherMessage("Déconnexion réussie.");

    // Retour à l'onglet de connexion
    tabWidget->setCurrentWidget(tabConnexion);
    // Retirer les onglets après déconnexion
    tabWidget->removeTab(tabWidget->indexOf(tabTaches));
    tabWidget->removeTab(tabWidget->indexOf(tabUtilisateurs));
}
// Slot pour ouvrir la fenêtre de gestion des paramètres utilisateur
void MonGESTIONNAIREapp::ouvrirFenetreMonCompte() {
    // Utilisateur actuellement connecté
    int idUtilisateur = User::utilisateurConnecte.getId();
    QString nom = User::utilisateurConnecte.getNom();
    QString prenom = User::utilisateurConnecte.getPrenom();
    QString email = User::utilisateurConnecte.getEmail();
    QString motDePasse = User::utilisateurConnecte.getMotDePasse();

    // Demande des nouvelles informations
    nom = QInputDialog::getText(this, "Modifier Informations", "Nom:", QLineEdit::Normal, nom);
    prenom = QInputDialog::getText(this, "Modifier Informations", "Prénom:", QLineEdit::Normal, prenom);
    email = QInputDialog::getText(this, "Modifier Informations", "Email:", QLineEdit::Normal, email);
    motDePasse = QInputDialog::getText(this, "Modifier Informations", "Mot de passe:", QLineEdit::Password, motDePasse);

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || motDePasse.isEmpty()) {
        afficherErreur("Tous les champs doivent être remplis."); // Affichage d'un message d'erreur si les champs sont vides
        return;
    }

    try {
        User::utilisateurConnecte.modifierUtilisateur(idUtilisateur, nom, prenom, email, motDePasse);
        afficherMessage("Informations mises à jour avec succès."); // Affichage d'un message de succès
    } catch (const DataException& e) {
        afficherErreur(e.what()); // Affichage d'un message d'erreur en cas d'exception
    }
}



