/* menu.c : Menu principal */
#include "menu.h"

#include "console.h"
#include "display.h"

#include <stdio.h>

/* Libelles dans l'ordre de ChoixMenu : l'entree i correspond au choix i + 1. */
static const char *const LIBELLES[] = {
    "Regles du jeu",
    "Nouveau jeu ",
    "Charger une partie",
    "Lancer un niveau avec son mot de passe",
    "Scores",
    "Quitter"
};
#define NB_CHOIX ((int)(sizeof(LIBELLES) / sizeof(LIBELLES[0])))

int afficher_menu(void)
{
    int i;
    int touche;

    reinitialiser_affichage(); /* l'ecran va etre efface : le plateau devra etre redessine */
    console_effacer();
    console_couleur(COULEUR_SNOOPY);
    (void)puts("\n  =============================");
    (void)puts("     LA REVANCHE DE SNOOPY");
    (void)puts("  =============================\n");
    console_couleur(COULEUR_DEFAUT);
    for (i = 0; i < NB_CHOIX; ++i) {
        (void)printf("   %d. %s\n", i + 1, LIBELLES[i]);
    }
    (void)printf("\n  Votre choix (1-%d) : ", NB_CHOIX);
    (void)fflush(stdout);

    /* On attend une touche valide, sans ENTER. */
    for (;;) {
        touche = console_lire_touche();
        if (touche >= '1' && touche < '1' + NB_CHOIX) {
            return touche - '0';
        }
        console_pause_ms(20U);
    }
}
