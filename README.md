# La revanche de Snoopy

Jeu console en C (projet ECE ING3). Ce dossier est le squelette du projet :
les headers sont prets, les fichiers .c sont vides (TODO), et ca compile deja.

## Compilation

    make        (cree ./snoopy)
    make test   (lance les tests)
    make clean

Lancer le jeu depuis la racine du projet (dossiers levels, saves, data).

## Dossiers

- include : les headers (prototypes commentes)
- src : un fichier .c par module
- levels : niveau1.txt a niveau4.txt (10 lignes de 20 chiffres)
- saves : sauvegardes
- data : scores
- tests : test_core.c

## Chiffres des fichiers de niveau

0 vide, 1 cassable, 2 fleche, 3 piege, 4 invincible, 5 temporaire,
6 poussable, 7 Snoopy, 8 balle, 9 oiseau (dans les 4 coins).

## Menu

1 Regles, 2 Nouveau jeu, 3 Charger, 4 Mot de passe, 5 Scores, 6 Quitter
