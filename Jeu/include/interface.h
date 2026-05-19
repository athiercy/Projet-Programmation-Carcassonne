#ifndef INTERFACE
#define INTERFACE

#include "elements_jeu.h"

void afficher_plateau();
void taille_terminal();

void afficher_tuile(Tuile);
void afficher_aide();
void afficher_plateau(int x,int y);

extern int terminal_rows,terminal_cols;
#endif