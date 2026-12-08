/* display.c : Affichage du plateau, des regles et du game over */
#include "display.h"

#include "console.h"

#include <stdio.h>
#include <string.h>

/* Disposition de l'ecran (lignes et colonnes de la console). */
#define LIGNE_STATUT 0
#define LIGNE_BARRE_TEMPS 1
#define LIGNE_BORDURE_HAUT 2
#define LIGNE_PLATEAU 3                          /* premiere ligne du plateau */
#define LIGNE_BORDURE_BAS (LIGNE_PLATEAU + NB_LIGNES)
#define LIGNE_AIDE (LIGNE_BORDURE_BAS + 1)
#define LIGNE_FIN (LIGNE_AIDE + 2)               /* curseur parque ici apres l'affichage */
#define COLONNE_PLATEAU 1                        /* colonne 0 = bordure gauche */

#define NB_OISEAUX_NIVEAU 4
#define LARGEUR_STATUT 60

/* Aide affichee sous le plateau : doit rester coherente avec les touches lues dans game.c. */
#define AIDE_TOUCHES "Fleches: bouger  ESPACE: casser  P: pause  S: sauvegarder"

/* Memoire de ce qui est deja a l'ecran : on ne redessine que les differences. */
typedef struct {
    char caractere;
    int couleur;
} Cellule;

static Cellule g_cache[NB_LIGNES][NB_COLONNES];
static char g_statut[LARGEUR_STATUT + 1];
static int g_remplissage = -1;      /* longueur de la barre de temps deja dessinee */
static int g_couleur_barre = -1;
static int g_tout_redessiner = 1;   /* 1 = effacer l'ecran et tout redessiner */

/* Attend qu'une touche soit pressee (en ignorant celles deja en attente). */
static void attendre_touche(void)
{
    while (console_lire_touche() != 0) {
    }
    while (console_lire_touche() == 0) {
        console_pause_ms(20U);
    }
}

/* Affiche un caractere dans une couleur puis revient a la couleur normale. */
static void afficher_symbole(char c, int couleur)
{
    console_couleur(couleur);
    (void)putchar(c);
    console_couleur(COULEUR_DEFAUT);
}

/* Donne le caractere et la couleur d'une case (decor, puis balles, puis Snoopy). */
static void symbole_case(const Niveau *n, const Joueur *j, int x, int y, char *c, int *couleur)
{
    int i;

    *c = AFF_VIDE;
    *couleur = COULEUR_DEFAUT;
    switch (n->plateau[y][x]) {
    case BLOC_CASSABLE:
        *c = AFF_CASSABLE;
        *couleur = COULEUR_CASSABLE;
        break;
    case BLOC_FLECHE:
        switch (n->directionsFleches[y][x]) {
        case DIR_HAUT:   *c = AFF_FLECHE_HAUT; break;
        case DIR_BAS:    *c = AFF_FLECHE_BAS; break;
        case DIR_GAUCHE: *c = AFF_FLECHE_GAUCHE; break;
        default:         *c = AFF_FLECHE; break;
        }
        *couleur = COULEUR_FLECHE;
        break;
    case BLOC_PIEGE:
        *c = AFF_PIEGE;
        *couleur = COULEUR_PIEGE;
        break;
    case BLOC_INVINCIBLE:
        *c = AFF_INVINCIBLE;
        *couleur = COULEUR_INVINCIBLE;
        break;
    case BLOC_TEMPORAIRE:
        *c = (n->blocsTemporairesVisibles != 0) ? AFF_TEMPORAIRE : AFF_TEMPORAIRE_INVISIBLE;
        *couleur = COULEUR_TEMPORAIRE;
        break;
    case BLOC_POUSSABLE:
        *c = AFF_POUSSABLE;
        *couleur = COULEUR_POUSSABLE;
        break;
    case OISEAU:
        *c = AFF_OISEAU;
        *couleur = COULEUR_OISEAU;
        break;
    default: /* VIDE (Snoopy et balle sont extraits du plateau au chargement) */
        break;
    }
    if (j->pos.x == x && j->pos.y == y) {
        *c = AFF_SNOOPY;
        *couleur = (j->invincible != 0) ? COULEUR_TEMPORAIRE : COULEUR_SNOOPY;
    }
    /* Les balles sont dessinees en dernier : elles traversent les blocs. */
    for (i = 0; i < n->nbBalles && i < MAX_BALLES; ++i) {
        if (n->balles[i].pos.x == x && n->balles[i].pos.y == y) {
            *c = AFF_BALLE;
            *couleur = COULEUR_BALLE;
        }
    }
}

/* Dessine le cadre autour du plateau (une seule fois par redessin complet). */
static void dessiner_cadre(void)
{
    int i;

    console_couleur(COULEUR_DEFAUT);
    console_positionner(0, LIGNE_BORDURE_HAUT);
    (void)putchar('+');
    for (i = 0; i < NB_COLONNES; ++i) {
        (void)putchar('-');
    }
    (void)putchar('+');
    for (i = 0; i < NB_LIGNES; ++i) {
        console_positionner(0, LIGNE_PLATEAU + i);
        (void)putchar('|');
        console_positionner(COLONNE_PLATEAU + NB_COLONNES, LIGNE_PLATEAU + i);
        (void)putchar('|');
    }
    console_positionner(0, LIGNE_BORDURE_BAS);
    (void)putchar('+');
    for (i = 0; i < NB_COLONNES; ++i) {
        (void)putchar('-');
    }
    (void)putchar('+');
    console_positionner(0, LIGNE_AIDE);
    (void)fputs(AIDE_TOUCHES, stdout);
}

/* Barre de temps : se vide au fil des secondes et vire au jaune puis au rouge. */
static void dessiner_barre_temps(int tempsRestant)
{
    int rempli;
    int couleur;
    int i;

    if (tempsRestant < 0) {
        tempsRestant = 0;
    }
    if (tempsRestant > TEMPS_NIVEAU_SECONDES) {
        tempsRestant = TEMPS_NIVEAU_SECONDES;
    }
    /* Arrondi vers le haut : la barre ne tombe a vide que quand le temps est ecoule. */
    rempli = (tempsRestant * NB_COLONNES + TEMPS_NIVEAU_SECONDES - 1) / TEMPS_NIVEAU_SECONDES;
    if (tempsRestant * 2 > TEMPS_NIVEAU_SECONDES) {
        couleur = 2; /* vert */
    } else if (tempsRestant * 4 > TEMPS_NIVEAU_SECONDES) {
        couleur = 3; /* jaune */
    } else {
        couleur = 1; /* rouge */
    }
    if (rempli == g_remplissage && couleur == g_couleur_barre) {
        return;
    }
    console_positionner(0, LIGNE_BARRE_TEMPS);
    console_couleur(COULEUR_DEFAUT);
    (void)putchar('[');
    console_couleur(couleur);
    for (i = 0; i < NB_COLONNES; ++i) {
        (void)putchar(i < rempli ? '=' : ' ');
    }
    console_couleur(COULEUR_DEFAUT);
    (void)putchar(']');
    g_remplissage = rempli;
    g_couleur_barre = couleur;
}

void reinitialiser_affichage(void)
{
    g_tout_redessiner = 1;
}

void afficher_plateau(const Niveau *n, const Joueur *j, int tempsRestant)
{
    char statut[128];
    char ligne[LARGEUR_STATUT + 1];
    int x;
    int y;

    if (n == NULL || j == NULL) {
        return;
    }
    if (g_tout_redessiner != 0) {
        console_effacer();
        dessiner_cadre();
        for (y = 0; y < NB_LIGNES; ++y) {
            for (x = 0; x < NB_COLONNES; ++x) {
                g_cache[y][x].caractere = '\0'; /* force le dessin de chaque case */
            }
        }
        g_statut[0] = '\0';
        g_remplissage = -1;
        g_couleur_barre = -1;
        g_tout_redessiner = 0;
    }

    /* Ligne d'etat : ecrite seulement si elle a change (remplie d'espaces pour effacer l'ancienne). */
    (void)snprintf(statut, sizeof(statut), "NIVEAU %d  VIES: %d  SCORE: %06d  OISEAUX: %d/%d  TEMPS: %03d",
                   n->numero, j->vies, j->score, j->oiseauxRecuperes, NB_OISEAUX_NIVEAU,
                   tempsRestant < 0 ? 0 : tempsRestant);
    (void)snprintf(ligne, sizeof(ligne), "%-*.*s", LARGEUR_STATUT, LARGEUR_STATUT, statut);
    if (strcmp(ligne, g_statut) != 0) {
        console_positionner(0, LIGNE_STATUT);
        console_couleur(COULEUR_DEFAUT);
        (void)fputs(ligne, stdout);
        (void)snprintf(g_statut, sizeof(g_statut), "%s", ligne);
    }
    dessiner_barre_temps(tempsRestant);

    /* Plateau : on ne redessine que les cases qui ont change. */
    for (y = 0; y < NB_LIGNES; ++y) {
        for (x = 0; x < NB_COLONNES; ++x) {
            char c;
            int couleur;

            symbole_case(n, j, x, y, &c, &couleur);
            if (g_cache[y][x].caractere != c || g_cache[y][x].couleur != couleur) {
                console_positionner(COLONNE_PLATEAU + x, LIGNE_PLATEAU + y);
                console_couleur(couleur);
                (void)putchar(c);
                g_cache[y][x].caractere = c;
                g_cache[y][x].couleur = couleur;
            }
        }
    }
    console_couleur(COULEUR_DEFAUT);
    console_positionner(0, LIGNE_FIN);
    (void)fflush(stdout);
}

void afficher_regles(void)
{
    reinitialiser_affichage(); /* l'ecran sera different : le plateau devra etre redessine */
    console_effacer();
    console_couleur(COULEUR_SNOOPY);
    (void)puts("REGLES DU JEU\n");
    console_couleur(COULEUR_DEFAUT);
    (void)puts("But : recuperer les 4 oiseaux (dans les coins) en moins de 120 secondes.");
    (void)puts("Vous avez 3 vies. Temps ecoule, balle ou piege : une vie en moins.");
    (void)puts("Score d'un niveau = temps restant x 100. Les scores s'additionnent.\n");
    (void)puts("Touches : fleches = deplacer, ESPACE = casser un bloc,");
    (void)puts("          P = pause, S = sauvegarder (retour au menu)\n");
    (void)puts("Legende :");
    (void)fputs("  ", stdout);
    afficher_symbole(AFF_SNOOPY, COULEUR_SNOOPY);
    (void)fputs(" Snoopy                  ", stdout);
    afficher_symbole(AFF_BALLE, COULEUR_BALLE);
    (void)puts(" balle (diagonale, traverse tout)");
    (void)fputs("  ", stdout);
    afficher_symbole(AFF_OISEAU, COULEUR_OISEAU);
    (void)fputs(" oiseau                  ", stdout);
    afficher_symbole(AFF_PIEGE, COULEUR_PIEGE);
    (void)puts(" bloc piege (mortel)");
    (void)fputs("  ", stdout);
    afficher_symbole(AFF_INVINCIBLE, COULEUR_INVINCIBLE);
    (void)fputs(" bloc invincible         ", stdout);
    afficher_symbole(AFF_CASSABLE, COULEUR_CASSABLE);
    (void)puts(" bloc cassable");
    (void)fputs("  ", stdout);
    afficher_symbole(AFF_POUSSABLE, COULEUR_POUSSABLE);
    (void)puts(" bloc a pousser (une seule fois par direction)");
    (void)fputs("  ", stdout);
    afficher_symbole(AFF_FLECHE, COULEUR_FLECHE);
    afficher_symbole(AFF_FLECHE_HAUT, COULEUR_FLECHE);
    afficher_symbole(AFF_FLECHE_BAS, COULEUR_FLECHE);
    afficher_symbole(AFF_FLECHE_GAUCHE, COULEUR_FLECHE);
    (void)puts(" bloc fleche : glisse jusqu'a un obstacle");
    (void)fputs("  ", stdout);
    afficher_symbole(AFF_TEMPORAIRE, COULEUR_TEMPORAIRE);
    (void)puts(" bloc temporaire : apparait et disparait\n");
    (void)puts("Appuyez sur une touche pour revenir au menu.");
    attendre_touche();
}

void afficher_game_over(void)
{
    reinitialiser_affichage();
    console_effacer();
    console_couleur(COULEUR_PIEGE);
    (void)puts("\n\n    +---------------------+");
    (void)puts("    |      GAME  OVER     |");
    (void)puts("    +---------------------+\n");
    console_couleur(COULEUR_DEFAUT);
    (void)puts("    Plus de vies. Retour au menu.");
    (void)puts("\n    Appuyez sur une touche.");
    attendre_touche();
}
