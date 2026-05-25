#include <stdio.h>
#include <stdlib.h>
#include <string.h>     // pour l'utilisation de strlen()
#include <ctype.h>      // pour l'utlisation de toupper()
#include "elements_jeu.h"
#include "lecture_csv.h"


Tuile *pioche;
int nb_tuiles_total=0,nb_tuiles_restantes=0;

//charge un fichier nom csv et initialise la pioche et nb_tuilestotal et restantes
void charger_fichier_csv(char* nom) {
    char row[50];  // une ligne dans le fichier
    int col = 0;    // une colonne dans le fichier
    char dir[5] = {0};  // pour stocker la première lettre de chaque paysage
    //Valeurs possibles : A(bbaye),R(oute),V(ille),P(re),v(illage)

    FILE* f = fopen(nom, "r");
    //pioche = (Tuile*)malloc(72 * sizeof(Tuile));    // 72 tuiles dans la pioche

    pioche=NULL;
    if (f) {
        while (fgets(row, 50, f)) // recupere la ligne i du fichier csv tant qu'il y a des lignes
        {
            pioche = realloc(pioche, (nb_tuiles_total + 1) * sizeof(Tuile));//rajoute une tuile à la pioche
            char* paysage = strtok(row, ", "); // les colonnes sont séparées par virgule
            while(paysage){// parcours de la ligne mot par mot
                if(strstr(paysage, "village") != NULL){
                    dir[col]='v';
                }
                else dir[col] = toupper(paysage[0]);      // lettre en majuscule
                paysage = strtok(NULL, ", ");//reset
                col++;
            }

            // ajout de chaque direction dans la tuile i de la pioche
            pioche[nb_tuiles_total].N = dir[0];
            pioche[nb_tuiles_total].E = dir[1];
            pioche[nb_tuiles_total].S = dir[2];
            pioche[nb_tuiles_total].O = dir[3];
            pioche[nb_tuiles_total].C = dir[4];

            pioche[nb_tuiles_total].i = nb_tuiles_total;   // position dans la pioche
            pioche[nb_tuiles_total].j = -1;   // position sur le plateau
            pioche[nb_tuiles_total].existe = false;   // n'existe pas sur le plateau
            pioche[nb_tuiles_total].meeple.couleur = '\0';
            pioche[nb_tuiles_total].meeple.emplacement = '\0';

            nb_tuiles_total++;
            
            col = 0;    // réinitialise l'indice de la colonne lors du passage à la ligne suivante
        }
        nb_tuiles_restantes=nb_tuiles_total;
        fclose(f);
    } else { printf("f == NULL \n"); }

    
}