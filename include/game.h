#ifndef GAME_H
#define GAME_H

/* Demarrage d'une partie et execution de sa boucle principale. */

#include "types.h"

/* Joue le niveau courant puis les suivants.
   IN/OUT: e | Retour: 1 si ok, 0 si erreur */
int executer_partie(EtatPartie *e);

/* Lance une nouvelle partie au niveau 1.
   OUT: e | Retour: 1 si ok, 0 si erreur */
int demarrer_nouvelle_partie(EtatPartie *e);

#endif
