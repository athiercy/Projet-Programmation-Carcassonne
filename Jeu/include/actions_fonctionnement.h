#ifndef ACTIONS_FONCTIONNEMENT
#define ACTIONS_FONCTIONNEMENT

#include "elements_jeu.h"

//dv

extern char ***dv_final;

void initialiser_dv_final();
void liberer_dv_final();

//actions sur variables globales

void ajouter_tuile_plateau(Tuile t, int x, int y);
void retirer_tuile_pioche(int i);

void ajouter_meeple(Tuile *t, char direction, char couleur);
void retirer_meeple(Tuile *t);

void initialiser_plateau();
void liberer_plateau();
void etendre_plateau(char direction);

void initialiser_joueur(Joueur *j,char couleur);void changer_joueur_actif();

//fonctions utilitaires

int direction_deja_visitee(char*** dv_tab, int x, int y, char direction);
char* obtenir_direction(Tuile *t, char direction);
int verifier_continuite(Tuile t);

//récursion

int verifier_meeple(Tuile t, char direction);
int verifier_zone_complete(Tuile t, char direction);
int zone_points(Tuile t, char direction);
int* compter_meeples_zone(Tuile t, char direction);
void enlever_zone(Tuile t, char direction, char*** dv_tab);
char* verifier_zones_tuile(Tuile t);


#endif