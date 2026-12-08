/* ball.c : Mouvement de la balle et collisions */
#include "ball.h"

void deplacer_balle(Niveau *n, Balle *b) {
    if (!n || !b) {
        return;
    }

    int nx = b->pos.x + b->dx;
    int ny = b->pos.y + b->dy;

    /* Rebond uniquement sur les bords de la matrice (0..NB_COLONNES-1 et 0..NB_LIGNES-1) */
    if (nx < 0) {
        nx = (NB_COLONNES > 1) ? 1 : 0;
        b->dx = 1;
    } else if (nx >= NB_COLONNES) {
        nx = (NB_COLONNES > 1) ? (NB_COLONNES - 2) : (NB_COLONNES - 1);
        b->dx = -1;
    }

    if (ny < 0) {
        ny = (NB_LIGNES > 1) ? 1 : 0;
        b->dy = 1;
    } else if (ny >= NB_LIGNES) {
        ny = (NB_LIGNES > 1) ? (NB_LIGNES - 2) : (NB_LIGNES - 1);
        b->dy = -1;
    }

    /* La balle traverse tous les obstacles du terrain sans changer de direction */
    b->pos.x = nx;
    b->pos.y = ny;
}

int detecter_collision(const EtatPartie *e) {
    if (!e) {
        return 0;
    }

    if (e->joueur.invincible) {
        return 0;
    }

    for (int i = 0; i < e->niveau.nbBalles && i < MAX_BALLES; i++) {
        const Balle *b = &e->niveau.balles[i];
        if (b->pos.x == e->joueur.pos.x && b->pos.y == e->joueur.pos.y) {
            return 1;
        }
        /* Verification egalement via l'historique si un croisement rapide a eu lieu */
        if (e->collisionHistoriqueValide) {
            if (b->pos.x == e->anciennePosJoueur.x && b->pos.y == e->anciennePosJoueur.y &&
                e->joueur.pos.x == e->anciennesPositionsBalles[i].x &&
                e->joueur.pos.y == e->anciennesPositionsBalles[i].y) {
                return 1;
            }
        }
    }

    return 0;
}
