#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "elements_jeu.h"


/* -------------------- DECLARATION DES VARIABLES GLOABLES -------------------- */
/* ---------------------------------------------------------------------------- */

// Variables globales déclarées dans le fichier "elements_jeu.h" 

struct tuile **plateau;
// struct tuile *pioche;
bool chk_continuite[3][3];


void initialiser_plateau() {
    plateau = (Tuile**)malloc(3 * sizeof(Tuile*));      // allocation du plateau, initialement de taille 3*3
    for (int i = 0; i < 3; i++) {
        plateau[i] = (Tuile*)malloc(3 * sizeof(Tuile));
        for (int j = 0; j < 3; j++) {
            plateau[i][j].N = '\0';
            plateau[i][j].E = '\0';
            plateau[i][j].S = '\0';
            plateau[i][j].O = '\0';
            plateau[i][j].C = '\0';
        }
    }

    plateau[1][1] = pioche[0];       // placement de la tuile de départ au centre du plateau
    plateau[1][1].i = 1;
    plateau[1][1].j = 1;
    // retrait de la tuile centrale de la pioche
    pioche[0].N = '\0';
    pioche[0].E = '\0';
    pioche[0].S = '\0';
    pioche[0].O = '\0';
    pioche[0].C = '\0';
}


void initialiser_joueur(Joueur *j) {
    j->score = 0;
    j->reserve = 7;
    printf("Choisir une couleur (R(ouge), J(aune), V(ert), B(leu), N(oir)) : ");
    scanf("%c", &j->couleur);
    getchar();
}


int verifier_continuite(Tuile t) {
    int x = t.i;
    int y = t.j;

    /*
        Je pense qu'en faite il faut surtout vérifier les 4 tuiles qui entourent une tuile i...
        Il faut aussi vérifier que les indices soit dans les intervals du plateau...
    */

    if (((t.N == plateau[x-1][y].S) || (plateau[x-1][y].S == '\0')) &&
        ((t.E == plateau[x][y+1].O) || (plateau[x][y+1].O == '\0')) && 
        ((t.S == plateau[x+1][y].N) || (plateau[x+1][y].N == '\0')) && 
        ((t.O == plateau[x][y-1].E) || (plateau[x][y-1].E == '\0'))) {
        return 1;
    } else { return 0; }
}