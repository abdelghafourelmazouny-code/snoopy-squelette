/* level.c : Chargement des niveaux depuis les fichiers texte (Membre B). */
#include "level.h"

#include <stdio.h>

/* Construit le chemin d'acces au fichier du niveau demande. */
int chemin_niveau(int numero, char *buffer, size_t taille)
{
    int longueur;

    if (buffer == NULL || taille == 0U || numero < 1 || numero > NB_NIVEAUX) {
        return 0;
    }
    longueur = snprintf(buffer, taille, "levels/niveau%d.txt", numero);
    return longueur >= 0 && (size_t)longueur < taille;
}

/* TODO (micro-etape suivante) : charger_niveau. */
int charger_niveau(const char *fichier, Niveau *n)
{
    (void)fichier;
    (void)n;
    return 0;
}

/* TODO (micro-etape suivante) : reinitialiser_niveau. */
int reinitialiser_niveau(int numero, Niveau *n, Joueur *j)
{
    (void)numero;
    (void)n;
    (void)j;
    return 0;
}

/* TODO (micro-etape suivante) : niveau_resolu. */
int niveau_resolu(const Niveau *n, const Joueur *j)
{
    (void)n;
    (void)j;
    return 0;
}
