#include "user.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QCryptographicHash>
#include <QDateTime>
#include <QRegularExpression>
#include <QRegularExpressionMatch>

// Initialisation de l'utilisateur connecté statique
User User::utilisateurConnecte;

// Constructeur avec paramètres
User::User(int id, QString nom, QString prenom, QString email, QString motDePasse)
    : id(id), nom(nom), prenom(prenom), email(email), motDePasse(motDePasse) {
    // Ajout d'une base de données SQLite
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("mongestionnaireapp.db"); // Nom de la base de données

    // Vérification de la connexion à la base de données
    if (db.open()) {
        qDebug() << "Connexion réussie";
    } else {
        qDebug() << "Erreur de connexion" << db.lastError().text();
    }
}

// Constructeur par défaut
User::User() : id(0), nom(""), prenom(""), email(""), motDePasse("") {}

// Méthodes d'accès (Getters) pour obtenir les valeurs des attributs de l'utilisateur
int User::getId() const {
    return id;
}

QString User::getNom() const {
    return nom;
}

QString User::getPrenom() const {
    return prenom;
}

QString User::getEmail() const {
    return email;
}

QString User::getMotDePasse() const {
    return motDePasse;
}

// Méthodes de modification (Setters) pour définir les valeurs des attributs de l'utilisateur
void User::setId(int id) {
    this->id = id;
}

void User::setNom(QString nom) {
    this->nom = nom;
}

void User::setPrenom(QString prenom) {
    this->prenom = prenom;
}

void User::setEmail(QString email) {
    this->email = email;
}

void User::setMotDePasse(QString motDePasse) {
    this->motDePasse = motDePasse;
}

// Méthode pour ajouter un utilisateur dans la base de données
bool User::ajouterUtilisateur(int id, QString nom, QString prenom, QString email, QString motDePasse) {
    // Préparation de la requête SQL d'insertion
    QSqlQuery query;
    query.prepare("INSERT INTO utilisateurs (id, nom, prenom, email, mot_de_passe) VALUES (:id, :nom, :prenom, :email, :mot_de_passe)");
    query.bindValue(":id", id); // Liaison de la valeur de l'identifiant
    query.bindValue(":nom", nom); // Liaison de la valeur du nom
    query.bindValue(":prenom", prenom); // Liaison de la valeur du prénom
    query.bindValue(":email", email); // Liaison de la valeur de l'email
    // Hachage du mot de passe avant de l'enregistrer pour des raisons de sécurité
    query.bindValue(":mot_de_passe", QCryptographicHash::hash(motDePasse.toUtf8(), QCryptographicHash::Sha256));
    return query.exec(); // Exécution de la requête SQL
}

// Méthode pour modifier un utilisateur dans la base de données
bool User::modifierUtilisateur(int id, QString nom, QString prenom, QString email, QString motDePasse) {
    // Préparation de la requête SQL de mise à jour
    QSqlQuery query;
    query.prepare("UPDATE utilisateurs SET nom = :nom, prenom = :prenom, email = :email, mot_de_passe = :mot_de_passe WHERE id = :id");
    query.bindValue(":id", id); // Liaison de l'identifiant de l'utilisateur
    query.bindValue(":nom", nom); // Liaison du nom
    query.bindValue(":prenom", prenom); // Liaison du prénom
    query.bindValue(":email", email); // Liaison de l'email
    // Hachage du mot de passe avant de l'enregistrer
    query.bindValue(":mot_de_passe", QCryptographicHash::hash(motDePasse.toUtf8(), QCryptographicHash::Sha256));
    return query.exec(); // Exécution de la requête SQL
}

// Méthode pour supprimer un utilisateur de la base de données
bool User::supprimerUtilisateur(int id) {
    // Préparation de la requête SQL de suppression
    QSqlQuery query;
    query.prepare("DELETE FROM utilisateurs WHERE id = :id");
    query.bindValue(":id", id); // Liaison de l'identifiant de l'utilisateur
    return query.exec(); // Exécution de la requête SQL
}

// Méthode pour afficher la liste des utilisateurs
QVector<User> User::afficherListeUtilisateurs() {
    QVector<User> utilisateurs; // Création d'un vecteur pour stocker les utilisateurs
    QSqlQuery query("SELECT * FROM utilisateurs"); // Requête SQL pour sélectionner tous les utilisateurs

    // Parcours des résultats de la requête
    while (query.next()) {
        // Création d'un objet User pour chaque ligne de résultat
        User utilisateur(
            query.value("id").toInt(), // Conversion de l'identifiant en entier
            query.value("nom").toString(), // Récupération du nom
            query.value("prenom").toString(), // Récupération du prénom
            query.value("email").toString(), // Récupération de l'email
            query.value("mot_de_passe").toString() // Récupération du mot de passe haché
            );
        utilisateurs.append(utilisateur); // Ajout de l'utilisateur au vecteur
    }
    return utilisateurs; // Retour du vecteur contenant les utilisateurs
}

// Méthode pour rechercher un utilisateur par son identifiant
User User::rechercherUtilisateur(int id) {
    QSqlQuery query; // Création d'un objet QSqlQuery
    query.prepare("SELECT * FROM utilisateurs WHERE id = :id");
    query.bindValue(":id", id); // Liaison de l'identifiant

    // Exécution de la requête et vérification des résultats
    if (query.exec() && query.next()) {
        return User(
            query.value("id").toInt(), // Conversion de l'identifiant en entier
            query.value("nom").toString(), // Récupération du nom
            query.value("prenom").toString(), // Récupération du prénom
            query.value("email").toString(), // Récupération de l'email
            query.value("mot_de_passe").toString() // Récupération du mot de passe haché
            );
    } else {
        return User(0, "", "", "", ""); // Retourne un utilisateur vide si non trouvé
    }
}

// Méthode pour connecter un utilisateur
bool User::connecterUtilisateur(QString email, QString motDePasse) {
    QSqlQuery query;
    // Requête pour vérifier l'email et le mot de passe haché
    query.prepare("SELECT * FROM utilisateurs WHERE email = :email AND mot_de_passe = :mot_de_passe");
    query.bindValue(":email", email);
    query.bindValue(":mot_de_passe", QCryptographicHash::hash(motDePasse.toUtf8(), QCryptographicHash::Sha256));

    // Exécution de la requête et vérification des résultats
    if (query.exec() && query.next()) {
        // Mise à jour de l'utilisateur connecté avec les informations de la base de données
        utilisateurConnecte = User(
            query.value("id").toInt(),
            query.value("nom").toString(),
            query.value("prenom").toString(),
            query.value("email").toString(),
            query.value("mot_de_passe").toString()
            );
        return true; // Connexion réussie
    }
    return false; // Connexion échouée
}

// Méthode pour déconnecter un utilisateur
bool User::deconnecterUtilisateur() {
    utilisateurConnecte = User(0, "", "", "", ""); // Réinitialiser l'utilisateur connecté
    return true; // Déconnexion réussie
}

// Méthode pour changer le mot de passe de l'utilisateur
bool User::changerMotDePasse(QString ancienMotDePasse, QString nouveauMotDePasse) {
    QSqlQuery query;
    // Requête pour mettre à jour le mot de passe
    query.prepare("UPDATE utilisateurs SET mot_de_passe = :nouveau_mot_de_passe WHERE mot_de_passe = :ancien_mot_de_passe");
    query.bindValue(":ancien_mot_de_passe", QCryptographicHash::hash(ancienMotDePasse.toUtf8(), QCryptographicHash::Sha256));
    query.bindValue(":nouveau_mot_de_passe", QCryptographicHash::hash(nouveauMotDePasse.toUtf8(), QCryptographicHash::Sha256));
    return query.exec(); // Exécution de la requête SQL
}


bool User::reinitialiserMotDePasse(QString email) {
        QSqlQuery query;  // Création d'un objet QSqlQuery pour exécuter des requêtes SQL
        query.prepare("SELECT * FROM utilisateurs WHERE email = :email");  // Préparation de la requête SQL pour sélectionner l'utilisateur par email
        query.bindValue(":email", email);  // Liaison de la valeur de l'email à la requête SQL

        // Vérification si l'email existe dans la base de données
        if (query.exec() && query.next()) {
            // Génération d'un nouveau mot de passe temporaire en utilisant l'heure actuelle
            QString nouveauMotDePasse = QCryptographicHash::hash(QDateTime::currentDateTime().toString("hhmmss").toUtf8(),       QCryptographicHash::Sha256).toHex();
            // Préparation de la requête SQL pour mettre à jour le mot de passe
            query.prepare("UPDATE utilisateurs SET mot_de_passe = :nouveau_mot_de_passe WHERE email = :email");
            query.bindValue(":email", email);  // Liaison de l'email à la requête SQL
            query.bindValue(":nouveau_mot_de_passe", nouveauMotDePasse);  // Liaison du nouveau mot de passe haché à la requête SQL
            return query.exec();  // Exécution de la requête SQL
        }
        return false;  // Retourne false si l'email n'est pas trouvé
    }

    // Méthode pour ajouter un droit à un utilisateur dans la base de données
bool User::ajouterDroit(int id, QString role) {
        QSqlQuery query;  // Création d'un objet QSqlQuery pour exécuter des requêtes SQL
        query.prepare("INSERT INTO droits (id_utilisateur, role) VALUES (:id, :role)");  // Préparation de la requête SQL pour insérer un droit
        query.bindValue(":id", id);  // Liaison de l'identifiant de l'utilisateur
        query.bindValue(":role", role);  // Liaison du rôle à la requête SQL
        return query.exec();  // Exécution de la requête SQL
}

    // Méthode pour supprimer un droit d'un utilisateur dans la base de données
bool User::supprimerDroit(int id) {
        QSqlQuery query;  // Création d'un objet QSqlQuery pour exécuter des requêtes SQL
        query.prepare("DELETE FROM droits WHERE id_utilisateur = :id");  // Préparation de la requête SQL pour supprimer un droit
        query.bindValue(":id", id);  // Liaison de l'identifiant de l'utilisateur à la requête SQL
        return query.exec();  // Exécution de la requête SQL
    }

    // Méthode statique pour valider une adresse email en utilisant des expressions régulières
bool User::validerAdresseEmail(const QString& email) {
        // Définition d'une expression régulière pour valider l'email
        static QRegularExpression regex = QRegularExpression("\\b[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}\\b");
        QRegularExpressionMatch match = regex.match(email);  // Vérification de l'email avec l'expression régulière
        return match.hasMatch();  // Retourne true si l'email est valide, sinon false

}
