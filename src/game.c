

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "game.h"
#include "ball.h"
#include "timer.h"
#include "console.h"
#include "display.h"
#include "level.h"
#include "player.h"
#include "blocks.h"
#include "save.h"
#include "password.h"
#include "score.h"


#define GAME_TOUCHE_PAUSE   'p'
#define GAME_TOUCHE_CASSER  'c'
#define GAME_TOUCHE_SAUVER  's'   /* impose par le sujet */
#define GAME_TOUCHE_QUITTER 'x'   /* abandonne la partie et retourne au menu */

#define PERIODE_BOUCLE_MS 20u


#define DELAI_PERTE_VIE_MS 600u


#define LIGNE_PAUSE (NB_LIGNES + 6)
#define LIGNE_AIDE  (NB_LIGNES + 7)


#define AFFICHER_AIDE_TOUCHES 1


typedef enum {
    NIVEAU_GAGNE,       
    NIVEAU_VIE_PERDUE,  
    NIVEAU_SAUVEGARDE,  
    NIVEAU_ABANDON     
} ResultatNiveau;


static void attendre_touche(void)
{
    console_pause_ms(300);
    while (console_lire_touche() != 0) {
       
    }
    while (console_lire_touche() == 0) {
        console_pause_ms(PERIODE_BOUCLE_MS);
    }
}


static void ecran_message(const char *l1, const char *l2, const char *l3)
{
    console_effacer();
    console_couleur(COULEUR_DEFAUT);
    printf("\n\n  %s\n", l1);
    if (l2 != NULL) {
        printf("  %s\n", l2);
    }
    if (l3 != NULL) {
        printf("  %s\n", l3);
    }
    printf("\n  (appuyez sur une touche)\n");
    fflush(stdout);
    attendre_touche();
    console_effacer();
    reinitialiser_affichage();
}


static void afficher_message_pause(int actif)
{
    console_positionner(0, LIGNE_PAUSE);
    console_couleur(COULEUR_DEFAUT);
    printf("%-20s", actif ? "*** PAUSE ***" : "");
    fflush(stdout);
}


static void afficher_aide(void)
{
#if AFFICHER_AIDE_TOUCHES
    console_positionner(0, LIGNE_AIDE);
    console_couleur(COULEUR_DEFAUT);
    printf("i/k/j/l ou fleches : deplacer | %c : casser | %c : pause | %c : sauver | %c : quitter",
           GAME_TOUCHE_CASSER, GAME_TOUCHE_PAUSE, GAME_TOUCHE_SAUVER, GAME_TOUCHE_QUITTER);
    fflush(stdout);
#endif
}


static void redessiner(const EtatPartie *e)
{
    afficher_plateau(&e->niveau, &e->joueur, e->tempsRestant);
    afficher_message_pause(e->enPause);
}


static void proposer_enregistrement_score(const EtatPartie *e)
{
    char nom[32];

    if (e->joueur.score <= 0) {
        return;
    }
    console_effacer();
    printf("\n  Score final : %d\n", e->joueur.score);
    printf("  Nom pour le tableau des scores (vide = ignorer) : ");
    fflush(stdout);
    if (console_lire_ligne(nom, sizeof nom)) {
        nom[strcspn(nom, "\r\n")] = '\0';
        if (nom[0] != '\0') {
            enregistrer_score(nom, e->joueur.score);
        }
    }
    console_effacer();
    reinitialiser_affichage();
}


static void synchroniser_historique(EtatPartie *e)
{
    int i;
    int nb = e->niveau.nbBalles;

    if (nb > MAX_BALLES) {
        nb = MAX_BALLES;
    }
    e->anciennePosJoueur = e->joueur.pos;
    for (i = 0; i < nb; i++) {
        e->anciennesPositionsBalles[i] = e->niveau.balles[i].pos;
    }
    e->collisionHistoriqueValide = 1;
}


static void rebaser_chronos(EtatPartie *e, uint64_t maintenantMs)
{
    e->enPause = 0;
    e->enCours = 1;
    e->viePerdue = 0;
    e->instantPauseMs = 0;
    e->dernierTickTimerMs = maintenantMs;
    e->dernierTickBalleMs = maintenantMs;
    e->dernierTickBlocMs = maintenantMs;
    synchroniser_historique(e);
}


static int charger_niveau_courant(EtatPartie *e, int numero)
{
    int vies = e->joueur.vies;
    int score = e->joueur.score;

    if (!reinitialiser_niveau(numero, &e->niveau, &e->joueur)) {
        return 0;
    }
    e->niveau.numero = numero;
    e->joueur.vies = vies;
    e->joueur.score = score;
    e->joueur.invincible = 0;
    return 1;
}


static void preparer_niveau_neuf(EtatPartie *e)
{
    e->tempsRestant = TEMPS_NIVEAU_SECONDES;
    e->bloc5Visible = 1;                     
    e->niveau.blocsTemporairesVisibles = 1;
    rebaser_chronos(e, console_temps_ms());
}


static char touche_vers_direction(int touche)
{
    switch (touche) {
        case TOUCHE_HAUT:   return 'U';
        case TOUCHE_BAS:    return 'D';
        case TOUCHE_GAUCHE: return 'L';
        case TOUCHE_DROITE: return 'R';
        case 'i': case 'k': case 'j': case 'l':
            return (char)touche;
        default:
            return 0;
    }
}


static int sauvegarder_en_cours(EtatPartie *e, int *aRedessiner)
{
    char nom[64];
    int etaitEnPause = e->enPause;

    mettre_a_jour_timer(e, console_temps_ms());
    if (!etaitEnPause) {
        basculer_pause(e, console_temps_ms());  
    }

    console_effacer();
    printf("\n  Nom du fichier de sauvegarde : ");
    fflush(stdout);
    if (console_lire_ligne(nom, sizeof nom)) {
        nom[strcspn(nom, "\r\n")] = '\0';
        if (nom[0] != '\0' && sauvegarder_partie(e, nom)) {
            return 1;
        }
    }

    printf("\n  Echec de la sauvegarde : la partie continue.\n");
    fflush(stdout);
    console_pause_ms(1200);
    console_effacer();
    reinitialiser_affichage();
    afficher_aide();
    if (!etaitEnPause) {
        basculer_pause(e, console_temps_ms());
    }
    *aRedessiner = 1;
    return 0;
}


static int traiter_touche(EtatPartie *e, int touche, int *aRedessiner, ResultatNiveau *res)
{
    int c = (touche > 0 && touche < 128) ? tolower(touche) : touche;
    char dir;

    if (c == GAME_TOUCHE_PAUSE) {
        basculer_pause(e, console_temps_ms());
        afficher_message_pause(e->enPause);
        *aRedessiner = 1;
        return 0;
    }
    if (c == GAME_TOUCHE_QUITTER) {
        *res = NIVEAU_ABANDON;
        return 1;
    }
    if (c == GAME_TOUCHE_SAUVER) {
        if (sauvegarder_en_cours(e, aRedessiner)) {
            *res = NIVEAU_SAUVEGARDE;
            return 1;
        }
        return 0;
    }

    if (e->enPause) {
        return 0;                       

        
    }

    dir = touche_vers_direction(c);
    if (dir != 0) {
        deplacer_snoopy(e, dir);
        *aRedessiner = 1;
    } else if (c == GAME_TOUCHE_CASSER) {
        if (casser_bloc(e)) {
            *aRedessiner = 1;
        }
    }
    return 0;
}


static ResultatNiveau jouer_niveau(EtatPartie *e, const char **cause)
{
    int aRedessiner = 1;
    int i;
    int nb;

    *cause = "";
    console_effacer();
    reinitialiser_affichage();
    afficher_aide();

    while (e->enCours) {
        uint64_t maintenant;
        int touche;

        /* ---------- 1. Clavier ---------- */
        touche = console_lire_touche();
        if (touche != 0) {
            ResultatNiveau res = NIVEAU_ABANDON;
            if (traiter_touche(e, touche, &aRedessiner, &res)) {
                return res;
            }
        }

    
        maintenant = console_temps_ms();
        if (!e->enPause) {
            int ancienTemps = e->tempsRestant;
            int ancienBloc = e->bloc5Visible;

            mettre_a_jour_timer(e, maintenant);
            mettre_a_jour_blocs(e, maintenant);
            if (e->tempsRestant != ancienTemps || e->bloc5Visible != ancienBloc) {
                aRedessiner = 1;
            }

            if (maintenant >= e->dernierTickBalleMs
                && maintenant - e->dernierTickBalleMs >= DELAI_BALLE_MS) {
                nb = e->niveau.nbBalles;
                if (nb > MAX_BALLES) {
                    nb = MAX_BALLES;
                }
                for (i = 0; i < nb; i++) {
                    deplacer_balle(&e->niveau, &e->niveau.balles[i]);
                }
                e->dernierTickBalleMs += DELAI_BALLE_MS;
                
                if (maintenant - e->dernierTickBalleMs >= DELAI_BALLE_MS) {
                    e->dernierTickBalleMs = maintenant;
                }
                aRedessiner = 1;
            }
        }

      
        if (!e->joueur.invincible && detecter_collision(e)) {
            *cause = "La balle a touche Snoopy !";
            redessiner(e);
            console_pause_ms(DELAI_PERTE_VIE_MS);
            return NIVEAU_VIE_PERDUE;
        }
        if (niveau_resolu(&e->niveau, &e->joueur)) {
            redessiner(e);
            return NIVEAU_GAGNE;
        }
        if (e->viePerdue) {
            *cause = (e->tempsRestant <= 0) ? "Temps ecoule !" : "Snoopy a marche sur un piege !";
            redessiner(e);
            console_pause_ms(DELAI_PERTE_VIE_MS);
            return NIVEAU_VIE_PERDUE;
        }

      
        synchroniser_historique(e);
        if (aRedessiner) {
            redessiner(e);
            aRedessiner = 0;
        }
        console_pause_ms(PERIODE_BOUCLE_MS);
    }

    return NIVEAU_ABANDON;
}


int demarrer_nouvelle_partie(EtatPartie *e)
{
    if (e == NULL) {
        return 0;
    }
    memset(e, 0, sizeof *e);
    e->joueur.vies = VIES_INITIAL;
    e->joueur.score = 0;
    if (!charger_niveau_courant(e, 1)) {
        return 0;
    }
    preparer_niveau_neuf(e);
    return 1;
}


int executer_partie(EtatPartie *e)
{
    if (e == NULL || e->niveau.numero < 1 || e->niveau.numero > NB_NIVEAUX
        || e->joueur.vies <= 0) {
        return 0;
    }

   
    if (e->tempsRestant <= 0) {
        e->tempsRestant = TEMPS_NIVEAU_SECONDES;
    }
    rebaser_chronos(e, console_temps_ms());

    for (;;) {
        const char *cause = "";
        char l1[96];
        char l2[96];
        char mdp[32];
        ResultatNiveau res = jouer_niveau(e, &cause);

        if (res == NIVEAU_GAGNE) {
            int gain = e->tempsRestant * SCORE_PAR_SECONDE_RESTANTE;

            e->joueur.score += gain;
            snprintf(l1, sizeof l1, "NIVEAU %d TERMINE !  +%d points (score : %d)",
                     e->niveau.numero, gain, e->joueur.score);

            if (e->niveau.numero >= NB_NIVEAUX) {
                ecran_message(l1, "Bravo, vous avez termine le jeu !", NULL);
                proposer_enregistrement_score(e);
                return 1;
            }

            e->niveau.numero++;
            if (generer_mot_de_passe(e->niveau.numero, mdp, sizeof mdp)) {
                snprintf(l2, sizeof l2, "Code d'acces du niveau %d : %s", e->niveau.numero, mdp);
                ecran_message(l1, l2, NULL);
            } else {
                ecran_message(l1, NULL, NULL);
            }
            if (!charger_niveau_courant(e, e->niveau.numero)) {
                return 0;
            }
            preparer_niveau_neuf(e);

        } else if (res == NIVEAU_VIE_PERDUE) {
            e->joueur.vies--;
            if (e->joueur.vies <= 0) {
                console_effacer();
                afficher_game_over();
                attendre_touche();
                proposer_enregistrement_score(e);
                return 1;                        
            }
            snprintf(l2, sizeof l2, "Vies restantes : %d - le niveau recommence.", e->joueur.vies);
            ecran_message(cause, l2, NULL);
            if (!charger_niveau_courant(e, e->niveau.numero)) {
                return 0;
            }
            preparer_niveau_neuf(e);

        } else {
            return 1;                            
        }
    }
}
