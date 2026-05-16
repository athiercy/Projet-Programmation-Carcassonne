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
    char N, E, S, O, C;     // les directions N(ord), E(st), S(ud), O(uest), C(entre)
    struct meeple meeple;   // le meeple placée sur cette tuile
    int i, j;               // sa position sur le plateau
    bool existe;            // preuve de l'existence de la tuile sur le plateau
} Tuile;


// Variables globales
// extern = variables globales et accessibles pour tous les fichiers sources
extern struct tuile **plateau;      // un tableau 2D de tuiles
extern int tlplateau;               // nombre de lignes sur le plateau
extern int tcplateau;               // nombre de colonnes sur le plateau
extern struct tuile *pioche;        // un tableau 1D de tuiles
extern struct joueur joueur_1;
extern struct joueur joueur_2;


#endif