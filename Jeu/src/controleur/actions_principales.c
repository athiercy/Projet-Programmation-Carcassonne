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
Joueur* joueur_actif;


/* ------------------------- DEROULEMENT DE LA PARTIE ------------------------- */
/* ---------------------------------------------------------------------------- */

void initialiser() {
    char *ftuiles = "./../data/tuiles_base_simplifiees.csv";

    //initialisation de la pioche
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
    while(nb_tuiles_restantes){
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
    int choix=-4;
    while (!tour_fini){
        afficher_haut_interface(0,0);
        afficher_tuile(pioche[i]);
        afficher_choix(1);
        printf("i=%d j=%d\n",x,y);
        while(scanf("%d", &choix)!=1){
            scanf("%d", &choix);
        }
        if(choix==-5){//fin de partie
            printf("CHOIX : réinitialiser coordonnées\n");
            x=-1;y=-1;
        }
        else if(choix==-4){//fin de partie
            printf("CHOIX : afficher aide\n");
            afficher_aide();
        }
        else if(choix==-3){//fin de partie
            printf("CHOIX : Fin de partie\n");
            return pioche[i];
        }
        else if(choix==-2){//repiocher
            printf("CHOIX : Repiocher\n");
            i=piocher_tuile();
            x=-1;y=-1;
        }
        else if(choix==-1){//tourner tuile
            printf("CHOIX : Tourner tuile\n");
            tourner_tuile(&pioche[i]);
            x=-1;y=-1;        }
        else{
            if(x==-1)      {x=choix;}
            else if(y==-1) {y=choix;}
            if(x>=0&&y>=0){
                pioche[i].i=x;
                pioche[i].j=y;
                if(verifier_continuite(pioche[i])&&plateau[x][y].existe==false){

                    ajouter_tuile_plateau(pioche[i],x,y);
                    retirer_tuile_pioche(i);
                    nb_tuiles_restantes--;

                    if(x==0) etendre_plateau('N');
                    if(x==tlplateau-1) etendre_plateau('S');
                    if(y==0) etendre_plateau('O');
                    if(y==tcplateau-1) etendre_plateau('E');

                    //modifier les valeurs post extension pour le renvoi
                    if(x==0) x++;
                    if(y==0) y++;

                    tour_fini=1;
                    printf("Tuile placée\n");

                }
                else{
                    printf("La tuile ne suit pas la continuité du paysage ou il y a déjà une tuile\n");
                    pioche[i].i=i;
                    pioche[i].j=-1;
                    x=-1;y=-1;
                    afficher_choix(1);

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
