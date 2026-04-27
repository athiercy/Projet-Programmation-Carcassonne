#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "elements_jeu.h"
#include "actions_fonctionnement.h"


/* -------------------- DECLARATION DES VARIABLES GLOABLES -------------------- */
/* ---------------------------------------------------------------------------- */

// Variables globales déclarées dans le fichier "elements_jeu.h" 

struct tuile **plateau;
int tlplateau, tcplateau;
char dv[3][3][5][1] = {{'\0'}};     // (verifier_meeple) liste des directions deja visitees des tuiles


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
            plateau[i][j].meeple.couleur = '\0';
            plateau[i][j].meeple.emplacement = '\0';
        }
    }

    plateau[1][1] = pioche[0];       // placement de la tuile de départ au centre du plateau
    plateau[1][1].i = 1;
    plateau[1][1].j = 1;
    plateau[1][1].existe = true;
    plateau[1][1].meeple.couleur = '\0';
    plateau[1][1].meeple.emplacement = '\0';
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


int tuile_existe(Tuile t) {
    if (t.existe == false) { return 0; }
    return 1;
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


int verifier_meeple(Tuile t, char direction) {
    int res1 = 0, res2 = 0, res3 = 0, res4 = 0;     // resultat des appels recursifs de la fonction
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    // terminaison
    if (t.meeple.emplacement == direction) { return 1; }    // s'il y a un meeple, retourner 1
    
    // verification des voisins directes d'une direction d'une tuile
    if (direction == 'C' && dv[x][y][4][0] == '\0') {   // dv[x][y][4][0] == '\0' => la direction de cette tuile n'a pas deja ete visitee
        dv[x][y][4][0] = 'C';   // ajout de cette direction dans la liste des directions deja visitees
        if (t.C == t.N || (t.C == 'V' && t.N == 'B') || (t.C == 'B' && t.N == 'V')) { res1 = verifier_meeple(t, 'N'); }   // une ville peut aussi etre nommee blason
        if (t.C == t.E || (t.C == 'V' && t.E == 'B') || (t.C == 'B' && t.E == 'V')) { res2 = verifier_meeple(t, 'E'); }
        if (t.C == t.S || (t.C == 'V' && t.S == 'B') || (t.C == 'B' && t.S == 'V')) { res3 = verifier_meeple(t, 'S'); }
        if (t.C == t.O || (t.C == 'V' && t.O == 'B') || (t.C == 'B' && t.O == 'V')) { res4 = verifier_meeple(t, 'O'); }
    } else if (direction == 'N' && dv[x][y][0][0] == '\0') {
        dv[x][y][0][0] = 'N';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.N == t.C || (t.N == 'V' && t.C == 'B') || (t.N == 'B' && t.C == 'V')) { res1 = verifier_meeple(t, 'C'); }   // une ville peut aussi etre nommee blason

        if ((t.N == plateau[x-1][y].S) && (tuile_existe(plateau[x-1][y]) == 1)) { 
            res2 = verifier_meeple(plateau[x-1][y], 'S'); 
        } else if (((t.N == 'V' && plateau[x-1][y].S == 'B') || (t.N == 'B' && plateau[x-1][y].S == 'V')) && (tuile_existe(plateau[x-1][y]) == 1)) { 
            res2 = verifier_meeple(plateau[x-1][y], 'S'); 
        }
    } else if (direction == 'E' && dv[x][y][1][0] == '\0') {
        dv[x][y][1][0] = 'E';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.E == t.C || (t.E == 'V' && t.C == 'B') || (t.E == 'B' && t.C == 'V')) { res1 = verifier_meeple(t, 'C'); }   // une ville peut aussi etre nommee blason

        if ((t.E == plateau[x][y+1].O) && (tuile_existe(plateau[x][y+1]) == 1)) { 
            res2 = verifier_meeple(plateau[x][y+1], 'O'); 
        } else if (((t.E == 'V' && plateau[x][y+1].O == 'B') || (t.E == 'B' && plateau[x][y+1].O == 'V')) && (tuile_existe(plateau[x][y+1]) == 1)) {
            res2 = verifier_meeple(plateau[x][y+1], 'O'); 
        }
    } else if (direction == 'S' && dv[x][y][2][0] == '\0') {
        dv[x][y][2][0] = 'S';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.S == t.C || (t.S == 'V' && t.C == 'B') || (t.S == 'B' && t.C == 'V')) { res1 = verifier_meeple(t, 'C'); }   // une ville peut aussi etre nommee blason

        if ((t.S == plateau[x+1][y].N) && (tuile_existe(plateau[x+1][y]) == 1)) { 
            res2 = verifier_meeple(plateau[x+1][y], 'N'); 
        } else if (((t.S == 'V' && plateau[x+1][y].N == 'B') || (t.S == 'B' && plateau[x+1][y].N == 'V')) && (tuile_existe(plateau[x+1][y]) == 1)) {
            res2 = verifier_meeple(plateau[x+1][y], 'N'); 
        }
    } else if (direction == 'O' && dv[x][y][3][0] == '\0') {
        dv[x][y][3][0] = 'O';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.O == t.C || (t.O == 'V' && t.C == 'B') || (t.O == 'B' && t.C == 'V')) { res1 = verifier_meeple(t, 'C'); }   // une ville peut aussi etre nommee blason

        if ((t.O == plateau[x][y-1].E) && (tuile_existe(plateau[x][y-1]) == 1)) { 
            res2 = verifier_meeple(plateau[x][y-1], 'E'); 
        } else if (((t.O == 'V' && plateau[x][y-1].E == 'B') || (t.O == 'B' && plateau[x][y-1].E == 'V')) && (tuile_existe(plateau[x][y-1]) == 1)) {
            res2 = verifier_meeple(plateau[x][y-1], 'E');
        }
    }
    
    if (res1 == 1 || res2 == 1 || res3 == 1 || res4 == 1) { return 1; }     // un meeple a ete trouve lors d'une verification
    else { return 0; }  // aucun meeple n'a ete trouvee lors d'une verification
}