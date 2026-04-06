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
        Terminaison : lorsque qu'il n'y a plus de voisin directe
            ou la direction d'une tuile i est différente de d' d'une tuile i (+-) 1
        Récurrence : 
            - Si la direction d'une tuile i est égale à d' d'une tuile i (+-) 1
                -> appel de la fonction
            - Sinon "terminaison"
        Problème : il faut éviter de retourner sur une tuile déjà vérifiée
    */

    /*if (t.N == '\0' || t.E == '\0' || t.S == '\0' || t.O == '\0') {     // il n'y a plus de voisin directe
        return 0;
    }
    
    if (t.N == plateau[x-1][y].S) {
        return verifier_continuite(plateau[x-1][y]);
    } else if (t.E == plateau[x][y+1].O) {
        return verifier_continuite(plateau[x][y+1]);
    } else if (t.S == plateau[x+1][y].N) {
        return verifier_continuite(plateau[x+1][y]);
    } else if (t.O == plateau[x][y-1].E) {
        return verifier_continuite(plateau[x][y-1]);
    }*/

    chk_continuite[x][y] = true;

    if (t.N != plateau[x-1][y].S || t.E != plateau[x][y+1].O || t.S != plateau[x+1][y].N || t.O != plateau[x][y-1].E) {
        return 0;
    } else if (t.N == '\0' || t.E == '\0' || t.S == '\0' || t.O == '\0') {
        return 0;
    } else {
        return 1;
    }
    
    if (t.N == plateau[x-1][y].S && chk_continuite[x-1][y] == false) {
        return verifier_continuite(plateau[x-1][y]);
    } else if (t.E == plateau[x][y+1].O && chk_continuite[x][y+1] == false) {
        return verifier_continuite(plateau[x][y+1]);
    } else if (t.S == plateau[x+1][y].N && chk_continuite[x+1][y] == false) {
        return verifier_continuite(plateau[x+1][y]);
    } else if (t.O == plateau[x][y-1].E && chk_continuite[x][y-1] == false) {
        return verifier_continuite(plateau[x][y-1]);
    }
}