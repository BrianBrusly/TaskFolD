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

Application (Qt 6 et CMake ; sous Debian : `qt6-base-dev`, `qt6-tools-dev`, `libqt6sql6-sqlite`) :

```bash
cmake -B build && cmake --build build
./build/TAskFolD
```

Prototype en C :

```bash
cd prototype-c && make && ./main
```

## Limites

- Les tables SQLite ne sont pas créées au premier lancement : l'enregistrement des tâches demande donc une base déjà préparée.
- L'ordonnanceur n'est pas encore relié à l'interface.
- Les mots de passe ne sont pas hachés : à n'utiliser qu'avec des comptes d'essai.
