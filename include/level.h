#ifndef LEVEL_H
#define LEVEL_H

/* Chargement des cartes et gestion de leur progression. */

#include "types.h"

/* Charge un niveau depuis un fichier texte.
   IN: fichier | OUT: n | Retour: 1 si valide, 0 sinon */
int charger_niveau(const char *fichier, Niveau *n);

/* Recharge un niveau et replace le joueur au depart.
   IN: numero | OUT: n | IN/OUT: j | Retour: 1 si ok, 0 sinon */
int reinitialiser_niveau(int numero, Niveau *n, Joueur *j);

/* Donne le chemin du fichier d'un niveau.
   IN: numero, taille | OUT: buffer | Retour: 1 si ok, 0 sinon */
int chemin_niveau(int numero, char *buffer, size_t taille);

/* Verifie si les 4 oiseaux sont recuperes.
   IN: n, j | Retour: 1 si resolu, 0 sinon */
int niveau_resolu(const Niveau *n, const Joueur *j);

#endif
