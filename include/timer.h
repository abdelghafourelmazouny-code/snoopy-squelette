#ifndef TIMER_H
#define TIMER_H

/* Compte a rebours et gestion de la pause. */

#include "types.h"

/* Met a jour le compte a rebours.
   IN: maintenantMs | IN/OUT: e */
void mettre_a_jour_timer(EtatPartie *e, uint64_t maintenantMs);

/* Active ou desactive la pause.
   IN: maintenantMs | IN/OUT: e */
void basculer_pause(EtatPartie *e, uint64_t maintenantMs);

#endif
