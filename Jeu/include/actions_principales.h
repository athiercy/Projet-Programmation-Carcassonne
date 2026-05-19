#ifndef ACTIONS_PRINCIPALES
#define ACTIONS_PRINCIPALES

#include "elements_jeu.h"

// Déroulement de la partie

void initialiser();
void jouer();
void fin_partie();


// Actions possibles

int piocher_tuile();
Tuile placer_tuile(int);
int poser_meeple(Tuile);
void tourner_tuile(Tuile*);


#endif