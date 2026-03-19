#include <stdio.h>
#include <stdlib.h>
#include <string.h>     // pour l'utilisation de strlen()
#include <ctype.h>      // pour l'utlisation de toupper()
#include "lecture_csv.h"
#include "elements_jeu.h"


// Fonction : charge un fichier .csv et initialise la pioche
// Paramètres : le nom du fichier
void charger_fichier_csv(char* nom) {
    char *row;  // une ligne dans le fichier
    int col = 0;    // une colonne dans le fichier
    char dir[5][1] = {"", "", "", "", ""};  // pour stocker la première lettres de chaque paysage

    FILE* f = fopen(nom, "r");
    pioche = (Tuile*)malloc(72 * sizeof(Tuile));    // 72 tuiles dans la pioche

    for (int i = 0; i < 72; i++) {
        fgets(row, 50, f);      // récupère la ligne i du fichier csv
        for (int j = 0; j < strlen(row)-1; j++) {   // parcours de la ligne lettre par lettre
            if (row[j] == ',') {    // la virgule signifie qu'on change de colonne
                col++;
            } else if (dir[col][0] == '\0') {   // pour s'assurer qu'on mette seulement la première lettre du paysage
                dir[col][0] = toupper(row[j]);      // lettre en majuscule
            }
        }

        // ajout de chaque direction dans la tuile i de la pioche
        pioche[i].N = dir[0][0];
        pioche[i].E = dir[1][0];
        pioche[i].S = dir[2][0];
        pioche[i].O = dir[3][0];
        pioche[i].C = dir[4][0];
        
        col = 0;    // réinitialise l'indice de la colonne lors du passage à la ligne suivante
        for (int j = 0; j < 5; j++) {   // réinitialisation du tableau des directions
            dir[j][0] = '\0';
        }
    }

    fclose(f);
}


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


int main(void) {
    test_chargement_fichier();
    return 0;
}