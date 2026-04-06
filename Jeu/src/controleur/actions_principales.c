#include <stdio.h>
#include <stdlib.h>
#include "elements_jeu.h"
#include "lecture_csv.h"
#include "actions_fonctionnement.h"
#include "actions_principales.h"


/* -------------------- DECLARATION DES VARIABLES GLOABLES -------------------- */
/* ---------------------------------------------------------------------------- */

// Variables globales déclarées dans le fichier "elements_jeu.h" 

struct joueur joueur_1;
struct joueur joueur_2;


/* ------------------------- DEROULEMENT DE LA PARTIE ------------------------- */
/* ---------------------------------------------------------------------------- */

void initialiser() {
    char *ftuiles = "./../data/tuiles_base_simplifiees.csv";

    charger_fichier_csv(ftuiles);      // chargement du fichier tuiles.csv

    // initialisation du plateau
    initialiser_plateau();

    // initialisation des 2 joueurs
    printf("--> Joueur 1 : \n");
    initialiser_joueur(&joueur_1);

    printf("--> Joueur 2 : \n");
    initialiser_joueur(&joueur_2);
}