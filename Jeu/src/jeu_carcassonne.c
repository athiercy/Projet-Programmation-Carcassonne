#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <time.h> //pour srand

#include "elements_jeu.h"
#include "lecture_csv.h"
#include "actions_principales.h"
#include "actions_fonctionnement.h"
#include "interface.h"


int main(void) {
    srand(time(NULL));
    system("clear");
    initialiser();
    taille_terminal();
    
        while(nb_tuiles_restantes){
        changer_joueur_actif();
        afficher_haut_interface(0,0);
        Tuile *t=placer_tuile();
        placer_meeple(t);
        evaluer_zone(t);

        afficher_texte_colore("Appuyez sur entrée pour continuer",'W','W');
        while(getchar()!='\n'); //attendre entrée
    }
    printf("arret");
    //evaluation_fin_partie();
    return 0;
}