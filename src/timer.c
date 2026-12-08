/* timer.c : Compte a rebours et pause */
#include "timer.h"

void mettre_a_jour_timer(EtatPartie *e, uint64_t maintenantMs) {
    if (!e || e->enPause) {
        return;
    }

    if (e->dernierTickTimerMs == 0) {
        e->dernierTickTimerMs = maintenantMs;
        return;
    }

    if (maintenantMs > e->dernierTickTimerMs) {
        uint64_t deltaMs = maintenantMs - e->dernierTickTimerMs;
        if (deltaMs >= 1000ULL) {
            uint64_t secondesEcoulees = deltaMs / 1000ULL;
            e->dernierTickTimerMs += secondesEcoulees * 1000ULL;

            if ((uint64_t)e->tempsRestant <= secondesEcoulees) {
                e->tempsRestant = 0;
            } else {
                e->tempsRestant -= (int)secondesEcoulees;
            }
        }
    }
}

void basculer_pause(EtatPartie *e, uint64_t maintenantMs) {
    if (!e) {
        return;
    }

    if (!e->enPause) {
        e->enPause = 1;
        e->instantPauseMs = maintenantMs;
    } else {
        /* Decale les horloges de la duree passee en pause */
        uint64_t dureePause = (maintenantMs >= e->instantPauseMs)
                                  ? (maintenantMs - e->instantPauseMs)
                                  : 0ULL;
        if (e->dernierTickTimerMs > 0) {
            e->dernierTickTimerMs += dureePause;
        }
        if (e->dernierTickBalleMs > 0) {
            e->dernierTickBalleMs += dureePause;
        }
        if (e->dernierTickBlocMs > 0) {
            e->dernierTickBlocMs += dureePause;
        }
        e->enPause = 0;
    }
}
