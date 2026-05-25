#include <stdio.h>
#include <stdlib.h> //srand
#include <time.h> //time

#include "actions_fonctionnement.h"
#include "actions_principales.h"
#include "interface.h"

int main(void) {
    srand(time(NULL));  //initialise random pour piocher_tuile
    initialiser();  
    
    while(nb_tuiles_restantes){
        changer_joueur_actif();
        afficher_haut_interface(0,0);
        Tuile *t=placer_tuile();
        placer_meeple(t);
        evaluer_zone(t);

        afficher_texte_colore("Appuyez sur entrée pour continuer",'W','W');
        while(getchar()!='\n'); //attendre entrée
    }
    evaluation_fin_partie();
    return 0;
}