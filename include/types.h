#ifndef TYPES_H
#define TYPES_H

/* Constantes et structures du jeu. */

#include <stddef.h>
#include <stdint.h>

/* Dimensions, limites et delais (en millisecondes). */
#define NB_LIGNES 10
#define NB_COLONNES 20
#define MAX_BALLES 2
#define NB_NIVEAUX 4
#define TEMPS_NIVEAU_SECONDES 120
#define VIES_INITIAL 3
#define SCORE_PAR_SECONDE_RESTANTE 100
#define DELAI_BALLE_MS UINT64_C(250)
#define DELAI_BLOC_TEMPORAIRE_MS UINT64_C(3000)

/* Codes des cases (les memes chiffres que dans les fichiers de niveau). */
typedef enum {
    VIDE = 0,             /* Case libre. */
    BLOC_CASSABLE = 1,    /* Bloc que Snoopy peut casser. */
    BLOC_FLECHE = 2,      /* Bloc qui glisse dans le sens de sa fleche. */
    BLOC_PIEGE = 3,       /* Case qui fait perdre une vie. */
    BLOC_INVINCIBLE = 4,  /* Bloc solide et immobile. */
    BLOC_TEMPORAIRE = 5,  /* Bloc traversable lorsqu'il est invisible. */
    BLOC_POUSSABLE = 6,   /* Bloc deplacable une fois par direction. */
    SNOOPY = 7,           /* Position de depart, extraite au chargement. */
    BALLE = 8,            /* Position initiale, extraite au chargement. */
    OISEAU = 9            /* Objet a recuperer dans un coin du plateau. */
} TypeCase;

/* Directions utilisees par Snoopy, les blocs fleches et les balles. */
typedef enum {
    DIR_HAUT = 0,   /* Vers la ligne precedente. */
    DIR_BAS = 1,    /* Vers la ligne suivante. */
    DIR_GAUCHE = 2, /* Vers la colonne precedente. */
    DIR_DROITE = 3  /* Vers la colonne suivante. */
} Direction;

typedef struct {
    /* x est la colonne et y la ligne, toutes deux a partir de zero. */
    int x;
    int y;
} Position;

typedef struct {
    /* La balle avance d'une case par tick selon les deux signes de direction. */
    Position pos;
    int dx; /* Sens horizontal : -1 vers la gauche, +1 vers la droite. */
    int dy; /* Sens vertical : -1 vers le haut, +1 vers le bas. */
} Balle;

typedef struct {
    /* Etat du joueur conserve entre les niveaux et les sauvegardes. */
    Position pos;
    int vies;              /* Nombre de vies restantes. */
    int score;             /* Points accumules. */
    int oiseauxRecuperes;  /* Nombre d'oiseaux ramasses dans le niveau courant. */
    int invincible;        /* Indique si le joueur beneficie d'une invincibilite. */
    int direction;         /* Derniere direction prise, de type Direction. */
} Joueur;

typedef struct {
    /* Carte et elements mobiles qui composent un niveau charge. */
    int numero; /* Numero du niveau, de 1 a NB_NIVEAUX. */
    int plateau[NB_LIGNES][NB_COLONNES]; /* Terrain et objets fixes. */
    int directionsFleches[NB_LIGNES][NB_COLONNES]; /* Direction des blocs fleches. */
    unsigned char directionsPoussees[NB_LIGNES][NB_COLONNES]; /* Masque des poussees deja faites. */
    Position departJoueur; /* Case de depart extraite de la carte. */
    Balle balles[MAX_BALLES]; /* Balles mobiles, conservees hors de la matrice. */
    int nbBalles; /* Nombre d'elements valides dans balles. */
    int oiseauxRestants; /* Nombre d'oiseaux encore presents sur la carte. */
    int blocsTemporairesVisibles; /* Etat visuel courant des blocs temporaires. */
} Niveau;

typedef struct {
    /* Etat complet necessaire a la boucle du jeu et a la sauvegarde. */
    Niveau niveau;
    Joueur joueur;
    int tempsRestant; /* Secondes restantes dans le niveau. */
    int enPause; /* Vrai si les horloges et les deplacements sont suspendus. */
    int enCours; /* Vrai tant que la boucle du niveau doit continuer. */
    int bloc5Visible; /* Etat des blocs temporaires pour le niveau courant. */
    uint64_t dernierTickTimerMs; /* Derniere mise a jour du compte a rebours. */
    uint64_t dernierTickBalleMs; /* Dernier deplacement des balles. */
    uint64_t dernierTickBlocMs; /* Derniere alternance des blocs temporaires. */
    uint64_t instantPauseMs; /* Heure monotone a laquelle la pause a commence. */
    Position anciennePosJoueur; /* Position du joueur au tick precedent. */
    Position anciennesPositionsBalles[MAX_BALLES]; /* Positions precedentes des balles. */
    int collisionHistoriqueValide; /* Indique si les anciennes positions sont initialisees. */
    int viePerdue; /* Demande a la boucle de retirer une vie et recharger le niveau. */
} EtatPartie;

/* Valeurs retournees par le menu principal (ordre impose par le CDC). */
typedef enum {
    MENU_REGLES = 1,          /* 1. Regles du jeu (affichees a l'ecran). */
    MENU_NOUVELLE_PARTIE,     /* 2. Nouveau jeu a partir du niveau 1. */
    MENU_CHARGER_PARTIE,      /* 3. Charger une partie sauvegardee. */
    MENU_MOT_DE_PASSE,        /* 4. Lancer un niveau via son mot de passe. */
    MENU_SCORES,              /* 5. Afficher les meilleurs scores. */
    MENU_QUITTER              /* 6. Quitter le jeu. */
} ChoixMenu;

#endif
