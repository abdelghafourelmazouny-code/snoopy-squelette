/* test_core.c : tests simples lances avec "make test" */
#include "types.h"
#include "level.h"
#include "player.h"
#include "blocks.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

/* ===== Membre B : chargement et deplacements (debut) ===== */

/* Verifie les chemins valides et le rejet des numeros aberrants. */
static void tester_membre_b_chemins(void)
{
    char chemin[64];
    int numero;

    for (numero = 1; numero <= NB_NIVEAUX; ++numero) {
        char attendu[64];

        assert(chemin_niveau(numero, chemin, sizeof(chemin)) == 1);
        (void)snprintf(attendu, sizeof(attendu), "levels/niveau%d.txt", numero);
        assert(strcmp(chemin, attendu) == 0);
    }
    assert(chemin_niveau(0, chemin, sizeof(chemin)) == 0);
    assert(chemin_niveau(NB_NIVEAUX + 1, chemin, sizeof(chemin)) == 0);
    assert(chemin_niveau(1, NULL, sizeof(chemin)) == 0);
    assert(chemin_niveau(1, chemin, 0U) == 0);
}

/* Verifie le contenu du niveau 2 : mur central et blocs poussables. */
static void tester_membre_b_niveau2(const Niveau *n)
{
    int x;
    int y;
    int poussables = 0;

    assert(n->numero == 2);
    for (y = 0; y < NB_LIGNES; ++y) {
        if (y == 5) {
            assert(n->plateau[y][10] == VIDE);
        } else {
            assert(n->plateau[y][10] == BLOC_INVINCIBLE);
        }
    }
    for (y = 0; y < NB_LIGNES; ++y) {
        for (x = 0; x < NB_COLONNES; ++x) {
            if (n->plateau[y][x] == BLOC_POUSSABLE) {
                ++poussables;
            }
        }
    }
    assert(poussables >= 1);
}

/* Charge tous les niveaux et controle les invariants du CDC. */
static void tester_membre_b_niveaux(void)
{
    int numero;
    Niveau tmp;

    assert(charger_niveau("levels/fichier_absent.txt", &tmp) == 0);
    for (numero = 1; numero <= NB_NIVEAUX; ++numero) {
        Niveau niveau;
        Joueur joueur;

        memset(&joueur, 0, sizeof(joueur));
        joueur.vies = VIES_INITIAL;
        joueur.score = 500;
        assert(reinitialiser_niveau(numero, &niveau, &joueur) == 1);
        assert(niveau.numero == numero);
        assert(niveau.oiseauxRestants == 4);
        assert(niveau.plateau[0][0] == OISEAU);
        assert(niveau.plateau[0][NB_COLONNES - 1] == OISEAU);
        assert(niveau.plateau[NB_LIGNES - 1][0] == OISEAU);
        assert(niveau.plateau[NB_LIGNES - 1][NB_COLONNES - 1] == OISEAU);
        assert(niveau.nbBalles >= 1 && niveau.nbBalles <= MAX_BALLES);
        /* Vies et score conserves, joueur replace au depart. */
        assert(joueur.vies == VIES_INITIAL && joueur.score == 500);
        assert(joueur.pos.x == niveau.departJoueur.x);
        assert(joueur.pos.y == niveau.departJoueur.y);
        assert(niveau_resolu(&niveau, &joueur) == 0);
        if (numero == 2) {
            tester_membre_b_niveau2(&niveau);
        }
    }
    {
        /* Sans oiseau restant et 4 ramasses, le niveau est resolu. */
        Niveau niveau;
        Joueur joueur;

        memset(&niveau, 0, sizeof(niveau));
        memset(&joueur, 0, sizeof(joueur));
        niveau.oiseauxRestants = 0;
        joueur.oiseauxRecuperes = 4;
        assert(niveau_resolu(&niveau, &joueur) == 1);
    }
}

/* Verifie poussees uniques, glissades et bascule des temporaires. */
static void tester_membre_b_blocs(void)
{
    Niveau niveau;
    Position bloc = {2, 2};

    memset(&niveau, 0, sizeof(niveau));
    niveau.plateau[2][2] = BLOC_POUSSABLE;
    assert(pousser_bloc(&niveau, bloc, 1, 0) == 1);
    assert(niveau.plateau[2][3] == BLOC_POUSSABLE);
    assert(niveau.plateau[2][2] == VIDE);
    bloc.x = 3;
    /* Meme direction interdite, autre direction autorisee. */
    assert(pousser_bloc(&niveau, bloc, 1, 0) == 0);
    assert(pousser_bloc(&niveau, bloc, -1, 0) == 1);

    /* On ne pousse ni sur un oiseau, ni hors du plateau. */
    memset(&niveau, 0, sizeof(niveau));
    niveau.plateau[2][2] = BLOC_POUSSABLE;
    niveau.plateau[2][3] = OISEAU;
    bloc.x = 2;
    assert(pousser_bloc(&niveau, bloc, 1, 0) == 0);
    memset(&niveau, 0, sizeof(niveau));
    niveau.plateau[4][NB_COLONNES - 1] = BLOC_POUSSABLE;
    bloc.x = NB_COLONNES - 1;
    bloc.y = 4;
    assert(pousser_bloc(&niveau, bloc, 1, 0) == 0);

    /* Une fleche glisse jusqu'a l'obstacle, dans SA direction. */
    memset(&niveau, 0, sizeof(niveau));
    niveau.plateau[2][3] = BLOC_FLECHE;
    niveau.directionsFleches[2][3] = DIR_DROITE;
    niveau.plateau[2][8] = BLOC_INVINCIBLE;
    bloc.x = 3;
    bloc.y = 2;
    assert(pousser_bloc(&niveau, bloc, 1, 0) == 1);
    assert(niveau.plateau[2][7] == BLOC_FLECHE);
    assert(niveau.plateau[2][8] == BLOC_INVINCIBLE);

    {
        /* Les temporaires basculent toutes les 3 s, sauf en pause. */
        EtatPartie e;

        memset(&e, 0, sizeof(e));
        e.bloc5Visible = 1;
        e.dernierTickBlocMs = 1000U;
        mettre_a_jour_blocs(&e, 1000U + DELAI_BLOC_TEMPORAIRE_MS);
        assert(e.bloc5Visible == 0);
        e.enPause = 1;
        mettre_a_jour_blocs(&e, 1000U + 2U * DELAI_BLOC_TEMPORAIRE_MS);
        assert(e.bloc5Visible == 0);
    }
}

/* Verifie deplacements, pieges, ramassage et casse des blocs. */
static void tester_membre_b_joueur(void)
{
    EtatPartie e;

    memset(&e, 0, sizeof(e));
    e.enCours = 1;
    e.bloc5Visible = 1;
    assert(reinitialiser_niveau(1, &e.niveau, &e.joueur) == 1);
    /* Niveau 1 : depart (9,5), voisins libres. */
    deplacer_snoopy(&e, 'U');
    assert(e.joueur.pos.x == 9 && e.joueur.pos.y == 4);
    /* 'L' = code GAUCHE, 'l' = touche DROITE (contrat player.h). */
    deplacer_snoopy(&e, 'L');
    assert(e.joueur.pos.x == 8 && e.joueur.pos.y == 4);
    deplacer_snoopy(&e, 'l');
    assert(e.joueur.pos.x == 9 && e.joueur.pos.y == 4);
    /* Touche inconnue et pause : aucun mouvement. */
    deplacer_snoopy(&e, 'z');
    assert(e.joueur.pos.x == 9 && e.joueur.pos.y == 4);
    e.enPause = 1;
    deplacer_snoopy(&e, 'U');
    assert(e.joueur.pos.y == 4);
    e.enPause = 0;
    /* Un piege fait perdre une vie. */
    e.joueur.pos.x = 5;
    e.joueur.pos.y = 5;
    e.niveau.plateau[6][5] = BLOC_PIEGE;
    deplacer_snoopy(&e, 'D');
    assert(e.viePerdue == 1);
    e.viePerdue = 0;
    /* Temporaire visible = mur, invisible = passage. */
    e.niveau.plateau[6][5] = BLOC_TEMPORAIRE;
    e.joueur.pos.x = 5;
    e.joueur.pos.y = 5;
    e.bloc5Visible = 1;
    deplacer_snoopy(&e, 'D');
    assert(e.joueur.pos.y == 5);
    e.bloc5Visible = 0;
    deplacer_snoopy(&e, 'D');
    assert(e.joueur.pos.y == 6);
    /* Ramassage d'un oiseau. */
    e.niveau.plateau[6][6] = OISEAU;
    {
        int avant = e.joueur.oiseauxRecuperes;

        deplacer_snoopy(&e, 'R');
        assert(e.joueur.oiseauxRecuperes == avant + 1);
        assert(e.niveau.plateau[6][6] == VIDE);
    }
    /* Casse du bloc devant Snoopy. */
    e.joueur.direction = DIR_DROITE;
    e.niveau.plateau[e.joueur.pos.y][e.joueur.pos.x + 1] = BLOC_CASSABLE;
    assert(casser_bloc(&e) == 1);
    assert(e.niveau.plateau[e.joueur.pos.y][e.joueur.pos.x + 1] == VIDE);
    assert(casser_bloc(&e) == 0);
}

/* ===== Membre B : chargement et deplacements (fin) ===== */

int main(void)
{
    assert(NB_LIGNES == 10 && NB_COLONNES == 20);
    /* ===== Membre B : appels (debut) ===== */
    tester_membre_b_chemins();
    tester_membre_b_niveaux();
    tester_membre_b_blocs();
    tester_membre_b_joueur();
    (void)puts("Tests Membre B : OK");
    /* ===== Membre B : appels (fin) ===== */
    (void)puts("Tests : OK");
    return 0;
}
