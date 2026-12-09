/* Tests simples du coeur du jeu, lancés avec "make test". */
#include "ball.h"
#include "blocks.h"
#include "level.h"
#include "password.h"
#include "player.h"
#include "save.h"
#include "timer.h"
#include "types.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_chemins_et_niveaux(void)
{
    char chemin[64];
    int numero;

    for (numero = 1; numero <= NB_NIVEAUX; ++numero) {
        char attendu[64];
        Niveau niveau;
        Joueur joueur = {0};

        assert(chemin_niveau(numero, chemin, sizeof(chemin)));
        (void)snprintf(attendu, sizeof(attendu), "levels/niveau%d.txt", numero);
        assert(strcmp(chemin, attendu) == 0);
        assert(reinitialiser_niveau(numero, &niveau, &joueur));
        assert(niveau.numero == numero);
        assert(niveau.oiseauxRestants == 4);
        assert(niveau.plateau[0][0] == OISEAU);
        assert(niveau.plateau[0][NB_COLONNES - 1] == OISEAU);
        assert(niveau.plateau[NB_LIGNES - 1][0] == OISEAU);
        assert(niveau.plateau[NB_LIGNES - 1][NB_COLONNES - 1] == OISEAU);
        assert(niveau.nbBalles >= 1 && niveau.nbBalles <= MAX_BALLES);
    }
    assert(!chemin_niveau(0, chemin, sizeof(chemin)));
    assert(!chemin_niveau(NB_NIVEAUX + 1, chemin, sizeof(chemin)));
    assert(!chemin_niveau(1, NULL, sizeof(chemin)));
    assert(!charger_niveau("levels/fichier_absent.txt", &(Niveau){0}));
}

static void test_blocs(void)
{
    Niveau niveau = {0};
    EtatPartie e = {0};
    Position bloc = {2, 2};

    niveau.plateau[2][2] = BLOC_POUSSABLE;
    assert(pousser_bloc(&niveau, bloc, 1, 0));
    assert(niveau.plateau[2][3] == BLOC_POUSSABLE);
    assert(niveau.plateau[2][2] == VIDE);
    bloc.x = 3;
    assert(!pousser_bloc(&niveau, bloc, 1, 0));
    assert(pousser_bloc(&niveau, bloc, -1, 0));

    memset(&niveau, 0, sizeof(niveau));
    niveau.plateau[2][3] = BLOC_FLECHE;
    niveau.directionsFleches[2][3] = DIR_DROITE;
    niveau.plateau[2][8] = BLOC_INVINCIBLE;
    bloc = (Position){3, 2};
    assert(pousser_bloc(&niveau, bloc, 1, 0));
    assert(niveau.plateau[2][7] == BLOC_FLECHE);
    assert(niveau.plateau[2][8] == BLOC_INVINCIBLE);

    e.bloc5Visible = 1;
    e.dernierTickBlocMs = 1000U;
    mettre_a_jour_blocs(&e, 1000U + DELAI_BLOC_TEMPORAIRE_MS);
    assert(e.bloc5Visible == 0);
    e.enPause = 1;
    mettre_a_jour_blocs(&e, 1000U + 2U * DELAI_BLOC_TEMPORAIRE_MS);
    assert(e.bloc5Visible == 0);
}

static void test_joueur(void)
{
    EtatPartie e = {0};

    e.enCours = 1;
    e.bloc5Visible = 1;
    assert(reinitialiser_niveau(1, &e.niveau, &e.joueur));
    deplacer_snoopy(&e, 'U');
    assert(e.joueur.pos.x == 9 && e.joueur.pos.y == 5);
    deplacer_snoopy(&e, 'L');
    assert(e.joueur.pos.x == 8 && e.joueur.pos.y == 5);

    e.joueur.pos = (Position){5, 5};
    e.niveau.plateau[6][5] = BLOC_PIEGE;
    deplacer_snoopy(&e, 'D');
    assert(e.viePerdue);

    e.viePerdue = 0;
    e.niveau.plateau[6][5] = BLOC_TEMPORAIRE;
    e.joueur.pos = (Position){5, 5};
    e.bloc5Visible = 1;
    deplacer_snoopy(&e, 'D');
    assert(e.joueur.pos.y == 5);
    e.bloc5Visible = 0;
    deplacer_snoopy(&e, 'D');
    assert(e.joueur.pos.y == 6);

    e.niveau.plateau[6][6] = OISEAU;
    deplacer_snoopy(&e, 'R');
    assert(e.joueur.oiseauxRecuperes == 1);
    assert(e.niveau.plateau[6][6] == VIDE);

    e.joueur.direction = DIR_DROITE;
    e.niveau.plateau[e.joueur.pos.y][e.joueur.pos.x + 1] = BLOC_CASSABLE;
    assert(casser_bloc(&e));
    assert(!casser_bloc(&e));
}

static void test_balles_timer(void)
{
    Niveau niveau = {0};
    Balle balle = {{0, 0}, -1, -1};
    EtatPartie e = {0};

    deplacer_balle(&niveau, &balle);
    assert(balle.pos.x == 1 && balle.pos.y == 1);

    e.niveau.nbBalles = 1;
    e.niveau.balles[0].pos = (Position){1, 0};
    e.anciennePosJoueur = (Position){1, 0};
    e.joueur.pos = (Position){0, 1};
    e.anciennesPositionsBalles[0] = (Position){0, 1};
    e.collisionHistoriqueValide = 1;
    assert(detecter_collision(&e));
    assert(!detecter_collision(NULL));

    e.enCours = 1;
    e.tempsRestant = 120;
    e.dernierTickTimerMs = 1000U;
    basculer_pause(&e, 2000U);
    mettre_a_jour_timer(&e, 5000U);
    assert(e.tempsRestant == 120);
    basculer_pause(&e, 7000U);
    mettre_a_jour_timer(&e, 8000U);
    assert(e.tempsRestant == 118);
}

static void test_password_sauvegarde(void)
{
    EtatPartie source = {0};
    EtatPartie charge = {0};
    char mot[8];

    assert(generer_mot_de_passe(4, mot, sizeof(mot)));
    assert(strcmp(mot, "SNO4") == 0);
    assert(niveau_depuis_mot_de_passe("sno4") == 4);
    assert(niveau_depuis_mot_de_passe("FAUX") == 0);
    assert(!charger_partie(&charge, "fichier_absent_test"));

    source.joueur.vies = VIES_INITIAL;
    source.tempsRestant = TEMPS_NIVEAU_SECONDES;
    source.bloc5Visible = 1;
    assert(reinitialiser_niveau(1, &source.niveau, &source.joueur));
    source.joueur.vies = 2;
    source.joueur.score = 700;
    assert(sauvegarder_partie(&source, "test_core"));
    assert(charger_partie(&charge, "test_core"));
    assert(charge.niveau.numero == 1);
    assert(charge.joueur.vies == 2);
    assert(charge.joueur.score == 700);
    assert(remove("saves/test_core.sav") == 0);
}

int main(void)
{
    assert(NB_LIGNES == 10 && NB_COLONNES == 20);
    test_chemins_et_niveaux();
    test_blocs();
    test_joueur();
    test_balles_timer();
    test_password_sauvegarde();
    (void)puts("Tous les tests du coeur : OK");
    return 0;
}
