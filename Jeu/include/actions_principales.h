#include "elements_jeu.h"


#ifndef ACTIONS_PRINCIPALES
#define ACTIONS_PRINCIPALES


// Déroulement de la partie
void initialiser();
void jouer();
void fin_partie();


// Actions possibles
Tuile piocher_tuile();
Tuile placer_tuile(Tuile);
int poser_meeple(Tuile);
void tourner_tuile(Tuile);


#endif