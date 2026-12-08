/* console.c : Clavier, ecran, couleurs et temps (Win and Linux) */

/* Active clock_gettime, nanosleep, etc. avec -std=c99 sous Linux. */
#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include "console.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <signal.h>
#include <sys/select.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#endif

/* Delai (ms) pour recevoir la suite d'une touche speciale (fleches, F2). */
#define DELAI_SEQUENCE_MS 25

/* Variables d'etat de la console (une seule console dans tout le programme). */
static int g_initialise = 0;
#ifdef _WIN32
static DWORD g_mode_origine = 0;
#else
static struct termios g_termios_origine;
static struct termios g_termios_jeu;
#endif


/* Partie commune : l'ecran est pilote avec des sequences ANSI.        */
/* (Windows 10+ les comprend une fois le mode "virtual terminal" actif) */

void console_effacer(void)
{
    (void)fputs("\033[2J\033[H", stdout);
    (void)fflush(stdout);
}

void console_positionner(int x, int y)
{
    if (x < 0) {
        x = 0;
    }
    if (y < 0) {
        y = 0;
    }
    /* Les sequences ANSI comptent a partir de 1. */
    (void)printf("\033[%d;%dH", y + 1, x + 1);
}

/* Couleurs: 0 noir, 1 rouge, 2 vert, 3 jaune, 4 bleu, 5 magenta, 6 cyan, 7 normal. */
void console_couleur(int couleur)
{
    if (couleur < 0 || couleur > 7) {
        couleur = 7;
    }
    if (couleur == 7) {
        /* 7 = couleur normale du terminal (visible sur fond clair comme sombre). */
        (void)fputs("\033[0m", stdout);
    } else {
        (void)printf("\033[3%dm", couleur);
    }
}

#ifdef _WIN32

/* Windows*/
int console_initialiser(void)
{
    HANDLE sortie = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (g_initialise != 0) {
        return 1;
    }
    if (sortie == INVALID_HANDLE_VALUE || GetConsoleMode(sortie, &mode) == 0) {
        return 0;
    }
    g_mode_origine = mode;
    if (SetConsoleMode(sortie, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) == 0) {
        return 0;
    }
    (void)fputs("\033[?25l", stdout); /* cache le curseur */
    (void)fflush(stdout);
    g_initialise = 1;
    (void)atexit(console_fermer);
    return 1;
}

void console_fermer(void)
{
    if (g_initialise == 0) {
        return;
    }
    (void)fputs("\033[?25h\033[0m", stdout);
    (void)fflush(stdout);
    (void)SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), g_mode_origine);
    g_initialise = 0;
}

int console_lire_touche(void)
{
    int c;

    (void)fflush(stdout);
    if (_kbhit() == 0) {
        return 0;
    }
    c = _getch();
    if (c == 0 || c == 224) {
        /* Touche speciale : le vrai code arrive dans un second appel. */
        switch (_getch()) {
        case 72: return TOUCHE_HAUT;
        case 80: return TOUCHE_BAS;
        case 75: return TOUCHE_GAUCHE;
        case 77: return TOUCHE_DROITE;
        case 60: return TOUCHE_F2;
        default: return 0;
        }
    }
    return c;
}

int console_lire_ligne(char *buffer, size_t taille)
{
    size_t len;

    if (buffer == NULL || taille == 0U) {
        return 0;
    }
    (void)fputs("\033[?25h", stdout); /* montre le curseur pour la saisie */
    (void)fflush(stdout);
    if (fgets(buffer, (int)taille, stdin) == NULL) {
        buffer[0] = '\0';
        (void)fputs("\033[?25l", stdout);
        return 0;
    }
    len = strlen(buffer);
    if (len > 0U && buffer[len - 1U] == '\n') {
        buffer[--len] = '\0';
    } else {
        int ch; /* ligne trop longue : on jette la fin */
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
    if (len > 0U && buffer[len - 1U] == '\r') {
        buffer[len - 1U] = '\0';
    }
    (void)fputs("\033[?25l", stdout);
    return 1;
}

void console_pause_ms(unsigned int ms)
{
    Sleep((DWORD)ms);
}

uint64_t console_temps_ms(void)
{
    return (uint64_t)GetTickCount64();
}

#else

/* Linux / macOS (termios)*/
static void gerer_sigint(int signal_recu)
{
    static const char remise[] = "\033[?25h\033[0m\n";

    (void)signal_recu;
    (void)tcsetattr(STDIN_FILENO, TCSANOW, &g_termios_origine);
    (void)write(STDOUT_FILENO, remise, sizeof(remise) - 1U);
    _exit(130);
}

int console_initialiser(void)
{
    if (g_initialise != 0) {
        return 1;
    }
    if (isatty(STDIN_FILENO) == 0 || tcgetattr(STDIN_FILENO, &g_termios_origine) != 0) {
        return 0;
    }
    g_termios_jeu = g_termios_origine;
    /* Mode "touche par touche" : pas d'ENTER, pas d'echo, lecture non bloquante. */
    g_termios_jeu.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    g_termios_jeu.c_cc[VMIN] = 0;
    g_termios_jeu.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &g_termios_jeu) != 0) {
        return 0;
    }
    (void)fputs("\033[?25l", stdout); /* cache le curseur */
    (void)fflush(stdout);
    g_initialise = 1;
    (void)atexit(console_fermer);
    (void)signal(SIGINT, gerer_sigint);
    return 1;
}

void console_fermer(void)
{
    if (g_initialise == 0) {
        return;
    }
    (void)tcsetattr(STDIN_FILENO, TCSANOW, &g_termios_origine);
    (void)fputs("\033[?25h\033[0m", stdout);
    (void)fflush(stdout);
    g_initialise = 0;
}

/* Lit un octet, en attendant au plus attenteMs. Retour: octet, -1 si rien. */
static int lire_octet(int attenteMs)
{
    unsigned char c;

    if (attenteMs > 0) {
        fd_set ensemble;
        struct timeval delai;

        FD_ZERO(&ensemble);
        FD_SET(STDIN_FILENO, &ensemble);
        delai.tv_sec = 0;
        delai.tv_usec = attenteMs * 1000;
        if (select(STDIN_FILENO + 1, &ensemble, NULL, NULL, &delai) <= 0) {
            return -1;
        }
    }
    if (read(STDIN_FILENO, &c, 1) == 1) {
        return (int)c;
    }
    return -1;
}

/* Une touche speciale commence par ESC : on decode la suite (fleches, F2). */
static int decoder_sequence(void)
{
    char params[8];
    size_t n = 0U;
    int c = lire_octet(DELAI_SEQUENCE_MS);

    if (c < 0) {
        return 27; /* ESC seul */
    }
    if (c == 'O') { /* ESC O x : fleches (mode application) et F2 (xterm) */
        c = lire_octet(DELAI_SEQUENCE_MS);
        switch (c) {
        case 'A': return TOUCHE_HAUT;
        case 'B': return TOUCHE_BAS;
        case 'C': return TOUCHE_DROITE;
        case 'D': return TOUCHE_GAUCHE;
        case 'Q': return TOUCHE_F2;
        default:  return 0;
        }
    }
    if (c != '[') {
        return 0;
    }
    /* ESC [ parametres lettre : on lit les parametres puis la lettre finale. */
    c = lire_octet(DELAI_SEQUENCE_MS);
    while (c >= 0x30 && c <= 0x3F) {
        if (n < sizeof(params) - 1U) {
            params[n++] = (char)c;
        }
        c = lire_octet(DELAI_SEQUENCE_MS);
    }
    params[n] = '\0';
    switch (c) {
    case 'A': return TOUCHE_HAUT;
    case 'B': return TOUCHE_BAS;
    case 'C': return TOUCHE_DROITE;
    case 'D': return TOUCHE_GAUCHE;
    case '~': return strcmp(params, "12") == 0 ? TOUCHE_F2 : 0; /* ESC [ 1 2 ~ */
    case '[': return lire_octet(DELAI_SEQUENCE_MS) == 'B' ? TOUCHE_F2 : 0; /* console Linux */
    default:  return 0;
    }
}

int console_lire_touche(void)
{
    int c;

    (void)fflush(stdout); /* affiche ce qui est en attente avant de scruter le clavier */
    c = lire_octet(0);
    if (c < 0) {
        return 0;
    }
    if (c == 27) {
        return decoder_sequence();
    }
    return c;
}

int console_lire_ligne(char *buffer, size_t taille)
{
    size_t len;
    int ok;

    if (buffer == NULL || taille == 0U) {
        return 0;
    }
    (void)fputs("\033[?25h", stdout); /* montre le curseur pour la saisie */
    (void)fflush(stdout);
    if (g_initialise != 0) {
        /* On jette les touches deja tapees puis on repasse en mode ligne avec echo. */
        (void)tcflush(STDIN_FILENO, TCIFLUSH);
        (void)tcsetattr(STDIN_FILENO, TCSANOW, &g_termios_origine);
    }
    ok = (fgets(buffer, (int)taille, stdin) != NULL);
    if (ok != 0) {
        len = strlen(buffer);
        if (len > 0U && buffer[len - 1U] == '\n') {
            buffer[--len] = '\0';
        } else {
            int ch; /* ligne trop longue : on jette la fin */
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
        if (len > 0U && buffer[len - 1U] == '\r') {
            buffer[len - 1U] = '\0';
        }
    } else {
        buffer[0] = '\0';
    }
    if (g_initialise != 0) {
        (void)tcsetattr(STDIN_FILENO, TCSANOW, &g_termios_jeu);
    }
    (void)fputs("\033[?25l", stdout);
    return ok;
}

void console_pause_ms(unsigned int ms)
{
    struct timespec duree;

    duree.tv_sec = (time_t)(ms / 1000U);
    duree.tv_nsec = (long)(ms % 1000U) * 1000000L;
    (void)nanosleep(&duree, NULL);
}

uint64_t console_temps_ms(void)
{
    struct timespec t;

    /* Horloge monotone : insensible aux changements d'heure du systeme. */
    (void)clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * UINT64_C(1000) + (uint64_t)(t.tv_nsec / 1000000L);
}
#endif
