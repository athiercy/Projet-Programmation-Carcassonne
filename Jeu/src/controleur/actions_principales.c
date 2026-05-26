#include <stdio.h>
#include <stdlib.h>

#include "elements_jeu.h"
#include "lecture_csv.h"
#include "actions_fonctionnement.h"
#include "actions_principales.h"
#include "interface.h"
#include <stdio.h>

/* -------------------- DECLARATION DES VARIABLES GLOBALES -------------------- */
/* ---------------------------------------------------------------------------- */

// Variables globales déclarées dans le fichier "elements_jeu.h" 

Joueur joueur_1;
Joueur joueur_2;
Joueur* joueur_actif;

/* --------------------------- FONCTIONS UTILITAIRES --------------------------- */
/* ---------------------------------------------------------------------------- */

//renvoie un int rentré par l'utilisateur
int lire_int(){
    int x;
    int resultat;

    while (1){//boucle infinie jusqua ce que entree valide
        resultat = scanf("%d", &x);
        if (resultat == 1){
            while (getchar() != '\n'); // vider le buffer
            return x;
        }
        printf("Veuillez entrer un entier : ");
        while (getchar() != '\n'); // supprimer entrée invalide
    }
}

//renvoie un char rentré par l'utilisateur
char lire_char(){
    char c;
    int resultat;
    while (1){
        resultat = scanf(" %c", &c);
        // espace avant %c = ignore espaces et '\n'
        if (resultat == 1){
            while (getchar() != '\n'); // vider le reste
            return c;
        }
        printf("Veuillez entrer un caractère : ");
        while (getchar() != '\n');
    }
}

/* --------------------------- FONCTIONS SECONDAIRES --------------------------- */
/* ---------------------------------------------------------------------------- */

//choix utilisateur de la couleur
char choix_couleur(){
    int couleur_invalide = 1, couleur_non_unique=1;
    char couleur;
    
    if(joueur_actif==&joueur_1) printf("--> Joueur 1 : \n");
    if(joueur_actif==&joueur_2) printf("--> Joueur 2 : \n");

    while (couleur_invalide || couleur_non_unique){
        printf("Choisir une couleur (R(ouge), J(aune), V(ert), B(leu), N(oir)) : ");
        couleur = lire_char();

        couleur_invalide = !(couleur == 'R' || couleur == 'J' || couleur == 'V' || couleur == 'B' || couleur == 'N');
        // si c'est le joueur_1 qui choisit on n'a pas besoin de comparer, par contre si c'est le joueur_2 on compare la couleur avec le joueur_1
        couleur_non_unique = (joueur_actif == &joueur_2) ? (joueur_1.couleur == couleur) : 0;
        if(couleur_invalide || couleur_non_unique) printf("Couleur non valide\n");
    }
    return couleur;
}

//s'il reste au moins une tuile, renvoie l'indice dans la pioche de cette tuile, sinon renvoie -1
int piocher_tuile(){
    while(nb_tuiles_restantes){
        int i = rand() % nb_tuiles_total;  //0 à nb_tuiles total
        if(pioche[i].existe==false){
        return i;}
    }
    return -1;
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

//ajoute les points au(x) joueur(s) qui ont gagnés et l'affiche
void attribuer_points(Tuile t,char emplacement,int meeples1,int meeples2, int points){
    /*
    Un joueur a plus de meeples : Il remporte la totalité des points
    Les joueurs ont le même nombre de meeples : chaque joueur remporte la totalité des points
    */
        if(meeples1>0||meeples2>0){
        if (meeples1 > meeples2)
        {
            joueur_1.score += points;
            afficher_points(t,emplacement,points,1);
        }
        else if (meeples1 < meeples2)
        {
            joueur_2.score += points;
            afficher_points(t,emplacement,points,2);
        }
        else
        {
            joueur_1.score += points;
            joueur_2.score += points;
            afficher_points(t,emplacement,points,0);
        }
    }
}

/* --------------------------- FONCTIONS PRINCIPALES --------------------------- */
/* ---------------------------------------------------------------------------- */


//charge le csv, initialise la tuile et le plateau, demande la couleur aux joueurs et les initialise
void initialiser() {
    system("clear");
    char *ftuiles = "./../data/tuiles_base_simplifiees.csv";

    //initialisation de la pioche
    charger_fichier_csv(ftuiles);      // chargement du fichier tuiles.csv

    // initialisation du plateau
    initialiser_plateau();

    // initialisation des 2 joueurs
    char couleur;
    //Joueur 1
    changer_joueur_actif();
    couleur=choix_couleur();
    initialiser_joueur(&joueur_1,couleur);
    //Joueur 2
    changer_joueur_actif();
    couleur=choix_couleur();
    initialiser_joueur(&joueur_2,couleur);
}

//place une tuile, la tourne ou repioche si besoin. si le joueur le souhaite, il peut finir la partie (appelle evaluation_fin_partie(), met fin au programme)
//si tout s'est bien passé, renvoie la tuile placée
Tuile* placer_tuile(){
    bool tour_fini=0;int x=-1,y=-1;
    int choix=-6;
    int i=piocher_tuile();
    afficher_haut_interface(0,0);
    while (!tour_fini){
        afficher_tuile(pioche[i]);
        afficher_choix(1);
        printf("Ligne=%d Colonne=%d\n",x,y);
        choix=lire_int();
        afficher_haut_interface(0,0);
        if(choix==-5){//reinitialise coords
            printf("CHOIX : réinitialiser coordonnées\n");
            x=-1;y=-1;
        }
        else if(choix==-4){//affiche aide
            printf("CHOIX : afficher aide\n");
            afficher_aide();
        }
        else if(choix==-3){//fin de partie
            printf("CHOIX : Fin de partie\n");
            evaluation_fin_partie(); //met fin au programme
        }
        else if(choix==-2){//repiocher
            printf("CHOIX : Repiocher\n");
            pioche[i].i=i;
            pioche[i].j=-1;
            i=piocher_tuile();
            x=-1;y=-1;
        }
        else if(choix==-1){//tourner tuile
            printf("CHOIX : Tourner tuile\n");
            tourner_tuile(&pioche[i]);
            x=-1;y=-1;        }
        else if(choix>=0){
            if(x==-1)      {x=choix;}
            else if(y==-1) {y=choix;}
            if(x>=0&&y>=0){
                pioche[i].i=x;
                pioche[i].j=y;
                if(verifier_continuite(pioche[i])){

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
                    afficher_texte_colore("La tuile ne suit pas la continuité du paysage ou il y a déjà une tuile\n",'W','W');
                    pioche[i].i=i;
                    pioche[i].j=-1;
                    x=-1;y=-1;
                }
            }
        }
        else{
            afficher_texte_colore("Choix non valide\n",'W','W');
        }
    }
    return &plateau[x][y];
}

//place un meeple et renvoie s'il a été placé
int placer_meeple(Tuile* t){
    bool tour_fini=0;
    int x=t->i, y=t->j;

    afficher_haut_interface(0,0);
    if(joueur_actif->reserve<=0){
        printf("Vous n'avez plus de meeple\n");
        return 0;
    }
    while (!tour_fini){
        afficher_tuile(*t);
        afficher_choix(2);
        printf("Ligne=%d Colonne=%d\n",x,y);

        int choix=lire_int();
        if(choix==-1){//afficher aide
            printf("CHOIX : afficher aide\n");
            afficher_aide();
        }
        else if(choix==1){
            afficher_choix(3);
            char choix_emplacement=lire_char();
            if(choix_emplacement==0){
                printf("CHOIX : afficher aide\n");
                afficher_aide();
            }
            else if((choix_emplacement=='N'||
                    choix_emplacement=='E'||
                    choix_emplacement=='S'||
                    choix_emplacement=='O'||
                    choix_emplacement=='C')
                    &&*obtenir_direction(t,choix_emplacement)!='v')
            {
                if(!verifier_meeple(*t,choix_emplacement)){
                    ajouter_meeple(t,choix_emplacement,joueur_actif->couleur);
                    printf("Meeple ajouté\n");
                    return 1;

                }
                else{
                    afficher_haut_interface(0,0);
                    afficher_texte_colore("il y a déjà un meeple dans cette zone\n",'W','W');
                }
                
            }

            else{
                afficher_haut_interface(0,0);
                afficher_texte_colore("Emplacement non valide\n",'W','W');
            }
        }
        else if(choix==0){
            tour_fini=1;
        }
    }
    return 0;//on n'a pas placé de meeple
}

//distribue les points d'un tableau de zones completes
void evaluer_zone(Tuile* t) {
    afficher_haut_interface(0,0);
    char* zones_completes=verifier_zones_tuile(*t);
    char directions[] ={'N','E','S','O','C'};
    //points*
    for(int i=0;i<5;i++){
        if(zones_completes[i]!=0){
            int* meeples=compter_meeples_zone(*t,directions[i]);
            int meeples_j1=meeples[0];
            int meeples_j2=meeples[1];
            if(meeples_j1>0||meeples_j2>0){
                int points=zone_points(*t,directions[i]);
                attribuer_points(*t,directions[i],meeples[0],meeples[1],points);
            }
        }
    }
}

//lancé quand le joueur souhaite arrêter ou qu'il n'y a plus de tuiles
//attribue tous les points des zones incomplètes, affiche le gagnant et met fin au programme
void evaluation_fin_partie(){
    //initialise un dv différent pour ne pas conflicter avec les fonctions
    initialiser_dv_final();
    afficher_haut_interface(0,0);
    afficher_texte_colore("FIN DE PARTIE\n",'W','W');
    char directions[] ={'N','E','S','O','C'};
    for(int x=0;x<tlplateau;x++){
        for(int y=0;y<tcplateau;y++){
            Tuile *t=&plateau[x][y];

            if(t->existe){
                for(int i=0;i<5;i++){
                    if(!direction_deja_visitee(dv_final,x,y,directions[i])){
                        char* paysage=obtenir_direction(t,directions[i]);

                        if(*paysage!=0&&!verifier_zone_complete(*t,directions[i])){
                            int* meeples=compter_meeples_zone(*t,directions[i]);
                            int meeples_j1=meeples[0];
                            int meeples_j2=meeples[1];
                            if(meeples_j1>0||meeples_j2>0){
                                int points=zone_points(*t,directions[i]); 
                                if(points>0)
                                    attribuer_points(*t,directions[i],meeples[0],meeples[1],points);
                            }
                            enlever_zone(*t,directions[i],dv_final); 
                        }

                    }

                }
                
            }
        }
    }

    liberer_dv_final();
    liberer_plateau();
    afficher_fin_de_partie();
    exit(0);
}