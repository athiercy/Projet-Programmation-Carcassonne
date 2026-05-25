#ifndef ACTIONS_PRINCIPALES
#define ACTIONS_PRINCIPALES

#include "elements_jeu.h"

// fonctions principales

void initialiser();
Tuile* placer_tuile();
int placer_meeple(Tuile*);
void evaluer_zone();
void evaluation_fin_partie();

#endif