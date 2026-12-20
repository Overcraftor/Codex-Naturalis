# Codex Naturalis - Projet LO21

Application permettant de jouer au jeu de société **Codex Naturalis** (Thomas Dupont, édité par Bombyx), développée dans le cadre de l'UV LO21 à l'UTC (automne 2026).
Le jeu se joue de 2 à 4 joueurs, ou en solo contre Tybor, en mode console ou avec une interface graphique Qt.

Groupe : Emma, Manon, Ethan, Thomas.

---

## Prérequis

* **Compilateur C++17** (g++, clang ou MSVC)
* **CMake** 3.20 minimum
* **Qt 6** (module Widgets)
* **Une connexion Internet à la première compilation** : CMake télécharge la bibliothèque nlohmann/json (lecture des cartes).

Sur Ubuntu/Debian :
```bash
sudo apt update
sudo apt install build-essential cmake qt6-base-dev
```

Sur Windows ou macOS, le plus simple est d'installer Qt 6 avec Qt Creator, puis d'ouvrir le `CMakeLists.txt` à la racine comme projet.

## Compilation

À la racine du projet :

```bash
cmake -B build
cmake --build build
```

Deux exécutables sont créés : `Codex_Console` et `Codex_GUI`. Le dossier `assets` est copié à côté de chacun.

## Lancement

Les cartes sont lues dans `assets/`, **à partir du dossier où se trouve le terminal**. Il faut donc lancer le jeu depuis la racine du projet (ou depuis le dossier de l'exécutable) :

* Console : `./build/src/console/Codex_Console`
* Interface graphique : `./build/src/gui/Codex_GUI`

Si le programme indique qu'il ne trouve pas les cartes, c'est que le dossier `assets` n'est pas dans le dossier courant.

## Jouer

**Au lancement**, on choisit le nombre de joueurs (1 = solo contre Tybor), leurs noms et, en solo, la difficulté de Tybor (difficile = Tybor commence avec 4 points).

**Mise en place** : chaque joueur choisit la face de sa carte de départ et garde un des deux objectifs secrets proposés. En multijoueur, l'écran est masqué entre deux joueurs.

**À chaque tour** : poser une carte de sa main (recto ou verso, à un emplacement proposé), puis piocher une carte visible ou le dessus d'une pioche. En solo, Tybor joue après chaque tour et le programme affiche ce qu'il a pris.

**Fin de partie** : dès qu'un joueur atteint 20 points ou que les pioches sont vides, on termine le tour de table, on fait un tour supplémentaire, puis on compte les objectifs. Le classement s'affiche à la fin.

En console, on tape le numéro du choix proposé. Taper `q` à n'importe quelle question quitte la partie. Au début de la partie, une légende explique les abréviations (VEG, ANI, CHA, INS pour les règnes, PLU, ENC, PAR pour les objets).

## Tests

Après la compilation, dans le dossier `build` :

```bash
ctest --output-on-failure
```

## Sauvegarde

La partie est sauvegardée automatiquement à la fin de chaque tour dans `sauvegarde.json` (dans le dossier d'où on lance le jeu). Au lancement suivant, la console et la fenêtre Qt proposent de la reprendre ou de l'abandonner. Le fichier est supprimé à la fin de la partie.

## Organisation du code

* `src/core/` : toute la logique du jeu, indépendante de l'affichage (bibliothèque statique `CoreLib`).
  * `cards/` : cartes, faces et coins
  * `board/` : le manuscrit d'un joueur
  * `scoring/` : objectifs, règles de points des cartes, score final
  * `engine/` : la partie, les pioches et la lecture des cartes (`GameFactory`)
  * `players/` : `Participant`, `Joueur` (humain) et `Tybor` (adversaire du mode solo)
  * `Regnes.h/.cpp` : la liste des règnes et des objets (noms, abréviations, couleurs)
* `src/console/` : interface texte
* `src/gui/` : interface Qt 6
* `tests/` : tests du cœur du jeu (pose, ressources, partie complète, mode solo, sauvegarde)
* `assets/` : les 102 cartes et objectifs en JSON (`cartes_ressources.json`, `cartes_dorures.json`, `cartes_depart.json`, `objectifs.json`)

## Ajouter du contenu

* **Des cartes** : les ajouter dans les fichiers JSON de `assets/`, au même format que les autres.
* **Un règne ou un objet** : une valeur dans l'énumération de `Types.h` et une ligne dans `Regnes.cpp`.
* **Un type d'objectif** : une classe fille d'`Objectif` (méthodes `evaluer`, `favorise`, `toString`) et sa lecture dans `GameFactory`.
* **Une autre IA à la place de Tybor** : une classe fille de `Participant`, puis remplacer `new Tybor(...)` dans `src/console/Console.cpp` et `src/gui/main.cpp`.

## Limites connues

* Les cartes esprits citées dans le sujet ne sont pas gérées : elles n'apparaissent dans aucune règle officielle du jeu.
