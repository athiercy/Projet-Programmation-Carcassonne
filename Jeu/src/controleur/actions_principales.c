#include <stdio.h>
#include <stdlib.h>
#include "elements_jeu.h"
#include "lecture_csv.h"
#include "actions_fonctionnement.h"
#include "actions_principales.h"
#include "interface.h"


/* -------------------- DECLARATION DES VARIABLES GLOABLES -------------------- */
/* ---------------------------------------------------------------------------- */

// Variables globales déclarées dans le fichier "elements_jeu.h" 

Joueur joueur_1;
Joueur joueur_2;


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

//s'il reste au moins une tuile, renvoie l'indice dans la pioche de cette tuile, sinon renvoie -1
//laisser au joueur le choix de repiocher
int piocher_tuile(){
    int nb_tuiles_restantes=0;
    for(int i=0;i<72;i++){
        if(pioche[i].existe==false){
            nb_tuiles_restantes++;
        }
    }
    if(nb_tuiles_restantes){
        int i = rand() % 72;  //0 à 71
        if(pioche[i].existe==false){
        return i;}
    }
    return -1;
    
    
}

//place une tuile, la tourne ou repioche si besoin. si le joueur le souhaite, il peut finir la partie (renvoie une tuile avec existe==false)
//si tout s'est bien passé, renvoie la tuile placée
Tuile placer_tuile(int i){
    bool tour_fini=0;int x=-1,y=-1;
    afficher_tuile(pioche[i]);
    printf("Rentrer les coordonnées de la tuile (rentrer la ligne (i) puis la colonne (j)\nAutres: -1 pour tourner la tuile, -2 pour repiocher, -3 pour finir la partie)\n");
    int choix=-4;
    
    while (!tour_fini){
        while(scanf("%d", &choix)!=1){
            scanf("%d", &choix);
        }
        
        if(choix==-3){//fin de partie
            printf("fin de partie\n");
            return pioche[i];
        }
        else if(choix==-2){//repiocher
            printf("repiocher\n");
            i=piocher_tuile();
            afficher_tuile(pioche[i]);
            x=-1;y=-1;
        }
        else if(choix==-1){//tourner tuile
            printf("tourner tuile\n");
            tourner_tuile(&pioche[i]);
            afficher_tuile(pioche[i]);
            x=-1;y=-1;        }
        else{
            if(x==-1)      {x=choix;printf("i=%d\n",x);}
            else if(y==-1) {y=choix;printf("j=%d\n",y);}
            if(x!=-1&&y!=-1){
                pioche[i].i=x;
                pioche[i].j=y;
                if(verifier_continuite(pioche[i])&&plateau[x][y].existe==false){

                    plateau[x][y]=pioche[i];//ajouter au plateau
                    plateau[x][y].existe=true;

                    pioche[i].N='\0';pioche[i].E='\0';pioche[i].S='\0';pioche[i].O='\0';pioche[i].C='\0';//retirer de la pioche
                    pioche[i].i=i;
                    pioche[i].j=-1;
                    pioche[i].existe=true;//techniquement ça suffit mais on est prudents

                    if(x==0) etendre_plateau('N');
                    if(x==tlplateau-1) etendre_plateau('S');
                    if(y==0) etendre_plateau('O');
                    if(y==tcplateau-1) etendre_plateau('E');

                    tour_fini=1;
                    printf("Tuile placée\n");

                }
                else{
                    printf("La tuile ne suit pas la continuité du paysage ou il y a déjà une tuile\n");
                    pioche[i].i=i;
                    pioche[i].j=-1;
                    x=-1;y=-1;
                    printf("Rentrer les coordonnées de la tuile (rentrer i puis j)\nAutre: -1 pour tourner la tuile, -2 pour repiocher, -3 pour finir la partie)\n");

                }
            }
        }
    }
    return plateau[x][y];
}

//tourne une tuile dans le sens horaire
void tourner_tuile(Tuile* t){
    char temp;
    temp=t->N;
    t->N=t->O;
    t->O=t->S;
    t->S=t->E;
    t->E=temp;
}
