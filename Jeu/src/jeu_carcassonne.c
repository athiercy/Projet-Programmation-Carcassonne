#include <stdio.h>
#include "elements_jeu.h"
#include "lecture_csv.h"
#include "actions_principales.h"
#include "actions_fonctionnement.h"

/*
    Pour l'instant je me sert de ce fichier pour effectuer des tests sur le fonctions crées.
*/

void test_chargement_fichier() {
    char *filename = "./../data/tuiles_base_simplifiees.csv";
    charger_fichier_csv(filename);

    for (int i = 0; i < 2; i++) {
        printf("pioche[%d].%c : %c \n", i, 'N', pioche[i].N);
        printf("pioche[%d].%c : %c \n", i, 'E', pioche[i].E);
        printf("pioche[%d].%c : %c \n", i, 'S', pioche[i].S);
        printf("pioche[%d].%c : %c \n", i, 'O', pioche[i].O);
        printf("pioche[%d].%c : %c \n", i, 'C', pioche[i].C);
        printf("------------------------------------------------ \n");
    }
}


void test_initialiser() {
    initialiser();
}


int main(void) {
    test_chargement_fichier();
    initialiser();
    return 0;
}