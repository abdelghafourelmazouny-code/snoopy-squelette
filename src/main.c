/* main.c : point d'entree, boucle du menu */
#include "console.h"
#include "display.h"
#include "game.h"
#include "menu.h"
#include "score.h"
#include "types.h"

#include <stdio.h>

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
        case MENU_NOUVELLE_PARTIE: /* TODO */ break;
        case MENU_CHARGER_PARTIE:  /* TODO */ break;
        case MENU_MOT_DE_PASSE:    /* TODO */ break;
        case MENU_SCORES:          afficher_scores(); break;
        default: break;
        }
    }
    console_fermer();
    return 0;
}
