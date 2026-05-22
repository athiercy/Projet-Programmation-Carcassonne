#ifndef INTERFACE
#define INTERFACE

#include "elements_jeu.h"

void afficher_plateau();
void taille_terminal();

void afficher_tuile(Tuile);
void afficher_aide();
void afficher_plateau(int x,int y);
void affichage_joueurs();
void afficher_choix(int i);
void afficher_texte_colore(char* texte,char couleur, char surligne);
void afficher_points(Tuile t, char emplacement, int points,int joueur);
void afficher_haut_interface(int i,int j);
void afficher_fin_de_partie();



extern int terminal_rows,terminal_cols;
#endif