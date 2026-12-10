# La Revanche de Snoopy

**La Revanche de Snoopy** est un jeu d'aventure et de logique en console, écrit en C selon la norme C99. Le joueur doit guider Snoopy à travers quatre niveaux, récupérer les quatre oiseaux cachés dans les coins du plateau et terminer chaque niveau avant la fin du temps imparti.

Le jeu utilise une interface textuelle en couleur directement dans le terminal. Il prend en charge le déplacement au clavier, les balles mobiles, les pièges, les blocs destructibles, les blocs poussables, les blocs temporaires et les blocs flèches.

---

## Sommaire

1. [Prérequis](#prerequis)
2. [Compilation et lancement](#compilation-et-lancement)
3. [Menu principal](#menu-principal)
4. [Objectif du jeu](#objectif-du-jeu)
5. [Commandes](#commandes)
6. [Les blocs et éléments](#les-blocs-et-elements)
7. [Gestion des vies, du temps et du score](#gestion-des-vies-du-temps-et-du-score)
8. [Description des niveaux](#description-des-niveaux)
9. [Sauvegarde et chargement](#sauvegarde-et-chargement)
10. [Codes d'accès aux niveaux](#codes-dacces-aux-niveaux)
11. [Format des fichiers de niveau](#format-des-fichiers-de-niveau)
12. [Structure du projet](#structure-du-projet)
13. [Tests](#tests)
14. [Nettoyage](#nettoyage)

---

## Prérequis

- Un système Linux ou compatible POSIX
- Un compilateur C compatible C99, généralement GCC ou Clang
- La commande `make`
- Un terminal ANSI supportant les couleurs et le positionnement du curseur

Dans un terminal standard du système ou de l'éditeur VS Code, la commande suivante permet généralement d'installer les outils nécessaires sur Debian ou Ubuntu :

```bash
sudo apt install build-essential
```

---

## Compilation et lancement

Toutes les commandes suivantes doivent être exécutées depuis la racine du projet.

### Compiler le jeu

```bash
make
```

Cette commande produit l'exécutable :

```text
./snoopy
```

### Compiler puis lancer

```bash
make run
```

### Lancer directement

```bash
./snoopy
```

Le jeu doit être lancé depuis la racine du projet afin que les dossiers `levels/`, `saves/` et `data/` puissent être trouvés.

---

## Menu principal

Le menu principal propose six options :

| Touche | Option | Description |
|---|---|---|
| `1` | Règles du jeu | Affiche les commandes et la légende |
| `2` | Nouvelle partie | Lance la partie depuis le niveau 1 |
| `3` | Charger une partie | Charge une sauvegarde nommée |
| `4` | Mot de passe | Démarre directement un niveau avec son code |
| `5` | Scores | Affiche les dix meilleurs scores |
| `6` | Quitter | Ferme le jeu |

Les choix du menu s'effectuent directement avec les touches numériques, sans appuyer sur Entrée.

---

## Objectif du jeu

Dans chaque niveau :

1. Snoopy doit récupérer les quatre oiseaux situés dans les quatre coins du plateau.
2. Il doit éviter les balles et les pièges.
3. Il peut manipuler certains blocs pour ouvrir un chemin.
4. Il doit récupérer tous les oiseaux avant la fin du temps.
5. Une fois les quatre oiseaux récupérés, le niveau est terminé.

Le jeu comporte trois vies au départ. Toute perte de vie fait recommencer le niveau concerné avec les objets remis dans leur état initial.

---

## Commandes

### Déplacement

Les flèches directionnelles sont utilisables :

| Action | Touches |
|---|---|
| Haut | `↑` ou `i` |
| Bas | `↓` ou `k` |
| Gauche | `←` ou `j` |
| Droite | `→` ou `l` |

### Autres actions

| Touche | Action |
|---|---|
| Barre d'espace | Casser le bloc cassable situé devant Snoopy |
| `p` | Mettre en pause ou reprendre |
| `s` | Ouvrir l'enregistrement d'une sauvegarde |
| `x` | Quitter le niveau et retourner au menu |

Pour casser un bloc cassable, Snoopy doit être placé juste à côté et faire face au bloc. Appuyez ensuite sur la barre d'espace.

---

## Les blocs et éléments

| Symbole | Élément | Comportement |
|---|---|---|
| Snoopy | Personnage contrôlé | Peut se déplacer sur les cases libres |
| `9` | Oiseau | Donne un objectif à récupérer ; il est retiré du plateau après passage |
| `8` | Balle | Se déplace en diagonale et provoque une perte de vie en cas de collision |
| `1` | Bloc cassable | Peut être détruit avec la barre d'espace lorsqu'il est devant Snoopy |
| `2` | Bloc flèche | Peut être poussé et glisse automatiquement dans la direction indiquée |
| `3` | Bloc piège | Fait immédiatement perdre une vie |
| `4` | Bloc invincible | Bloque définitivement le passage |
| `5` | Bloc temporaire | Est tantôt visible et solide, tantôt invisible et traversable |
| `6` | Bloc poussable | Peut être poussé une fois dans chaque direction |
| `0` | Case vide | Case traversable |

### Particularités des blocs

- Les blocs poussables peuvent être déplacés horizontalement ou verticalement.
- Un bloc poussable ne peut être poussé qu'une fois dans une direction donnée.
- Les blocs flèches glissent jusqu'au premier obstacle ou jusqu'au bord du plateau.
- Les blocs temporaires alternent entre leur état visible et leur état invisible.
- La balle traverse les obstacles et rebondit sur les bords du plateau.

---

## Gestion des vies, du temps et du score

### Vies

La partie commence avec trois vies.

Une vie est perdue lorsque :

- le temps atteint zéro ;
- Snoopy marche sur un piège ;
- Snoopy entre en collision avec une balle.

Lorsque toutes les vies sont épuisées, la partie se termine par un écran Game Over.

### Temps

Chaque niveau dispose initialement de 120 secondes. Le temps est suspendu pendant la pause.

Une barre de temps en couleur indique le temps restant :

- vert : temps encore largement disponible ;
- jaune : temps faible ;
- rouge : temps presque écoulé.

### Score

Le score gagné à la fin d'un niveau est calculé ainsi :

```text
Score du niveau = secondes restantes × 100
```

Les points de tous les niveaux sont additionnés. À la fin de la partie, le joueur peut enregistrer son score dans le tableau des meilleurs scores.

---

## Description des niveaux

| Niveau | Particularités |
|---|---|
| Niveau 1 | Niveau d'initiation avec des blocs cassables et invincibles |
| Niveau 2 | Couloir central, blocs poussables et obstacles verticaux |
| Niveau 3 | Plateau ouvert avec blocs cassables, poussables et temporaires |
| Niveau 4 | Niveau final avec deux balles mobiles, blocs flèches, pièges et blocs temporaires |

Les balles du niveau 4 sont placées grâce aux directives `B` du fichier du niveau. Elles commencent aux positions opposées du plateau et se déplacent automatiquement.

---

## Sauvegarde et chargement

Pendant une partie, appuyez sur `s` pour enregistrer l'état actuel.

Le jeu demande alors un nom de sauvegarde. Ce nom :

- peut contenir jusqu'à 32 caractères ;
- ne peut contenir que des lettres, chiffres, `_` ou `-` ;
- crée un fichier dans `saves/`.

Exemple :

```text
Sauvegarde1
```

Produit :

```text
saves/Sauvegarde1.sav
```

Une sauvegarde contient notamment :

- le niveau courant ;
- la position de Snoopy ;
- les vies, le score et les oiseaux récupérés ;
- le temps restant ;
- l'état des blocs temporaires ;
- les obstacles poussés ;
- les directions des blocs flèches ;
- les positions et directions des balles.

Pour reprendre une partie :

1. Sélectionnez `3. Charger une partie`.
2. Saisissez le nom sans ajouter `.sav`.
3. Validez.

Les fichiers invalides ou corrompus sont rejetés.

---

## Codes d'accès aux niveaux

Depuis le menu, l'option `4` permet de démarrer directement un niveau.

| Niveau | Code |
|---|---|
| 1 | `SNO1` |
| 2 | `SNO2` |
| 3 | `SNO3` |
| 4 | `SNO4` |

La comparaison des codes ignore les majuscules. Par exemple, `sno4` est accepté.

---

## Format des fichiers de niveau

Les niveaux sont stockés dans le dossier `levels/` :

```text
levels/niveau1.txt
levels/niveau2.txt
levels/niveau3.txt
levels/niveau4.txt
```

Chaque niveau contient exactement dix lignes de vingt chiffres pour représenter le plateau.

| Valeur | Élément |
|---|---|
| `0` | Case vide |
| `1` | Bloc cassable |
| `2` | Bloc flèche |
| `3` | Piège |
| `4` | Bloc invincible |
| `5` | Bloc temporaire |
| `6` | Bloc poussable |
| `7` | Position initiale de Snoopy |
| `8` | Position initiale d'une balle |
| `9` | Oiseau |

Les quatre oiseaux doivent obligatoirement occuper les quatre coins du plateau.

Les directives peuvent être ajoutées après les dix lignes du plateau :

```text
B x y
F x y D
```

- `B x y` ajoute une balle aux coordonnées `x, y`.
- `F x y D` définit la direction d'un bloc flèche :
  - `U` : haut ;
  - `D` : bas ;
  - `L` : gauche ;
  - `R` : droite.

Au maximum, deux balles peuvent être présentes dans un niveau. Le niveau 4 contient ainsi deux directives `B` :

```text
B 0 0
B 19 9
```

---

## Structure du projet

```text
snoopy-squelette/
├── include/          Prototypes et structures principales
├── levels/           Définitions textuelles des quatre niveaux
├── saves/            Sauvegardes des parties
├── data/             Tableau des meilleurs scores
├── src/              Implémentation des modules C
├── tests/            Tests unitaires du cœur du jeu
├── Makefile          Compilation et commandes de maintenance
└── README.md         Présente documentation
```

Principaux modules :

- `main.c` : point d'entrée et boucle du menu ;
- `game.c` : boucle d'exécution d'un niveau ;
- `level.c` : lecture et validation des niveaux ;
- `player.c` : déplacements de Snoopy ;
- `ball.c` : déplacements et collisions des balles ;
- `blocks.c` : blocs poussables, flèches et temporaires ;
- `timer.c` : compte à rebours et gestion des pauses ;
- `save.c` : sauvegarde et chargement ;
- `password.c` : codes d'accès aux niveaux ;
- `score.c` : tableau des meilleurs scores ;
- `display.c` : rendu du plateau ;
- `console.c` : interactions avec le terminal ;
- `menu.c` : affichage du menu principal.

---

## Tests

Les tests du cœur du jeu sont compilés avec le reste des sources, sauf `main.c`.

### Exécuter les tests

```bash
make test
```

Cette commande construit `tests/test_core` puis l'exécute.

### Ce que vérifient les tests

Les tests couvrent notamment :

- le chargement des quatre niveaux ;
- les limites des positions ;
- les blocs cassables et poussables ;
- les blocs flèches ;
- les blocs temporaires ;
- les déplacements de Snoopy ;
- les collisions avec les balles ;
- le timer et les pauses ;
- les mots de passe ;
- la sauvegarde et le chargement.

---

## Nettoyage

Pour supprimer les fichiers objets, l'exécutable et le binaire de test :

```bash
make clean
```

Le nettoyage ne supprime ni les niveaux, ni les sauvegardes, ni les scores.
