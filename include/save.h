#ifndef SAVE_H
#define SAVE_H

/* Ecriture et lecture des sauvegardes de partie. */

#include "types.h"

/* Sauvegarde la partie dans un fichier texte.
   IN: e, nom | Retour: 1 si ok, 0 sinon */
int sauvegarder_partie(const EtatPartie *e, const char *nom);

/* Charge une partie sauvegardee.
   OUT: e | IN: nom | Retour: 1 si ok, 0 sinon */
int charger_partie(EtatPartie *e, const char *nom);

#endif
