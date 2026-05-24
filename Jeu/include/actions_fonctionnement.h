#ifndef ACTIONS_FONCTIONNEMENT
#define ACTIONS_FONCTIONNEMENT

#include "elements_jeu.h"


void liberer_dv();
void allouer_dv();
void initialiser_dv();
void initialiser_dv_final();
void liberer_dv_final();
int direction_deja_visitee(char*** dv_tab, int x, int y, char direction);

void initialiser_tuile(Tuile **p,int i,int j);
void initialiser_joueur(Joueur* j);
void changer_joueur_actif();

void initialiser_plateau();
void liberer_plateau();
void etendre_plateau(char direction);


int tuile_existe(Tuile t);
int case_existe_coordonnees(int i, int j);
char* obtenir_direction(Tuile *t, char direction);
int continu(char direction1,char direction2);

void ajouter_tuile_plateau(Tuile t, int x, int y);
void retirer_tuile_pioche(int i);

void retirer_meeple(Tuile *t);
void ajouter_meeple(Tuile *t, char direction, char couleur);
int verifier_meeple(Tuile t, char direction);
int verifier_meeple_rec(Tuile t, char direction);

int verifier_zone_complete(Tuile t, char direction);
int verifier_zone_complete_rec(Tuile t, char direction);
char* verifier_zones_tuile(Tuile t);
int verifier_continuite(Tuile t);
int meme_zone(Tuile t, char direction1,char direction2);
int meme_zone_rec(Tuile t, char direction1);



int zone_points(Tuile t, char direction);
int zone_points_rec(Tuile t, char direction);
int* compter_meeples_zone(Tuile t, char direction);
int compter_meeples_zone_rec(Tuile t, char direction);

//compter_points_pre(*t,*direction);
int enlever_zone(Tuile t, char direction, char*** dv_tab);

extern char ***dv,***dv_dif,***dv_final;     // tableau de même taille que plateau, pour noter les directions déjà visitées



#endif