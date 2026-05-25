#ifndef ELEMENTS_JEU
#define ELEMENTS_JEU

#include <stdbool.h>    // pour "existe" dans struct tuile

// Déclaration des structures
typedef struct joueur Joueur;
typedef struct meeple Meeple;
typedef struct tuile Tuile;


// Définition des structures
typedef struct joueur {
    char couleur;   // la couleur du meeple
    short reserve;  // la réserve de meeple
    int score;      // le nombre de points du joueur
} Joueur;


typedef struct meeple {
    char couleur;       // la couleur du meeple
    char emplacement;   // sa position sur une tuile
} Meeple;


typedef struct tuile {
    /* les directions N(ord), E(st), S(ud), O(uest), C(entre)
    Valeurs possibles: A(bbaye),R(oute),V(ille),P(re),B(lason),v(illage)*/
    char N, E, S, O, C;     
    Meeple meeple;   // le meeple placée sur cette tuile
    int i, j;               // sa position sur le plateau
    bool existe;            // preuve de l'existence de la tuile sur le plateau
} Tuile;


// Variables globales
// extern = variables globales et accessibles pour tous les fichiers sources
extern Tuile **plateau;      // un tableau 2D de tuiles
extern int tlplateau;               // nombre de lignes sur le plateau
extern int tcplateau;               // nombre de colonnes sur le plateau
extern Tuile *pioche;        // un tableau 1D de tuiles
extern Joueur joueur_1;
extern Joueur joueur_2;
extern Joueur* joueur_actif;
extern int nb_tuiles_total,nb_tuiles_restantes;


#endif