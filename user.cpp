#include "user.h"
#include <QDebug>
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <QMutexLocker>
#include <QPasswordDigestor>
#include <QRandomGenerator>

// Initialisation des variables statiques
User User::utilisateurConnecte;
QVector<User> User::utilisateurs;
QMutex User::mutex;
QSemaphore User::semaphore(1);

// Constructeur avec paramètres
User::User(int id, QString nom, QString prenom, QString email, QString motDePasse, Role role)
    : id(id), nom(nom), prenom(prenom), email(email), motDePasse(motDePasse), role(role) {}

// Constructeur par défaut
User::User() : id(0), nom(""), prenom(""), email(""), motDePasse(""), role(Utilisateur) {}

// Getters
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

User::Role User::getRole() const {
    return role;
}

// Setters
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

void User::setRole(Role role) {
    this->role = role;
}

// Méthode pour ajouter un utilisateur
bool User::ajouterUtilisateur(QString nom, QString prenom, QString email, QString motDePasse, Role role) {
    QMutexLocker locker(&mutex);
    for (const User& user : utilisateurs) {
        if (user.getEmail() == email) {
            qDebug() << "L'utilisateur avec l'email" << email << "existe déjà.";
            return false; // L'utilisateur existe déjà
        }
    }
    int newId = utilisateurs.size() + 1;
    User newUser(newId, nom, prenom, email, hacherMotDePasse(motDePasse), role);
    utilisateurs.append(newUser);
    qDebug() << "Nouvel utilisateur ajouté:" << nom << prenom << email << (role == Admin ? "Administrateur" : "Utilisateur");
    return true;
}

// Méthode pour connecter un utilisateur
bool User::connecterUtilisateur(QString email, QString motDePasse) {
    QMutexLocker locker(&mutex);
    for (const User& user : utilisateurs) {
        if (user.getEmail() == email && verifierMotDePasse(motDePasse, user.getMotDePasse())) {
            utilisateurConnecte = user;
            return true; // Connexion réussie
        }
    }
    return false; // Connexion échouée
}

// Méthode pour modifier un utilisateur
bool User::modifierUtilisateur(int id, QString nom, QString prenom, QString email, QString motDePasse) {
    QMutexLocker locker(&mutex);
    for (User& user : utilisateurs) {
        if (user.getId() == id) {
            user.setNom(nom);
            user.setPrenom(prenom);
            user.setEmail(email);
            user.setMotDePasse(hacherMotDePasse(motDePasse));
            return true;
        }
    }
    return false;
}

// Méthode pour supprimer un utilisateur
bool User::supprimerUtilisateur(int id) {
    QMutexLocker locker(&mutex);
    if (utilisateurConnecte.getRole() != Admin) {
        qDebug() << "Seuls les administrateurs peuvent supprimer des utilisateurs.";
        return false;
    }
    for (int i = 0; i < utilisateurs.size(); ++i) {
        if (utilisateurs[i].getId() == id) {
            utilisateurs.removeAt(i);
            qDebug() << "Utilisateur supprimé avec succès.";
            return true;
        }
    }
    return false;
}

// Méthode pour afficher la liste des utilisateurs
QVector<User> User::afficherListeUtilisateurs() {
    QMutexLocker locker(&mutex);
    return utilisateurs;
}

// Méthode pour rechercher un utilisateur par son identifiant
User User::rechercherUtilisateur(int id) {
    QMutexLocker locker(&mutex);
    for (const User& user : utilisateurs) {
        if (user.getId() == id) {
            return user;
        }
    }
    return User();
}

// Méthode pour déconnecter un utilisateur
bool User::deconnecterUtilisateur() {
    utilisateurConnecte = User();
    return true;
}

// Méthode pour changer le mot de passe de l'utilisateur
bool User::changerMotDePasse(QString ancienMotDePasse, QString nouveauMotDePasse) {
    QMutexLocker locker(&mutex);
    if (verifierMotDePasse(ancienMotDePasse, utilisateurConnecte.getMotDePasse())) {
        utilisateurConnecte.setMotDePasse(hacherMotDePasse(nouveauMotDePasse));
        return true;
    }
    return false;
}

// Méthode pour réinitialiser le mot de passe de l'utilisateur
bool User::reinitialiserMotDePasse(QString email) {
    QMutexLocker locker(&mutex);
    for (User& user : utilisateurs) {
        if (user.getEmail() == email) {
            user.setMotDePasse("nouveauMotDePasse"); // Remplacer par un nouveau mot de passe généré
            return true;
        }
    }
    return false;
}

// Méthode pour ajouter un droit à un utilisateur
bool User::ajouterDroit(int id, QString role) {
    QMutexLocker locker(&mutex);
    for (User& user : utilisateurs) {
        if (user.getId() == id) {
            // Ajouter le rôle à l'utilisateur
            return true;
        }
    }
    return false;
}

// Méthode pour supprimer un droit d'un utilisateur
bool User::supprimerDroit(int id) {
    QMutexLocker locker(&mutex);
    for (User& user : utilisateurs) {
        if (user.getId() == id) {
            // Supprimer le rôle de l'utilisateur
            return true;
        }
    }
    return false;
}

// PBKDF2-SHA256, 100 000 itérations, sel aléatoire de 16 octets ; format « sel:empreinte » en hexadécimal
static QByteArray deriver(const QString& motDePasse, const QByteArray& sel) {
    return QPasswordDigestor::deriveKeyPbkdf2(QCryptographicHash::Sha256, motDePasse.toUtf8(), sel, 100000, 32);
}

QString User::hacherMotDePasse(const QString& motDePasse) {
    QByteArray sel(16, Qt::Uninitialized);
    QRandomGenerator::system()->fillRange(reinterpret_cast<quint32*>(sel.data()), sel.size() / 4);
    return QString::fromLatin1(sel.toHex() + ':' + deriver(motDePasse, sel).toHex());
}

bool User::verifierMotDePasse(const QString& motDePasse, const QString& empreinte) {
    const QStringList parties = empreinte.split(':');
    if (parties.size() != 2) {
        return false;
    }
    const QByteArray sel = QByteArray::fromHex(parties[0].toLatin1());
    return deriver(motDePasse, sel).toHex() == parties[1].toLatin1();
}

// Méthode statique pour valider une adresse email
bool User::validerAdresseEmail(const QString& email) {
    static QRegularExpression regex("\\b[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}\\b");
    QRegularExpressionMatch match = regex.match(email);
    return match.hasMatch();
}
