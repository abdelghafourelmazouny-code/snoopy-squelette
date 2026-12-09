

#include "ball.h"

/* Teste l'egalite de deux positions. Retour: 1 si egales, 0 sinon. */
static int positions_egales(Position a, Position b)
{
    return a.x == b.x && a.y == b.y;
}

void deplacer_balle(Niveau *n, Balle *b)
{
    (void)n;


    if (b->dx != -1 && b->dx != 1) {
        b->dx = 1;
    }
    if (b->dy != -1 && b->dy != 1) {
        b->dy = 1;
    }

   
    if (b->pos.x + b->dx < 0 || b->pos.x + b->dx >= NB_COLONNES) {
        b->dx = -b->dx;
    }
    if (b->pos.y + b->dy < 0 || b->pos.y + b->dy >= NB_LIGNES) {
        b->dy = -b->dy;
    }

    b->pos.x += b->dx;
    b->pos.y += b->dy;
}


int detecter_collision(const EtatPartie *e)
{
    int i;
    int nb;

    if (e == NULL) {
        return 0;
    }
    nb = e->niveau.nbBalles;

    if (nb > MAX_BALLES) {
        nb = MAX_BALLES;
    }

    for (i = 0; i < nb; i++) {
        const Balle *b = &e->niveau.balles[i];

        /* Meme case. */
        if (positions_egales(b->pos, e->joueur.pos)) {
            return 1;
        }

        /* Echange de cases entre la balle et Snoopy pendant le tick. */
        if (e->collisionHistoriqueValide
            && positions_egales(e->anciennesPositionsBalles[i], e->joueur.pos)
            && positions_egales(b->pos, e->anciennePosJoueur)) {
            return 1;
        }
    }

    return 0;
}
