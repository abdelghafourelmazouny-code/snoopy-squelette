#ifndef PLAYER_H
#define PLAYER_H

/* Deplacement de Snoopy et interaction avec les cases du plateau. */

#include "types.h"

/* Deplace Snoopy d'une case si possible.
   IN/OUT: e | IN: touche */
void deplacer_snoopy(EtatPartie *e, char touche);

/* Casse le bloc cassable devant Snoopy.
   IN/OUT: e | Retour: 1 si casse, 0 sinon */
int casser_bloc(EtatPartie *e);

#endif
