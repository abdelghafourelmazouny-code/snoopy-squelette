#ifndef BALL_H
#define BALL_H

/* Deplacements des balles et detection des collisions avec Snoopy. */

#include "types.h"

/* Avance une balle en diagonale et la fait rebondir sur les bords.
   IN: n | IN/OUT: b */
void deplacer_balle(Niveau *n, Balle *b);

/* Teste si une balle touche Snoopy.
   IN: e | Retour: 1 si collision, 0 sinon */
int detecter_collision(const EtatPartie *e);

#endif
