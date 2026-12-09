/* main.c : point d'entree, boucle du menu */
#include "console.h"
#include "display.h"
#include "game.h"
#include "level.h"
#include "menu.h"
#include "password.h"
#include "save.h"
#include "score.h"
#include "types.h"

#include <stdio.h>
#include <string.h>

static void demarrer_niveau_depuis_code(int numero)
{
    EtatPartie partie;

    memset(&partie, 0, sizeof(partie));
    partie.joueur.vies = VIES_INITIAL;
    partie.joueur.score = 0;
    if (reinitialiser_niveau(numero, &partie.niveau, &partie.joueur)) {
        partie.tempsRestant = TEMPS_NIVEAU_SECONDES;
        partie.bloc5Visible = 1;
        partie.niveau.blocsTemporairesVisibles = 1;
        partie.enCours = 1;
        (void)executer_partie(&partie);
    } else {
        console_effacer();
        (void)puts("\n  Impossible de charger ce niveau.");
        console_pause_ms(800);
    }
}

static void saisir_nom(char *buffer, size_t taille, const char *invite)
{
    console_effacer();
    (void)printf("\n  %s : ", invite);
    (void)fflush(stdout);
    if (!console_lire_ligne(buffer, taille)) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\r\n")] = '\0';
}

int main(void)
{
    int choix;

    if (console_initialiser() == 0) {
        (void)fprintf(stderr, "Erreur: console impossible a initialiser.\n");
        return 1;
    }
    /* On boucle sur le menu jusqu'a "Quitter" */
    while ((choix = afficher_menu()) != MENU_QUITTER) {
        switch (choix) {
        case MENU_REGLES:          afficher_regles(); break;
        case MENU_NOUVELLE_PARTIE: {
            EtatPartie partie;

            if (demarrer_nouvelle_partie(&partie)) {
                (void)executer_partie(&partie);
            }
            break;
        }
        case MENU_CHARGER_PARTIE: {
            EtatPartie partie;
            char nom[64];

            saisir_nom(nom, sizeof(nom), "Nom de la sauvegarde");
            if (nom[0] != '\0' && charger_partie(&partie, nom)) {
                (void)executer_partie(&partie);
            } else {
                console_effacer();
                (void)puts("\n  Sauvegarde introuvable ou invalide.");
                console_pause_ms(800);
            }
            break;
        }
        case MENU_MOT_DE_PASSE: {
            char code[64];

            saisir_nom(code, sizeof(code), "Mot de passe");
            if (code[0] != '\0') {
                int numero = niveau_depuis_mot_de_passe(code);

                if (numero != 0) {
                    demarrer_niveau_depuis_code(numero);
                } else {
                    console_effacer();
                    (void)puts("\n  Mot de passe invalide.");
                    console_pause_ms(800);
                }
            }
            break;
        }
        case MENU_SCORES:          afficher_scores(); break;
        default: break;
        }
    }
    console_fermer();
    return 0;
}
