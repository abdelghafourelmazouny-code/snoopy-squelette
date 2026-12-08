/* game.c : Boucle de jeu et enchainement des niveaux */
#include "game.h"
#include "ball.h"
#include "timer.h"
#include <stdio.h>
#include <ctype.h>
#include <conio.h>
#include <windows.h>

#define OISEAUX_REQUIS 4

extern int charger_niveau(const char *chemin, Niveau *n);
extern void afficher_jeu(const EtatPartie *e);
extern int charger_niveau3_depuis_fichier(const char *chemin, Niveau *n);
extern int casser_bloc_niveau3(Niveau *n, Position snoopy, Direction dir);
extern int verifier_piege_niveau3(const Niveau *n, int x, int y);

static uint64_t obtenir_temps_ms(void) {
    return (uint64_t)GetTickCount64();
}

static int charger_et_preparer_niveau(EtatPartie *e, int numNiveau) {
    char chemin[64];
    snprintf(chemin, sizeof(chemin), "niveau%d.txt", numNiveau);

    int ok = 0;
    if (numNiveau == 3) {
        ok = charger_niveau3_depuis_fichier(chemin, &e->niveau);
    } else {
        ok = charger_niveau(chemin, &e->niveau);
    }

    if (!ok) {
        return 0;
    }

    e->niveau.numero = numNiveau;
    e->joueur.pos = e->niveau.departJoueur;
    e->joueur.oiseauxRecuperes = 0;
    e->joueur.invincible = 0;
    e->joueur.direction = DIR_DROITE;

    e->tempsRestant = TEMPS_NIVEAU_SECONDES;
    e->enPause = 0;
    e->enCours = 1;
    e->viePerdue = 0;
    e->bloc5Visible = e->niveau.blocsTemporairesVisibles;

    uint64_t now = obtenir_temps_ms();
    e->dernierTickTimerMs = now;
    e->dernierTickBalleMs = now;
    e->dernierTickBlocMs = now;
    e->instantPauseMs = 0;

    e->anciennePosJoueur = e->joueur.pos;
    for (int i = 0; i < MAX_BALLES; i++) {
        e->anciennesPositionsBalles[i] = e->niveau.balles[i].pos;
    }
    e->collisionHistoriqueValide = 1;

    return 1;
}

static void enregistrer_historique(EtatPartie *e) {
    e->anciennePosJoueur = e->joueur.pos;
    for (int i = 0; i < MAX_BALLES; i++) {
        e->anciennesPositionsBalles[i] = e->niveau.balles[i].pos;
    }
    e->collisionHistoriqueValide = 1;
}

static void tenter_deplacement_snoopy(EtatPartie *e, Direction dir) {
    int dx = 0, dy = 0;
    if (dir == DIR_HAUT) dy = -1;
    else if (dir == DIR_BAS) dy = 1;
    else if (dir == DIR_GAUCHE) dx = -1;
    else if (dir == DIR_DROITE) dx = 1;

    e->joueur.direction = dir;
    int nx = e->joueur.pos.x + dx;
    int ny = e->joueur.pos.y + dy;

    /* Interdiction de sortir de la grille 10x20 */
    if (nx < 0 || nx >= NB_COLONNES || ny < 0 || ny >= NB_LIGNES) {
        return;
    }

    /* Bloc piege : fait perdre une vie si le joueur n'est pas invincible */
    if (verifier_piege_niveau3(&e->niveau, nx, ny)) {
        if (!e->joueur.invincible) {
            e->viePerdue = 1;
        }
        return;
    }

    int caseCible = e->niveau.plateau[ny][nx];

    /* Bloc temporaire invisible : traversable */
    if (caseCible == BLOC_TEMPORAIRE && !e->bloc5Visible) {
        caseCible = VIDE;
    }

    /* Obstacles non traversables */
    if (caseCible == BLOC_CASSABLE || caseCible == BLOC_INVINCIBLE ||
        caseCible == BLOC_TEMPORAIRE || caseCible == BLOC_POUSSABLE ||
        caseCible == BLOC_FLECHE) {
        return;
    }

    if (caseCible == OISEAU) {
        e->joueur.oiseauxRecuperes++;
        if (e->niveau.oiseauxRestants > 0) {
            e->niveau.oiseauxRestants--;
        }
        e->niveau.plateau[ny][nx] = VIDE;
    }

    enregistrer_historique(e);
    e->joueur.pos.x = nx;
    e->joueur.pos.y = ny;

    if (detecter_collision(e)) {
        e->viePerdue = 1;
    }
}

int demarrer_nouvelle_partie(EtatPartie *e) {
    if (!e) {
        return 0;
    }

    e->joueur.vies = VIES_INITIAL;
    e->joueur.score = 0;
    e->joueur.oiseauxRecuperes = 0;
    e->joueur.invincible = 0;
    e->joueur.direction = DIR_DROITE;

    if (!charger_et_preparer_niveau(e, 1)) {
        return 0;
    }

    return executer_partie(e);
}

int executer_partie(EtatPartie *e) {
    if (!e) {
        return 0;
    }

    e->enCours = 1;
    e->viePerdue = 0;
    uint64_t nowInit = obtenir_temps_ms();
    e->dernierTickTimerMs = nowInit;
    e->dernierTickBalleMs = nowInit;
    e->dernierTickBlocMs = nowInit;

    while (e->enCours && e->joueur.vies > 0) {
        uint64_t maintenant = obtenir_temps_ms();

        /* 1. Mise a jour du chronometre */
        mettre_a_jour_timer(e, maintenant);
        if (!e->enPause && e->tempsRestant <= 0) {
            e->viePerdue = 1;
        }

        /* 2. Mise a jour des blocs temporaires (type 5) */
        if (!e->enPause && (maintenant - e->dernierTickBlocMs >= DELAI_BLOC_TEMPORAIRE_MS)) {
            e->dernierTickBlocMs = maintenant;
            e->bloc5Visible = !e->bloc5Visible;
            e->niveau.blocsTemporairesVisibles = e->bloc5Visible;
        }

        /* 3. Deplacement des balles (type 8) */
        if (!e->enPause && (maintenant - e->dernierTickBalleMs >= DELAI_BALLE_MS)) {
            e->dernierTickBalleMs = maintenant;
            enregistrer_historique(e);
            for (int i = 0; i < e->niveau.nbBalles && i < MAX_BALLES; i++) {
                deplacer_balle(&e->niveau, &e->niveau.balles[i]);
            }
            if (detecter_collision(e)) {
                e->viePerdue = 1;
            }
        }

        /* 4. Gestion de la perte d'une vie */
        if (e->viePerdue) {
            e->joueur.vies--;
            e->viePerdue = 0;

            if (e->joueur.vies <= 0) {
                e->joueur.vies = 0;
                e->enCours = 0;
                printf("\n=== GAME OVER === Score final : %d\n", e->joueur.score);
                Sleep(1500);
                break;
            }

            printf("\nVie perdue ! Vies restantes : %d\n", e->joueur.vies);
            Sleep(1000);
            if (!charger_et_preparer_niveau(e, e->niveau.numero)) {
                return 0;
            }
            continue;
        }

        /* 5. Lecture clavier non bloquante */
        if (_kbhit()) {
            char touche = (char)tolower(_getch());

            if (touche == 'p') {
                basculer_pause(e, obtenir_temps_ms());
            } else if (touche == 's') {
                /* Retour au menu principal pour sauvegarde */
                e->enCours = 0;
                break;
            } else if (!e->enPause) {
                if (touche == 'z') {
                    tenter_deplacement_snoopy(e, DIR_HAUT);
                } else if (touche == 'q') {
                    tenter_deplacement_snoopy(e, DIR_GAUCHE);
                } else if (touche == 'd') {
                    tenter_deplacement_snoopy(e, DIR_DROITE);
                } else if (touche == 'x') {
                    tenter_deplacement_snoopy(e, DIR_BAS);
                } else if (touche == 'e') {
                    casser_bloc_niveau3(&e->niveau, e->joueur.pos, (Direction)e->joueur.direction);
                }
            }
        }

        /* 6. Condition de victoire : 4 oiseaux recuperes */
        if (e->joueur.oiseauxRecuperes >= OISEAUX_REQUIS) {
            int bonus = e->tempsRestant * SCORE_PAR_SECONDE_RESTANTE;
            e->joueur.score += bonus;
            printf("\nNiveau %d termine ! +%d pts | Score : %d\n",
                   e->niveau.numero, bonus, e->joueur.score);
            Sleep(1200);

            if (e->niveau.numero >= NB_NIVEAUX) {
                printf("\nFelicitations ! Tous les niveaux sont termines !\n");
                e->enCours = 0;
                break;
            }

            if (!charger_et_preparer_niveau(e, e->niveau.numero + 1)) {
                return 0;
            }
        }

        /* 7. Affichage de la partie */
        afficher_jeu(e);
        Sleep(30);
    }

    return 1;
}
