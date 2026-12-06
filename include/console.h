#ifndef CONSOLE_H
#define CONSOLE_H

/* Interface portable pour les entrees clavier et le terminal. */

#include <stddef.h>
#include <stdint.h>

/* Codes internes distincts des caracteres ordinaires lus au clavier. */
#define TOUCHE_HAUT 1001
#define TOUCHE_BAS 1002
#define TOUCHE_GAUCHE 1003
#define TOUCHE_DROITE 1004
#define TOUCHE_F2 1005

/* Prepare la console.
   Retour: 1 si ok, 0 sinon */
int console_initialiser(void);

/* Remet la console dans son etat initial.
   Aucun parametre */
void console_fermer(void);

/* Lit une touche sans attendre.
   Retour: code de la touche, 0 si aucune */
int console_lire_touche(void);

/* Lit une ligne de texte.
   OUT: buffer | IN: taille | Retour: 1 si ok, 0 sinon */
int console_lire_ligne(char *buffer, size_t taille);

/* Efface l'ecran.
   Aucun parametre */
void console_effacer(void);

/* Place le curseur a la colonne x et la ligne y.
   IN: x, y */
void console_positionner(int x, int y);

/* Change la couleur du texte (0 a 7).
   IN: couleur */
void console_couleur(int couleur);

/* Attend un nombre de millisecondes.
   IN: ms */
void console_pause_ms(unsigned int ms);

/* Donne le temps ecoule en millisecondes.
   Retour: temps en ms */
uint64_t console_temps_ms(void);

#endif
