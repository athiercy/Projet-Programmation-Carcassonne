#ifndef ACTIONS_PRINCIPALES
#define ACTIONS_PRINCIPALES

#include "elements_jeu.h"

// Déroulement de la partie

void initialiser();
void jouer();
void fin_partie();


// Actions possibles

int piocher_tuile();
Tuile* placer_tuile();
int placer_meeple(Tuile*);
void tourner_tuile(Tuile*);

void evaluer_zone();
void attribuer_points(Tuile t,char emplacement,int meeples1,int meeples2, int points);
void evaluation_fin_partie();


#endif