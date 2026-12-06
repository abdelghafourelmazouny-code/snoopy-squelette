#ifndef SCORE_H
#define SCORE_H

/* Enregistrement et affichage des meilleurs scores. */

/* Ajoute un score dans le fichier des scores.
   IN: nom, score | Retour: 1 si ok, 0 sinon */
int enregistrer_score(const char *nom, int score);

/* Affiche les meilleurs scores.
   Aucun parametre */
void afficher_scores(void);

#endif
