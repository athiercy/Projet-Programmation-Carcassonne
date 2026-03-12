#ifndef ELEMENTS_JEU
#define ELEMENTS_JEU


typedef struct joueur {
    char couleur;   // la couleur du meeple
    short reserve;  // la réserve de meeple
    int score;      // le nombre de points du joueur
} Joueur;


typedef struct meeple {
    char couleur, emplacement[10];
    // couleur : la couleur du meeple
    // emplacement : sa position sur une tuile
} Meeple;


typedef struct tuile {
    char N, E, S, O, C;     // les directions N(ord), E(st), S(ud), O(uest), C(entre)
    struct meeple meeple;   // le meeple placée sur cette tuile
    int i, j;   // sa position sur le plateau
} Tuile;


struct tuile **plateau;     // un tableau 2D de tuiles
struct tuile *pioche;       // un tableau 1D de tuiles


#endif