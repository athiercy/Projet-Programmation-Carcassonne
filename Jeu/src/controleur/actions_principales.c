#include <stdio.h>
#include <stdlib.h>
#include "elements_jeu.h"
#include "lecture_csv.h"
#include "actions_principales.h"


struct tuile **plateau;

/* -------------------- DEROULEMENT DE LA PARTIE -------------------- */
/* ------------------------------------------------------------------ */

// Fonction : initialise une partie
void initialiser() {
    char *ftuiles = "./../data/tuiles_base_simplifiees.csv";

    charger_fichier_csv(ftuiles);      // chargement du fichier tuiles.csv

    // initialisation du plateau
    plateau = (Tuile**)malloc(3 * sizeof(Tuile*));
    for (int i = 0; i < 3; i++)
        plateau[i] = (Tuile*)malloc(3 * sizeof(Tuile));

    // initialisation des 2 joueurs
}