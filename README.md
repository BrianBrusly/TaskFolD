# TaskFolD

Application de bureau multi-utilisateur de gestion des tâches, écrite en C++ avec Qt.
Projet individuel du cours de systèmes d'exploitation, 3e année de génie informatique, ENSPY, 2024.

![Onglet Tâches](images/onglet-taches.png)

## Principe

Plusieurs threads partagent la même liste de tâches. Deux mécanismes évitent qu'ils se gênent :

- un **mutex** protège la liste : un seul thread la lit ou la modifie à la fois ;
- un **sémaphore** limite le nombre de tâches exécutées en même temps.

Le mécanisme a d'abord été écrit en C avec les threads POSIX (`prototype-c/`), puis repris en C++ avec `QThread`, `QMutex` et `QSemaphore`.

## Organisation

| Fichiers | Rôle |
|---|---|
| `mongestionnaireapp` | Fenêtre principale : connexion, tâches, utilisateurs |
| `task`, `user` | Tâches (dates, statut, priorité) et comptes (administrateur ou utilisateur) |
| `scheduler` | Exécution des tâches, une par thread |
| `threadgestionnaire` | Thread de fond |
| `gestiondonnees` | Accès à la base SQLite, requêtes paramétrées |
| `gestionException` | Exceptions propres à l'application |
| `prototype-c/` | Ordonnanceur en C : threads POSIX, mutex et sémaphore |

## Compilation

Application et essais (Qt 6 et CMake ; sous Debian ou Ubuntu : `qt6-base-dev`, `qt6-tools-dev`, `libqt6sql6-sqlite`) :

```bash
cmake -B build && cmake --build build
ctest --test-dir build      # essais : tâches en base, mots de passe, ordonnanceur
./build/TAskFolD
```

Prototype en C :

```bash
cd prototype-c && make && ./main
```

## Sécurité

Seule une empreinte salée de chaque mot de passe est conservée (PBKDF2-SHA256, 100 000 itérations), jamais le mot de passe lui-même. Les requêtes SQL sont paramétrées.

## Limites

- Les comptes créés à l'inscription ne sont gardés que pendant la session ; seules les tâches et les comptes ajoutés depuis l'onglet Utilisateurs sont enregistrés en base.
- Aucun compte administrateur n'est créé au départ : l'onglet Utilisateurs reste donc caché.
- L'ordonnanceur est essayé seul, mais n'est pas encore relié à l'interface.
