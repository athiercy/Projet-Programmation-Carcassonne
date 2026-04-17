#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "elements_jeu.h"
#include "actions_fonctionnement.h"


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

            plateau[i][j].i = i;
            plateau[i][j].j = j;
            plateau[i][j].existe = true;
        }
    }

    plateau[1][1] = pioche[0];       // placement de la tuile de départ au centre du plateau
    plateau[1][1].i = 1;
    plateau[1][1].j = 1;
    plateau[1][1].existe = true;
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
    int x = t.i;    // indice de la tuile a verifier
    int y = t.j;

    // indices des tuiles adjacentes sur le plateau
    int pidxs[4][2] = {{x-1, y},    // tuile Nord
                        {x, y+1},   // tuile Est
                        {x+1, y},   // tuile Sud
                        {x, y-1}};  // tuile Ouest

    // liste des des directions à regarder sur une des tuiles adjacentes
    char pdirs[4] = {plateau[pidxs[0][0]][pidxs[0][1]].S,   // tuile Nord, on regarde direction Sud cette tuile
                    plateau[pidxs[1][0]][pidxs[1][1]].O,    // tuile Est, on regarde direction Ouest cette tuile
                    plateau[pidxs[2][0]][pidxs[2][1]].N,    // tuile Sud, on regarde direction Nord de cette tuile
                    plateau[pidxs[3][0]][pidxs[3][1]].E};   // tuile Ouest, on regarde direction Est cette tuile

    char tdirs[4] = {t.N, t.E, t.S, t.O};   // liste des directions de la tuile a verifier

    int i = 0;
    while (i < 4) {     // parcours des 4 tuiles adjacentes
        Tuile p = plateau[pidxs[i][0]][pidxs[i][1]];    // une des tuiles adjacentes
        // si la direction de cette tuile adjacente est nulle (cas ou il n'y a pas encore de tuile placee a cette endroit) 
        // ou bien si cette tuile n'existe pas sur le plateau, sauter cette tuile
        if (pdirs[i] == '\0' || tuile_existe(p) == 0) { i++; }
        else if (tdirs[i] != pdirs[i]) { return 0; }    // si la direction de la tuile a verifiee != la direction de la tuile adjacente, alors la tuile a verifiee ne suis PAS la continuite de l'illustration
        else { i++; }   // si la direction de la tuile a verifiee == la direction de la tuile adjacente, continuer la verification
    }

    return 1;   // si tout c'est bien passe, alors la tuile a verifier suis la continuite de l'illustration
}


void etendre_plateau(char direction) {
    int atligne = tlplateau;    // ancienne taille ligne
    int atcolonne = tcplateau;    // ancienne taille colonne
    int ntligne = tlplateau + 1;    // nouvelle taille ligne
    int ntcolonne = tcplateau + 1;  // nouvelle taille colonne

    // creer une nouvelle matrice de 1 colonne ou ligne de plus
    Tuile **nouveau_plateau;    // nouvelle matrice

    if (direction == 'N' || direction == 'S') {
        // allocation d'une nouvelle ligne
        nouveau_plateau = (Tuile**)malloc(ntligne * sizeof(Tuile*));
        for (int i = 0; i < ntligne; i++) {
            nouveau_plateau[i] = (Tuile*)malloc(tcplateau * sizeof(Tuile));
        }
        tlplateau = tlplateau + 1;
    } else if (direction == 'E' || direction == 'O') {
        // allocation d'une nouvelle colonne
        nouveau_plateau = (Tuile**)malloc(tlplateau * sizeof(Tuile*));
        for (int i = 0; i < tlplateau; i++) {
            nouveau_plateau[i] = (Tuile*)malloc(ntcolonne * sizeof(Tuile));
        }
        tcplateau = tcplateau + 1;
    }

    // copie du plateau actuelle dans cette nouvelle matrice
    for (int i = 0; i < atligne; i++) {
        for (int j = 0; j < atcolonne; j++) {
            nouveau_plateau[i][j] = plateau[i][j];
        }
    }

    // liberer l'ancien plateau
    for (int j = 0; j < atligne; j++)
        free(plateau[j]);
    free(plateau);

    // attribuer a l'ancien plateau le nouveau plateau
    plateau = nouveau_plateau;
}