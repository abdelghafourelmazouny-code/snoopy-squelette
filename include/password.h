#ifndef PASSWORD_H
#define PASSWORD_H

/* Conversion entre les mots de passe et les numeros de niveau. */

#include <stddef.h>

/* Ecrit le mot de passe d'un niveau.
   IN: niveau, tailleOut | OUT: out | Retour: 1 si ok, 0 sinon */
int generer_mot_de_passe(int niveau, char *out, size_t tailleOut);

/* Trouve le niveau d'un mot de passe.
   IN: mdp | Retour: numero du niveau, 0 si invalide */
int niveau_depuis_mot_de_passe(const char *mdp);

#endif
