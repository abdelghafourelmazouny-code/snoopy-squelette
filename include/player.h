#ifndef PLAYER_H
#define PLAYER_H

/* Deplacement de Snoopy et interaction avec les cases du plateau. */

#include "types.h"

/* Contrat des touches acceptees par deplacer_snoopy (Membre B) :
   - codes direction : 'U' haut, 'D' bas, 'L' gauche, 'R' droite ;
   - touches clavier : 'i' haut, 'k' bas, 'j' gauche, 'l' droite
     ('I', 'J' et 'K' majuscules aussi acceptes, clavier IJKL).
   Note : 'L' majuscule vaut code GAUCHE, car un seul caractere ne peut
   pas designer a la fois le code 'L' (Left) et la touche 'L' (droite
   du clavier IJKL). Le terminal envoie 'l' minuscule pour la droite :
   aucun conflit en pratique. */

/* Deplace Snoopy d'une case si possible.
   IN/OUT: e | IN: touche */
void deplacer_snoopy(EtatPartie *e, char touche);

/* Casse le bloc cassable devant Snoopy.
   IN/OUT: e | Retour: 1 si casse, 0 sinon */
int casser_bloc(EtatPartie *e);

#endif
