#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "elements_jeu.h"
#include "actions_fonctionnement.h"


/* -------------------- DECLARATION DES VARIABLES GLOABLES -------------------- */
/* ---------------------------------------------------------------------------- */

// Variables globales declarees dans le fichier "elements_jeu.h" 

Tuile **plateau;
int tlplateau, tcplateau;
char ***dv=NULL;     // 9 et 9, nombre de ligne max. et nombre de colonne max. respectivement
int meme_fonction = 0;  // pour initialisation de la liste des directions deja visitees des tuiles. si on est toujours dans la meme fonction alors 
                        // on initialise sinon on n'initialise pas




/*
    liberer l'espace memoire occupe par la liste des directions des tuiles deja visitees
    apres chaque utilisation du tableau, utile pour les autres fonctions 
    utilisant ce tableau
*/
void liberer_dv() {
    for (int j = 0; j < tlplateau; j++) {
        for (int k = 0; k < tcplateau; k++) {
            free(dv[j][k]);
        }
        free(dv[j]);
    }
    free(dv);
    dv = NULL;
}




void allouer_dv() {
    dv = (char***)malloc(tlplateau * sizeof(char**));      // ligne
    for (int i = 0; i < tlplateau; i++) {
        dv[i] = (char**)malloc(tcplateau * sizeof(char*));  // colonne
        for (int j = 0; j < tcplateau; j++) {
            dv[i][j] = (char*)malloc(5 * sizeof(char));    // tableau de 5 caracteres
            for (int k = 0; k < 5; k++) {
                dv[i][j][k] = '\0';
            }
        }
    }
}




/*
    initialiser la liste des directions des tuiles deja visitees
    apres chaque utilisation du tableau, utile pour les autres fonctions 
    utilisant ce tableau
*/
void initialiser_dv() {
    // dv[tlplateau][tcplateau][5][1] = dv[ligne][colonne][nombre de chaine de caracteres][longueur des chaines de caracteres]

    if (dv == NULL) { allouer_dv(); }   // alloue dv si le tableau est nul
    else {
        for (int i = 0; i < tlplateau; i++) {
            for (int j = 0; j < tcplateau; j++) {
                for (int k = 0; k < 5; k++) {
                    if (dv[i][j][k] != '\0') {      // reinitialise seulement les valeurs qui ont ete ecrite
                        dv[i][j][k] = '\0';
                    }
                }
            }
        }
    }
}




/*
    cette version cause une corruption du tas au niveau de liberer_dv()
*/
void initialiser_dv_2() {
    // dv[tlplateau][tcplateau][5][1] = dv[ligne][colonne][nombre de chaine de caracteres][longueur des chaines de caracteres]

    if (dv != NULL) { liberer_dv(); }

    dv = (char***)malloc(tlplateau * sizeof(char**));      // ligne
    for (int i = 0; i < tlplateau; i++) {
        dv[i] = (char**)malloc(tcplateau * sizeof(char*));  // colonne
        for (int j = 0; j < tcplateau; j++) {
            dv[i][j] = (char*)malloc(5 * sizeof(char));    // tableau de 5 caracteres
            for (int k = 0; k < 5; k++) {
                dv[i][j][k] = '\0';
            }
        }
    }
}




void liberer_plateau() {
    for (int i = 0; i < tlplateau; i++) {
        free(plateau[i]);
    }
    free(plateau);
    plateau = NULL;
}

void initialiser_tuile(Tuile **p,int i,int j){
    p[i][j].N = '\0';
    p[i][j].E = '\0';
    p[i][j].S = '\0';
    p[i][j].O = '\0';
    p[i][j].C = '\0';

    p[i][j].i = i;
    p[i][j].j = j;
    p[i][j].existe = false;
    p[i][j].meeple.couleur = '\0';
    p[i][j].meeple.emplacement = '\0';
}




void initialiser_plateau() {
    tlplateau = 3;
    tcplateau = 3;
    plateau = (Tuile**)malloc(3 * sizeof(Tuile*));      // allocation du plateau, initialement de taille 3*3
    for (int i = 0; i < 3; i++) {
        plateau[i] = (Tuile*)malloc(3 * sizeof(Tuile));
        for (int j = 0; j < 3; j++) {
            initialiser_tuile(plateau,i,j);
        }
    }

    plateau[1][1] = pioche[0];       // placement de la tuile de depart au centre du plateau
    plateau[1][1].i = 1;
    plateau[1][1].j = 1;
    plateau[1][1].existe = true;
    plateau[1][1].meeple.couleur = '\0';
    plateau[1][1].meeple.emplacement = '\0';
    // retrait de la tuile centrale de la pioche
    pioche[0].N = '\0';
    pioche[0].E = '\0';
    pioche[0].S = '\0';
    pioche[0].O = '\0';
    pioche[0].C = '\0';
    pioche[0].existe=true;
}

void initialiser_joueur(Joueur *j){
    j->score = 0;
    j->reserve = 7;
    j->couleur = '\0';

    bool couleur_invalide = !(j->couleur == 'R' || j->couleur == 'J' || j->couleur == 'V' || j->couleur == 'B' || j->couleur == 'N');
    // si c'est le joueur_1 qui choisit on n'a pas besoin de comparer, par contre si c'est le joueur_2
    // on compare la couleur avec le joueur_1
    bool couleur_non_unique = (j == &joueur_2) ? (joueur_1.couleur == joueur_2.couleur) : 0;

    while (couleur_invalide || couleur_non_unique)

    {
        printf("Choisir une couleur (R(ouge), J(aune), V(ert), B(leu), N(oir)) : ");
        scanf("%c", &j->couleur);
        getchar();
        couleur_invalide = !(j->couleur == 'R' || j->couleur == 'J' || j->couleur == 'V' || j->couleur == 'B' || j->couleur == 'N');
        couleur_non_unique = (j == &joueur_2) ? (joueur_1.couleur == joueur_2.couleur) : 0;
    }
}

//renvoie 1 si tuile existe, sinon 0
int tuile_existe(Tuile t) {
    if (t.existe == false) { return 0; }
    return 1;
}




//renvoie 1 si existe, sinon 0
// verifie si une case existe sur le plateau en connaissant ses coordonnees
//renvoie 0 si out of bounds du plateau, 1 sinon
int case_existe_coordonnees(int i, int j) {
    if (i < 0 || i >= tlplateau || j < 0 || j >= tcplateau) { return 0; }
    return 1;
}

//transforme un char en la direction de la tuile
char* obtenir_direction(Tuile *t, char direction) {
    switch(direction) {
        case 'N':
            return &t->N;
        case 'E':
            return &t->E;
        case 'S':
            return &t->S;
        case 'O':
            return &t->O;
        case 'C':
            return &t->C;
        default:
            return NULL;
    }
}

//simple fonction pour vérifier si direction1==direction2 (sans oublier les blasons)
//attention : ne prend pas en compte les \0: les traiter à part
int continu(char direction1,char direction2){
    return (direction1 == direction2 || (direction1 == 'V' && direction2 == 'B') || (direction1 == 'B' && direction2 == 'V'));
}

//1 si continu, sinon 0
//utilisé pour vérifier si on peut placer une tuile
int verifier_continuite(Tuile t) {
    int x = t.i;    // indice de la tuile a verifier
    int y = t.j;
    if(!case_existe_coordonnees(x,y)) return 0;
    char pdirs[4]={0};

    // liste des des directions à regarder sur une des tuiles adjacentes
    if(case_existe_coordonnees(x-1, y))pdirs[0]=plateau[x-1][y].S;// tuile Nord, on regarde direction Sud cette tuile
    if(case_existe_coordonnees(x, y+1))pdirs[1]=plateau[x][y+1].O;// tuile Est, on regarde direction Ouest cette tuile
    if(case_existe_coordonnees(x+1, y))pdirs[2]=plateau[x+1][y].N;// tuile Sud, on regarde direction Nord de cette tuile
    if(case_existe_coordonnees(x, y-1))pdirs[3]=plateau[x][y-1].E;// tuile Ouest, on regarde direction Est cette tuile

    char tdirs[4] = {t.N, t.E, t.S, t.O};   // liste des directions de la tuile a verifier

    for(int i=0;i<4;i++){
        if(!continu(tdirs[i],pdirs[i])&&pdirs[i]!='\0'){
            /* si la direction de la tuile a verifier != la direction de la tuile adjacente, alors la tuile a verifier ne suis PAS la continuite de l'illustration
            si la direction de cette tuile adjacente est non nulle (cas ou il n'y a pas encore de tuile placee a cette endroit) */
            return 0;
        }
    }
    return 1;   // si tout c'est bien passe, alors la tuile a verifier suis la continuite de l'illustration
}



//rajoute une ligne ou une colonne dans la direction souhaitée
void etendre_plateau(char direction) {
    int ntligne = tlplateau + (direction == 'N'||direction == 'S');    // nouvelle taille ligne
    int ntcolonne = tcplateau + (direction == 'E'||direction == 'O');  // nouvelle taille colonne

    // creer une nouvelle matrice de 1 colonne ou ligne de plus
    Tuile **nouveau_plateau;    // nouvelle matrice
    // allocation des nouvelles lignes
    nouveau_plateau = (Tuile**)malloc(ntligne * sizeof(Tuile*));
    // allocation des nouvelles colonnes
    for (int i = 0; i < ntligne; i++) {
        nouveau_plateau[i] = (Tuile*)malloc(ntcolonne * sizeof(Tuile));
    }


    //initialisation du nouveau plateau
    for (int i = 0; i < ntligne; i++) {
        for (int j = 0; j < ntcolonne; j++) {
            initialiser_tuile(nouveau_plateau,i,j); 
        }
    }


    // copie du plateau actuel dans cette nouvelle matrice

    //si étendre au nord ou à l'ouest, decaler la copie
    int horizontal=0,vertical=0;
    if(direction == 'N')vertical++;
    if(direction == 'O')horizontal++;
    
    for (int i = 0; i < tlplateau; i++) {
        for (int j = 0; j < tcplateau; j++) {
            nouveau_plateau[i + vertical][j + horizontal] = plateau[i][j];
            nouveau_plateau[i + vertical][j + horizontal].i = i + vertical;     //correction des coordonnées dans la Tuile
            nouveau_plateau[i + vertical][j + horizontal].j = j + horizontal;
        }
    }

    // liberer l'ancien plateau
    for (int j = 0; j < tlplateau; j++)
        free(plateau[j]);
    free(plateau);

    // attribuer a l'ancien plateau le nouveau plateau
    plateau = nouveau_plateau;
    tlplateau=ntligne;
    tcplateau=ntcolonne;
}



//renvoie 1 si on trouve un meeple, 0 sinon
int verifier_meeple(Tuile t, char direction) {
    meme_fonction=0;
    int res=verifier_meeple_rec(t,direction);
    meme_fonction=1;
    return res;
}

int verifier_meeple_rec(Tuile t, char direction){
    int res1 = -1, res2 = -1, res3 = -1, res4 = -1;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    // si on est toujours dans la meme fonction (cas recurrence) alors on ne doit pas initialiser "dv"
    if (meme_fonction == 0) { 
        initialiser_dv(); meme_fonction = 1; 
    }

    //cas d'une abbaye
    if(direction=='C' && t.C=='A') {return 0;}

    // terminaison
    if (t.meeple.emplacement == direction) { return 1; }    // s'il y a un meeple, retourner 1

    // verification des voisins directs d'une direction d'une tuile
    // dv[x][y][_] == '\0' => la direction de cette tuile n'a pas deja ete visitee
    // N=0 E=1 S=2 O=3 C=4
    if (direction == 'C' && dv[x][y][4] == '\0') {  //emplacement à vérifier au CENTRE et non visité   

        dv[x][y][4] = 'C';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.C == t.N || (t.C == 'V' && t.N == 'B') || (t.C == 'B' && t.N == 'V')) { res1 = verifier_meeple_rec(t, 'N'); }   // une ville peut aussi etre nommee blason
        if (t.C == t.E || (t.C == 'V' && t.E == 'B') || (t.C == 'B' && t.E == 'V')) { res2 = verifier_meeple_rec(t, 'E'); }
        if (t.C == t.S || (t.C == 'V' && t.S == 'B') || (t.C == 'B' && t.S == 'V')) { res3 = verifier_meeple_rec(t, 'S'); }
        if (t.C == t.O || (t.C == 'V' && t.O == 'B') || (t.C == 'B' && t.O == 'V')) { res4 = verifier_meeple_rec(t, 'O'); }

    } else if (direction == 'N' && dv[x][y][0] == '\0') {  //emplacement à vérifier au NORD et non visité

        dv[x][y][0] = 'N';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.N == t.C || (t.N == 'V' && t.C == 'B') || (t.N == 'B' && t.C == 'V')) { res1 = verifier_meeple_rec(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x-1, y) == 1) {     // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.N == plateau[x-1][y].S) || (t.N == 'V' && plateau[x-1][y].S == 'B') || (t.N == 'B' && plateau[x-1][y].S == 'V')) {
                res2 = verifier_meeple_rec(plateau[x-1][y], 'S');
            }
        }

    } else if (direction == 'E' && dv[x][y][1] == '\0') {  //emplacement à vérifier à l'EST et non visité
        
        dv[x][y][1] = 'E';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.E == t.C || (t.E == 'V' && t.C == 'B') || (t.E == 'B' && t.C == 'V')) { res1 = verifier_meeple_rec(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x, y+1) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.E == plateau[x][y+1].O) || (t.E == 'V' && plateau[x][y+1].O == 'B') || (t.E == 'B' && plateau[x][y+1].O == 'V')) {
                res2 = verifier_meeple_rec(plateau[x][y+1], 'O');
            }
        }

    } else if (direction == 'S' && dv[x][y][2] == '\0') {  //emplacement à vérifier au SUD et non visité

        dv[x][y][2] = 'S';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.S == t.C || (t.S == 'V' && t.C == 'B') || (t.S == 'B' && t.C == 'V')) { res1 = verifier_meeple_rec(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x+1, y) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.S == plateau[x+1][y].N) || (t.S == 'V' && plateau[x+1][y].N == 'B') || (t.S == 'B' && plateau[x+1][y].N == 'V')) {
                res2 = verifier_meeple_rec(plateau[x+1][y], 'N');
            }
        }

    } else if (direction == 'O' && dv[x][y][3] == '\0') {  //emplacement à vérifier à l'OUEST et non visité

        dv[x][y][3] = 'O';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.O == t.C || (t.O == 'V' && t.C == 'B') || (t.O == 'B' && t.C == 'V')) { res1 = verifier_meeple_rec(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x, y-1) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.O == plateau[x][y-1].E) || (t.O == 'V' && plateau[x][y-1].E == 'B') || (t.O == 'B' && plateau[x][y-1].E == 'V')) {
                res2 = verifier_meeple_rec(plateau[x][y-1], 'E');
            }
        }

    }

    if (res1 == 1 || res2 == 1 || res3 == 1 || res4 == 1) { return 1; }     // un meeple a ete trouve lors d'une verification
    else { return 0; }  // aucun meeple n'a ete trouvee lors d'une verification
}




//renvoie 1 si la zone est complète, 0 sinon, (renvoie automatiquement 0 pour pré et village)
int verifier_zone_complete(Tuile t, char direction) {
    meme_fonction=0;
    int res = verifier_zone_complete_rec(t,direction);
    meme_fonction=1;
    return res;
}
int verifier_zone_complete_rec(Tuile t, char direction) {
    int res1 = -1, res2 = -1, res3 = -1, res4 = -1;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    // si on est toujours dans la meme fonction (cas recurrence) alors on ne doit pas initialiser "dv"
    if (meme_fonction == 0) { 
        initialiser_dv(); meme_fonction = 1; 
    }

    //cas spécial d'une abbaye:
    if(direction=='C' && t.C=='A'){
        //si toutes les cases voisines existent
        if ((case_existe_coordonnees(x-1, y) == 1) && (case_existe_coordonnees(x, y+1) == 1) &&
        (case_existe_coordonnees(x+1, y) == 1) && (case_existe_coordonnees(x, y-1) == 1)){
            //si il manque une seule tuile dans les 8 autour, renvoyer 0
            int dir[3]={-1,0,1};
            for(int i=0;i<3;i++){
                for(int j=0;j<3;j++){
                    if(plateau[x+dir[i]][y+dir[j]].existe==false){
                        return 0;
                    }
                }
            }
            return 1;
        }
    }

    //cas spécial d'un pré (les prés ne se complètent pas)
    if(*obtenir_direction(&t,direction)=='P'){
        return 0;
    }

    //cas village
    if((*obtenir_direction(&t,direction)=='v')
    ){
        return 0;
    }

    //cas des villes, routes, villages

    // terminaison quand out of bond
    /* 
        les tuiles qui sont au bord du plateau auront forcement un voisin inexistant puisque la tuile tel que x et y n'appartiennent pas à l'intervalle
        [0, tlplateau/tcplateau] est inexistante.
        donc 1 ou 2 directions d'une tuile au bord sont sur les bords du plateau et ont donc un voisin inexistant. 
    */
    if ((x == 0 && direction == 'N') || (x == tlplateau-1 && direction == 'S') || 
        (y == 0 && direction == 'O') || (y == tcplateau-1 && direction == 'E')) { return 0; }

    //terminaison qd voisin nul
    if(case_existe_coordonnees(x-1, y)&&(direction == 'N' && plateau[x-1][y].S == '\0')){return 0;}
    if(case_existe_coordonnees(x, y+1)&&(direction == 'E' && plateau[x][y+1].O == '\0')){return 0;}
    if(case_existe_coordonnees(x+1, y)&&(direction == 'S' && plateau[x+1][y].N == '\0')){return 0;}
    if(case_existe_coordonnees(x, y-1)&&(direction == 'O' && plateau[x][y-1].E == '\0')){return 0;}

    // verification des voisins directs d'une direction d'une tuile
    if (direction == 'C' && dv[x][y][4] == '\0') {   // dv[x][y][4] == '\0' => la direction de cette tuile n'a pas deja ete visitee
        dv[x][y][4] = 'C';   // ajout de cette direction dans la liste des directions deja visitees

        if (continu(t.C,t.N)) { res1 = verifier_zone_complete_rec(t, 'N'); }   // une ville peut aussi etre nommee blason
        if (continu(t.C,t.E)) { res2 = verifier_zone_complete_rec(t, 'E'); }
        if (continu(t.C,t.S)) { res3 = verifier_zone_complete_rec(t, 'S'); }
        if (continu(t.C,t.O)) { res4 = verifier_zone_complete_rec(t, 'O'); }

    } else if (direction == 'N' && dv[x][y][0] == '\0') {
        dv[x][y][0] = 'N';
        if (continu(t.N,t.C)) {
            res1 = verifier_zone_complete_rec(t, 'C'); }
        if (case_existe_coordonnees(x-1, y) == 1) {     // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            Tuile casenord= plateau[x-1][y];
            if (continu(t.N,casenord.S)) {
                res2 = verifier_zone_complete_rec(casenord, 'S');
            }
        }

    } else if (direction == 'E' && dv[x][y][1] == '\0') {
        dv[x][y][1] = 'E';
        if (continu(t.E,t.C)) {
            res1 = verifier_zone_complete_rec(t, 'C'); }
        if (case_existe_coordonnees(x, y+1) == 1) {
            Tuile caseest= plateau[x][y+1]; 
            if (continu(t.E,caseest.O)) {
                res2 = verifier_zone_complete_rec(caseest, 'O');
            }
        }

    } else if (direction == 'S' && dv[x][y][2] == '\0') {
        dv[x][y][2] = 'S';
        if (continu(t.S,t.C)) { 
            res1 = verifier_zone_complete_rec(t, 'C'); }
        if (case_existe_coordonnees(x+1, y) == 1) {
            Tuile casesud= plateau[x+1][y];
            if (continu(t.S,casesud.N)) {
                res2 = verifier_zone_complete_rec(casesud, 'N');
            }
        }
    } else if (direction == 'O' && dv[x][y][3] == '\0') {
        dv[x][y][3] = 'O';
        if (continu(t.O,t.C)) { 
            res1 = verifier_zone_complete_rec(t, 'C'); }
        if (case_existe_coordonnees(x, y-1) == 1) {
            Tuile caseouest= plateau[x][y-1];
            if (continu(t.O,caseouest.E)) {
                res2 = verifier_zone_complete_rec(caseouest, 'O');
            }
        }
    }

    if ((res1 == 0) || (res2 == 0) || (res3 == 0) || (res4 == 0)) { return 0; }     // si l'une des directions a un voisin nul alors la zone est incomplete
    else { return 1; }
}

//renvoie 1 si direction1 et direction2 dont partie de la même zone, 0 sinon
int meme_zone(Tuile t, char direction1,char direction2) {
    initialiser_dv();
    Tuile* adresse_tuile=&plateau[t.i][t.j];
    int res = meme_zone_rec(t,direction1,direction2,adresse_tuile);
    meme_fonction=1;
    return res;
}
int meme_zone_rec(Tuile t, char direction1,char direction2,Tuile* adresse_tuile) {
    int res1 = -1, res2 = -1, res3 = -1, res4 = -1;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    //abbaye
    if(*obtenir_direction(&t,direction1)=='A'){return 0;}
    
    //prés et villages déjà retirés dans verifier_zone_complete

    //cas des villes, routes, villages

    if(&plateau[x][y]==adresse_tuile&&direction1==direction2){
        return 1;//on a trouvé la même tuile, et la même direction
    }
    // terminaison quand out of bond
    /* 
    si non trouvé, on fait la même recherche que dans verifier_zone_complete_rec
    */
    if ((x == 0 && direction1 == 'N') || (x == tlplateau-1 && direction1 == 'S') || 
        (y == 0 && direction1 == 'O') || (y == tcplateau-1 && direction1 == 'E')) { return 0; }

    //terminaison qd voisin nul
    if(case_existe_coordonnees(x-1, y)&&(direction1 == 'N' && plateau[x-1][y].S == '\0')){return 0;}
    if(case_existe_coordonnees(x, y+1)&&(direction1 == 'E' && plateau[x][y+1].O == '\0')){return 0;}
    if(case_existe_coordonnees(x+1, y)&&(direction1 == 'S' && plateau[x+1][y].N == '\0')){return 0;}
    if(case_existe_coordonnees(x, y-1)&&(direction1 == 'O' && plateau[x][y-1].E == '\0')){return 0;}

    // verification des voisins directs d'une direction d'une tuile
    if (direction1 == 'C' && dv[x][y][4] == '\0') {   // dv[x][y][4] == '\0' => la direction de cette tuile n'a pas deja ete visitee
        dv[x][y][4] = 'C';   // ajout de cette direction dans la liste des directions deja visitees

        if (continu(t.C,t.N)) { res1 = meme_zone_rec(t, 'N',direction2,adresse_tuile); }   // une ville peut aussi etre nommee blason
        if (continu(t.C,t.E)) { res2 = meme_zone_rec(t, 'E',direction2,adresse_tuile); }
        if (continu(t.C,t.S)) { res3 = meme_zone_rec(t, 'S',direction2,adresse_tuile); }
        if (continu(t.C,t.O)) { res4 = meme_zone_rec(t, 'O',direction2,adresse_tuile); }

    } else if (direction1 == 'N' && dv[x][y][0] == '\0') {
        dv[x][y][0] = 'N';
        if (continu(t.N,t.C)) {
            res1 = meme_zone_rec(t, 'C',direction2,adresse_tuile); }
        if (case_existe_coordonnees(x-1, y) == 1) {     // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            Tuile casenord= plateau[x-1][y];
            if (continu(t.N,casenord.S)) {
                res2 = meme_zone_rec(casenord, 'S',direction2,adresse_tuile);
            }
        }

    } else if (direction1 == 'E' && dv[x][y][1] == '\0') {
        dv[x][y][1] = 'E';
        if (continu(t.E,t.C)) {
            res1 = meme_zone_rec(t, 'C',direction2,adresse_tuile); }
        if (case_existe_coordonnees(x, y+1) == 1) {
            Tuile caseest= plateau[x][y+1]; 
            if (continu(t.E,caseest.O)) {
                res2 = meme_zone_rec(caseest, 'O',direction2,adresse_tuile);
            }
        }

    } else if (direction1 == 'S' && dv[x][y][2] == '\0') {
        dv[x][y][2] = 'S';
        if (continu(t.S,t.C)) { 
            res1 = meme_zone_rec(t, 'C',direction2,adresse_tuile); }
        if (case_existe_coordonnees(x+1, y) == 1) {
            Tuile casesud= plateau[x+1][y];
            if (continu(t.S,casesud.N)) {
                res2 = meme_zone_rec(casesud, 'N',direction2,adresse_tuile);
            }
        }
    } else if (direction1 == 'O' && dv[x][y][3] == '\0') {
        dv[x][y][3] = 'O';
        if (continu(t.O,t.C)) { 
            res1 = meme_zone_rec(t, 'C',direction2,adresse_tuile); }
        if (case_existe_coordonnees(x, y-1) == 1) {
            Tuile caseouest= plateau[x][y-1];
            if (continu(t.O,caseouest.E)) {
                res2 = meme_zone_rec(caseouest, 'O',direction2,adresse_tuile);
            }
        }
    }

        
    if ((res1 == 1) || (res2 == 1) || (res3 == 1) || (res4 == 1)) { return 1; }     //un des voisins a trouvé adresse_tuile.direction2

    return 0;     //on a pas trouvé adresse_tuile.direction2
}


//renvoie un tab[5] où chaque case est soit 0 soit le char d'une zone complète unique
char* verifier_zones_tuile(Tuile t) {
    char *tab = (char*)malloc(5 * sizeof(char));    // tableau des emplacements des zones completes

    for (int i = 0; i < 5; i++) {
        tab[i] = '\0';  // initialisation de la case du tableau finale
    }
    // verifie si la direction appartient a une zone complete, si oui on l'ajoute aux zones complètes
    if (verifier_zone_complete(t, 'N')) {tab[0] = 'N'; }
    if (verifier_zone_complete(t, 'E')) {tab[1] = 'E'; } 
    if (verifier_zone_complete(t, 'S')) {tab[2] = 'S'; } 
    if (verifier_zone_complete(t, 'O')) {tab[3] = 'O'; } 
    if (verifier_zone_complete(t, 'C')) {tab[4] = 'C'; } 

    //chercher tt les directions qui font partie d'une même zone sauf la première, pour ne pas compter 2* la mm zone
    //on compare toutes les directions [i,5[ avec toutes les directions [i+1,5[
    for(int i=0;i<5;i++){
        if(tab[i]!='\0'){
            char directioni=*obtenir_direction(&t,tab[i]);
            for(int j=i+1;j<5;j++){ //parcours toute direction après i
                if(tab[j]!='\0'){
                    char directionj=*obtenir_direction(&t,tab[j]);
                    int identique=meme_zone(t,directioni,directionj);
                    if(identique){
                        tab[j]='\0'; //si t.tab[i] est connecté à t.tab[j] alors on supprime tab[j]
                    }
                }
            }
        }
    }

    return tab;
}




void ajouter_meeple(Tuile *t, char direction, char couleur) {
    (*t).meeple.emplacement = direction;
    (*t).meeple.couleur = couleur;
    // retirer un meeple dans la reserve du joueur dont c'est le tour
    if (joueur_1.couleur == couleur) { joueur_1.reserve -= 1; }
    else { joueur_2.reserve -= 1; }
}




void retirer_meeple(Tuile *t) {
    (*t).meeple.emplacement = '\0';    // retirer le meeple de la tuile
    char c = (*t).meeple.couleur;      // recuperer la couleur du meeple
    (*t).meeple.couleur = '\0';    // retirer le meeple de la tuile
    // remise du meeple dans la reserve du joueur correspondant
    if (joueur_1.couleur == c) { joueur_1.reserve += 1; }   // la couleur du meeple qui etait sur la tuile est celle du joueur_1
    else { joueur_2.reserve += 1; }   // la couleur du meeple qui etait sur la tuile est celle du joueur_2
}




// retourne le nombre de points gagnes pour une zone complete
int zone_points(Tuile t, char direction) {
    meme_fonction = 0;
    int res = zone_points_rec(t, direction);
    meme_fonction = 1;
    return res;
}




int zone_points_rec(Tuile t, char direction) {
    int res = 0, res1 = 0, res2 = 0, res3 = 0, res4 = 0;     // resultat des appels recursifs de la fonction
    int res_abbaye = 8;     // on ajoutera +1 si il y a bien les 8 tuiles autour
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    
    // si on est toujours dans la meme fonction (cas recurrence) alors on ne doit pas initialiser "dv"
    if (meme_fonction == 0) { 
        initialiser_dv(); meme_fonction = 1; 
    }


    // terminaison quand out of bond
    /* 
        les tuiles qui sont au bord du plateau auront forcement un voisin inexistant puisque la tuile tel que x et y n'appartiennent pas à l'intervalle
        [0, tlplateau/tcplateau] est inexistante.
        donc 1 ou 2 directions d'une tuile au bord sont sur les bords du plateau et ont donc un voisin inexistant. 
    */
    if ((x == 0 && direction == 'N') || (x == tlplateau-1 && direction == 'S') || 
        (y == 0 && direction == 'O') || (y == tcplateau-1 && direction == 'E')) {
            return 0; 
        }

    //terminaison qd voisin nul
    if ((direction == 'N' && plateau[x-1][y].S == '\0') ||
        (direction == 'E' && plateau[x][y+1].O == '\0') ||
        (direction == 'S' && plateau[x+1][y].N == '\0') ||
        (direction == 'O' && plateau[x][y-1].E == '\0')) {
        return 0;
    }


    //cas spécial d'une abbaye:
    if (direction == 'C' && t.C == 'A') {
        int dir[3]={-1,0,1};
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if (case_existe_coordonnees(x + dir[i], y + dir[j]) == 1) {
                    if(plateau[x+dir[i]][y+dir[j]].existe==false) {
                        res_abbaye -= 1;
                    }
                } else {
                    res_abbaye -= 1;
                }
            }
        }
        meme_fonction = 0;      // puisque il n'y a pas de recurrence dans cette verification
        return res_abbaye + 1;  // tuile centrale + les tuiles autour
    }

    //cas spécial d'un pré (les prés ne se complètent pas)
    if((direction=='N' && t.N=='P') ||
       (direction=='E' && t.E=='P') ||
       (direction=='S' && t.S=='P') ||
       (direction=='O' && t.O=='P') ||
       (direction=='C' && t.C=='P')
    ){
        return 0;
    }


    //cas des villes, routes, villages
    // comptage des points
    if (direction == 'C' && dv[x][y][4] == '\0') {

        dv[x][y][4] = 'C';

        // on ajoute le nombre de points que rapporte la tuile actuelle
        if (t.C == 'R') { res = 1; }
        else if (t.C == 'V') { res = 2; }
        else if (t.C == 'B') { res = 2; }
        else { res = 0; }

        if (t.C == t.N || (t.C == 'V' && t.N == 'B') || (t.C == 'B' && t.N == 'V')) { res1 = zone_points_rec(t, 'N'); }   // une ville peut aussi etre nommee blason
        if (t.C == t.E || (t.C == 'V' && t.E == 'B') || (t.C == 'B' && t.E == 'V')) { res2 = zone_points_rec(t, 'E'); }
        if (t.C == t.S || (t.C == 'V' && t.S == 'B') || (t.C == 'B' && t.S == 'V')) { res3 = zone_points_rec(t, 'S'); }
        if (t.C == t.O || (t.C == 'V' && t.O == 'B') || (t.C == 'B' && t.O == 'V')) { res4 = zone_points_rec(t, 'O'); }

    } else if (direction == 'N' && dv[x][y][0] == '\0') {

        dv[x][y][0] = 'N';

        // on ajoute le nombre de points que rapporte la tuile actuelle
        if (t.N == 'R') { res = 1; }
        else if (t.N == 'V') { res = 2; }
        else if (t.N == 'B') { res = 2; }
        else { res = 0; }

        if (t.N == t.C || (t.N == 'V' && t.C == 'B') || (t.N == 'B' && t.C == 'V')) { res1 = zone_points_rec(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x-1, y) == 1) {     // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.N == plateau[x-1][y].S) || (t.N == 'V' && plateau[x-1][y].S == 'B') || (t.N == 'B' && plateau[x-1][y].S == 'V')) {
                res2 = zone_points_rec(plateau[x-1][y], 'S');
            }
        }

    } else if (direction == 'E' && dv[x][y][1] == '\0') {

        dv[x][y][1] = 'E';

        // on ajoute le nombre de points que rapporte la tuile actuelle
        if (t.E == 'R') { res = 1; }
        else if (t.E == 'V') { res = 2; }
        else if (t.E == 'B') { res = 2; }
        else { res = 0; }

        if (t.E == t.C || (t.E == 'V' && t.C == 'B') || (t.E == 'B' && t.C == 'V')) { res1 = zone_points_rec(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x, y+1) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.E == plateau[x][y+1].O) || (t.E == 'V' && plateau[x][y+1].O == 'B') || (t.E == 'B' && plateau[x][y+1].O == 'V')) {
                res2 = zone_points_rec(plateau[x][y+1], 'O');
            }
        }

    } else if (direction == 'S' && dv[x][y][2] == '\0') {

        dv[x][y][2] = 'S';

        // on ajoute le nombre de points que rapporte la tuile actuelle
        if (t.S == 'R') { res = 1; }
        else if (t.S == 'V') { res = 2; }
        else if (t.S == 'B') { res = 2; }
        else { res = 0; }

        if (t.S == t.C || (t.S == 'V' && t.C == 'B') || (t.S == 'B' && t.C == 'V')) { res1 = zone_points_rec(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x+1, y) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.S == plateau[x+1][y].N) || (t.S == 'V' && plateau[x+1][y].N == 'B') || (t.S == 'B' && plateau[x+1][y].N == 'V')) {
                res2 = zone_points_rec(plateau[x+1][y], 'N');
            }
        }

    } else if (direction == 'O' && dv[x][y][3] == '\0') {
        
        dv[x][y][3] = 'O';

        // on ajoute le nombre de points que rapporte la tuile actuelle
        if (t.O == 'R') { res = 1; }
        else if (t.O == 'V') { res = 2; }
        else if (t.O == 'B') { res = 2; }
        else { res = 0; }

        if (t.O == t.C || (t.O == 'V' && t.C == 'B') || (t.O == 'B' && t.C == 'V')) { res1 = zone_points_rec(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x, y-1) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.O == plateau[x][y-1].E) || (t.O == 'V' && plateau[x][y-1].E == 'B') || (t.O == 'B' && plateau[x][y-1].E == 'V')) {
                res2 = zone_points_rec(plateau[x][y-1], 'E');
            }
        }

    }

    return res1 + res2 + res3 + res4 + res;   // retourne le resultat final
}




void evaluer_zone() {
    // recuperer les zones de la tuile qui vient d'etre placee qui appartiennent a une zone complete => verifier_zones_tuile(Tuile t)
    // comptage des points
        // => int zone_points(Tuile t, char direction) : retourne le nombre de points gagnes pour une zone complete
    // attribution des points selon le nombre de meeples dans une zone
        // => nombre_meeples(Tuile t, char direction) : retourne un tableau [nombre de meeples du J1, nombre de meeples du J2]
    // remise des meeples dans leurs reserve resp.
        // => utilisation d'un tableau globale des coordonnees des tuiles avec des meeples : int **tuiles_avec_meeples, taille tlplateau x tcplateau
        // 1 pour "il y a un meeple sur cette tuile", 0 sinon
        // => parcours de ce tableau, si tuiles_avec_meeples[i][j] == 1 alors retirer_meeple(&plateau[i][j])
}