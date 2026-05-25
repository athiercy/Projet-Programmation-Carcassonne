#ifndef INTERFACE
#define INTERFACE

#include "elements_jeu.h"

//variables globales
extern int terminal_rows,terminal_cols;

//fonctions utilitaires
void afficher_texte_colore(char* texte,char couleur, char surligne);

//fonctions principales

void afficher_haut_interface(int i,int j);
void afficher_tuile(Tuile);
void afficher_aide();
void afficher_choix(int i);
void afficher_points(Tuile t, char emplacement, int points,int joueur);
void afficher_fin_de_partie();

#endif