#include "elements_jeu.h"

#ifndef ACTIONS_FONCTIONNEMENT
#define ACTIONS_FONCTIONNEMENT


void initialiser_plateau();
void initialiser_joueur(Joueur);
int verifier_continuite(Tuile);
void etendre_plateau(char);
int verifier_meeple(Tuile, char);
int verifier_zone_complete(Tuile, char);
int verifier_zones_tuile(Tuile);
void evaluer_zone();
void retirer_meeple(Tuile);
void ajouter_meeple(Tuile);
void evaluation_fin_partie();


#endif