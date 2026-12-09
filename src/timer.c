

#include "timer.h"


void mettre_a_jour_timer(EtatPartie *e, uint64_t maintenantMs)
{
    if (e == NULL) {
        return;
    }
    if (e->enPause) {
        return;
    }

  
    if (maintenantMs < e->dernierTickTimerMs) {
        return;
    }

    while (e->tempsRestant > 0
           && maintenantMs - e->dernierTickTimerMs >= UINT64_C(1000)) {
        e->tempsRestant--;
        e->dernierTickTimerMs += UINT64_C(1000);
    }

    if (e->tempsRestant <= 0) {
        e->tempsRestant = 0;
        e->viePerdue = 1;   
    }
}


void basculer_pause(EtatPartie *e, uint64_t maintenantMs)
{
    if (e == NULL) {
        return;
    }
    if (!e->enPause) {
        e->enPause = 1;
        e->instantPauseMs = maintenantMs;
    } else {
        uint64_t duree = 0;

        if (maintenantMs > e->instantPauseMs) {
            duree = maintenantMs - e->instantPauseMs;
        }
        e->dernierTickTimerMs += duree;
        e->dernierTickBalleMs += duree;
        e->dernierTickBlocMs += duree;
        e->enPause = 0;
    }
}
