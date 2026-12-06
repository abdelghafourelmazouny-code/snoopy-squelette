#ifndef BLOCKS_H
#define BLOCKS_H

/* Regles des blocs poussables, fleches et temporaires. */

#include "types.h"

/* Pousse un bloc d'une case si possible.
   IN: bloc, dx, dy | IN/OUT: n | Retour: 1 si deplace, 0 sinon */
int pousser_bloc(Niveau *n, Position bloc, int dx, int dy);

/* Fait glisser un bloc fleche jusqu'a un obstacle.
   IN: bloc, dx, dy | IN/OUT: n */
void glisser_bloc_auto(Niveau *n, Position bloc, int dx, int dy);

/* Fait apparaitre ou disparaitre les blocs temporaires.
   IN: maintenantMs | IN/OUT: e */
void mettre_a_jour_blocs(EtatPartie *e, uint64_t maintenantMs);

#endif
