#include <stdio.h>
#include <stdlib.h>
#include <string.h>     // pour l'utilisation de strlen()
#include <ctype.h>      // pour l'utlisation de toupper()
#include "elements_jeu.h"
#include "lecture_csv.h"


Tuile *pioche;
int nb_tuiles_restantes=0;

// Fonction : charge un fichier .csv et initialise la pioche
// Paramètres : le nom du fichier
void charger_fichier_csv(char* nom) {
    char row[50];  // une ligne dans le fichier
    int col = 0;    // une colonne dans le fichier
    char dir[5] = {0};  // pour stocker la première lettre de chaque paysage
    //Valeurs possibles : A(bbaye),R(oute),V(ille),P(re),v(illage)

    FILE* f = fopen(nom, "r");
    pioche = (Tuile*)malloc(72 * sizeof(Tuile));    // 72 tuiles dans la pioche

    if (f) {
        for (int i = 0; i < 72; i++) {
            fgets(row, 50, f);      // recupere la ligne i du fichier csv
            char* paysage = strtok(row, ", "); // les colonnes sont séparées par virgule
            while(paysage){// parcours de la ligne mot par mot
                if(strstr(paysage, "village") != NULL){
                    dir[col]='v';
                }
                else dir[col] = toupper(paysage[0]);      // lettre en majuscule
                paysage = strtok(NULL, ", ");
                col++;
            }

            // ajout de chaque direction dans la tuile i de la pioche
            pioche[i].N = dir[0];
            pioche[i].E = dir[1];
            pioche[i].S = dir[2];
            pioche[i].O = dir[3];
            pioche[i].C = dir[4];

            pioche[i].i = i;   // position dans la pioche
            pioche[i].j = -1;   // position sur le plateau
            pioche[i].existe = false;   // n'existe pas sur le plateau
            pioche[i].meeple.couleur = '\0';
            pioche[i].meeple.emplacement = '\0';

            nb_tuiles_restantes++;
            
            col = 0;    // réinitialise l'indice de la colonne lors du passage à la ligne suivante
        }
        fclose(f);
    } else { printf("f == NULL \n"); }

    
}


// pour le plateau test
void charger_fichier_csv_plateau(char* nom, Tuile*** p, int ligs, int cols) {
    char row[50];  // une ligne dans le fichier
    int col = 0;    // une colonne dans le fichier
    char dir[5] = {0};  // pour stocker la première lettres de chaque paysage

    FILE* f = fopen(nom, "r");
    *p = (Tuile**)malloc(ligs * sizeof(Tuile*));
    for (int i = 0; i < ligs; i++) {
        (*p)[i] = (Tuile*)malloc(cols * sizeof(Tuile));
    }

    printf("Ouverture de : '%s'\n", nom);
    if (f != NULL) {
        for (int i = 0; i < ligs; i++) {
            for (int k = 0; k < cols; k++) {
                fgets(row, 50, f);      // recupere la ligne i du fichier csv
                char* paysage = strtok(row, ", "); // les colonnes sont séparées par virgule
                while(paysage){// parcours de la ligne mot par mot
                    if(strstr(paysage, "village") != NULL){
                        dir[col]='v';
                    }
                    else dir[col] = toupper(paysage[0]);      // lettre en majuscule
                    paysage = strtok(NULL, ", ");
                    col++;
                }
                // ajout de chaque direction dans la tuile (i, k) du plateau
                (*p)[i][k].N = dir[0];
                (*p)[i][k].E = dir[1];
                (*p)[i][k].S = dir[2];
                (*p)[i][k].O = dir[3];
                (*p)[i][k].C = dir[4];

                (*p)[i][k].i = i;   // position sur le plateau
                (*p)[i][k].j = k;   // position sur le plateau
                (*p)[i][k].existe = true;   // existe sur le plateau
                (*p)[i][k].meeple.couleur = '\0';
                (*p)[i][k].meeple.emplacement = '\0';
                
                col = 0;    // réinitialise l'indice de la colonne lors du passage à la ligne suivante
                for (int j = 0; j < 5; j++) {   // réinitialisation du tableau des directions
                    dir[j] = '\0';
                }
            }
        }
        fclose(f);
    } else { printf("f == NULL \n"); }

    
}