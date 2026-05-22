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
char ***dv=NULL;     // tableau de même taille que plateau, pour noter les directions déjà visitées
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

//initialise joueur_actif si null sinon change le joueur 
void changer_joueur_actif(){
    if(joueur_actif!=&joueur_1&&joueur_actif!=&joueur_2){ //initialiser
        joueur_actif=&joueur_1;
    }
    else if(joueur_actif==&joueur_2){
        joueur_actif=&joueur_1;
    }
    else if(joueur_actif==&joueur_1){
        joueur_actif=&joueur_2;
    }
}

//renvoie 1 si tuile existe, sinon 0
int tuile_existe(Tuile t) {
    if (t.existe == false) { return 0; }
    return 1;
}




//renvoie 1 si existe, sinon 0
// verifie si une case existe sur le plateau en connaissant ses coordonnees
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

//ajoute une tuile au plateau
void ajouter_tuile_plateau(Tuile t, int x, int y){
    plateau[x][y] = t; // ajouter au plateau
    plateau[x][y].i=x;
    plateau[x][y].j=y;
    plateau[x][y].existe = true;
}

//retire une tuile de la pioche
void retirer_tuile_pioche(int i){
    pioche[i].N = '\0';
    pioche[i].E = '\0';
    pioche[i].S = '\0';
    pioche[i].O = '\0';
    pioche[i].C = '\0'; // retirer de la pioche
    pioche[i].i = i;
    pioche[i].j = -1;
    pioche[i].existe = true; // techniquement ça suffit mais on est prudents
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
    initialiser_dv();
    int res=verifier_meeple_rec(t,direction);
    liberer_dv();
    return res;
}

int verifier_meeple_rec(Tuile t, char direction){
    int res1 = -1, res2 = -1, res3 = -1, res4 = -1;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;
    if(!case_existe_coordonnees(x,y)){ return 0;}
    //cas d'une abbaye, techniquement meme pas besoin de verifier
    if(direction=='C' && t.C=='A') {return 0;}

    // terminaison
    if (t.meeple.emplacement == direction) { return 1; }    // s'il y a un meeple, retourner 1

    // verification des voisins directs d'une direction d'une tuile
    // dv[x][y][_] == '\0' => la direction de cette tuile n'a pas deja ete visitee
    // N=0 E=1 S=2 O=3 C=4
    if (direction == 'C' && dv[x][y][4] == '\0') {  //emplacement à vérifier au CENTRE et non visité   

        dv[x][y][4] = 'C';   // ajout de cette direction dans la liste des directions deja visitees

        if (continu(t.C,t.N)) { res1 = verifier_meeple_rec(t, 'N'); }
        if (continu(t.C,t.E)) { res2 = verifier_meeple_rec(t, 'E'); }
        if (continu(t.C,t.S)) { res3 = verifier_meeple_rec(t, 'S'); }
        if (continu(t.C,t.O)) { res4 = verifier_meeple_rec(t, 'O'); }

    } else if (direction == 'N' && dv[x][y][0] == '\0') {//direction non visitée
        dv[x][y][0] = 'N';//ajout à la liste des directions visitées
        if (continu(t.N,t.C)) {//Centre=direction
            res1 = verifier_meeple_rec(t, 'C'); }
        if(case_existe_coordonnees(x-1,y)){
            Tuile casenord= plateau[x-1][y];
            if (continu(t.N,casenord.S)) {//direction = direction inverse de la case voisine
                res2 = verifier_meeple_rec(casenord, 'S');
            }
        }

    } else if (direction == 'E' && dv[x][y][1] == '\0') {
        dv[x][y][1] = 'E';
        if (continu(t.E,t.C)) {
            res1 = verifier_meeple_rec(t, 'C'); }
        if(case_existe_coordonnees(x,y+1)){
            Tuile caseest= plateau[x][y+1]; 
            if (continu(t.E,caseest.O)) {
                res2 = verifier_meeple_rec(caseest, 'O');
            }
        }

    } else if (direction == 'S' && dv[x][y][2] == '\0') {
        dv[x][y][2] = 'S';
        if (continu(t.S,t.C)) { 
            res1 = verifier_meeple_rec(t, 'C'); }
        if(case_existe_coordonnees(x+1,y)){
            Tuile casesud= plateau[x+1][y];
            if (continu(t.S,casesud.N)) {
                res2 = verifier_meeple_rec(casesud, 'N');
            }
    }
        
    } else if (direction == 'O' && dv[x][y][3] == '\0') {
        dv[x][y][3] = 'O';
        if (continu(t.O,t.C)) { 
            res1 = verifier_meeple_rec(t, 'C'); }
        if(case_existe_coordonnees(x,y-1)){
            Tuile caseouest= plateau[x][y-1];
            if (continu(t.O,caseouest.E)) {
                res2 = verifier_meeple_rec(caseouest, 'E');
            }
        }
    }

    if (res1 == 1 || res2 == 1 || res3 == 1 || res4 == 1) { return 1; }     // un meeple a ete trouve lors d'une verification
    else { return 0; }  // aucun meeple n'a ete trouvee lors d'une verification
}




//renvoie 1 si la zone est complète, 0 sinon, (renvoie automatiquement 0 pour pré et village)
int verifier_zone_complete(Tuile t, char direction) {
    initialiser_dv();
    int res = verifier_zone_complete_rec(t,direction);
    liberer_dv();
    return res;
}
int verifier_zone_complete_rec(Tuile t, char direction) {
    int res1 = -1, res2 = -1, res3 = -1, res4 = -1;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    //cas spécial d'une abbaye:
    if(direction=='C' && t.C=='A'){
        //s'il manque une case l'abbaye n'est pas complete
        if(!((case_existe_coordonnees(x-1, y) == 1) && (case_existe_coordonnees(x, y+1) == 1) &&
        (case_existe_coordonnees(x+1, y) == 1) && (case_existe_coordonnees(x, y-1) == 1))){return 0;}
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
        
    //cas spécial d'un pré (les prés ne se complètent pas) ou d'un village
    if(*obtenir_direction(&t,direction)=='P' || *obtenir_direction(&t,direction)=='v'){
        return 0;
    }

    //cas des villes, routes

    // terminaison quand out of bond, on peut ainsi affirmer pour toutes les conditions suivantes que la tuile directement collée existe du moment que l'on vérifie la direction d'abord
    /* 
        les tuiles qui sont au bord du plateau auront forcement un voisin inexistant puisque la tuile tel que x et y n'appartiennent pas à l'intervalle
        [0, tlplateau/tcplateau] est inexistante.
        donc 1 ou 2 directions d'une tuile au bord sont sur les bords du plateau et ont donc un voisin inexistant. 
    */
    if ((x == 0 && direction == 'N') || (x == tlplateau-1 && direction == 'S') || 
        (y == 0 && direction == 'O') || (y == tcplateau-1 && direction == 'E')) { return 0; }

    //terminaison qd voisin nul 
    if(direction == 'N' && plateau[x-1][y].S == '\0'){return 0;}
    if(direction == 'E' && plateau[x][y+1].O == '\0'){return 0;}
    if(direction == 'S' && plateau[x+1][y].N == '\0'){return 0;}
    if(direction == 'O' && plateau[x][y-1].E == '\0'){return 0;}

    // verification des voisins directs d'une direction d'une tuile
    if (direction == 'C' && dv[x][y][4] == '\0') {   // dv[x][y][4] == '\0' => la direction de cette tuile n'a pas deja ete visitee
        dv[x][y][4] = 'C';   // ajout de cette direction dans la liste des directions deja visitees

        if (continu(t.C,t.N)) { res1 = verifier_zone_complete_rec(t, 'N'); }
        if (continu(t.C,t.E)) { res2 = verifier_zone_complete_rec(t, 'E'); }
        if (continu(t.C,t.S)) { res3 = verifier_zone_complete_rec(t, 'S'); }
        if (continu(t.C,t.O)) { res4 = verifier_zone_complete_rec(t, 'O'); }

    } else if (direction == 'N' && dv[x][y][0] == '\0') {
        dv[x][y][0] = 'N';
        if (continu(t.N,t.C)) {
            res1 = verifier_zone_complete_rec(t, 'C'); }
        Tuile casenord= plateau[x-1][y];
        if (continu(t.N,casenord.S)) {
            res2 = verifier_zone_complete_rec(casenord, 'S');
        }

    } else if (direction == 'E' && dv[x][y][1] == '\0') {
        dv[x][y][1] = 'E';
        if (continu(t.E,t.C)) {
            res1 = verifier_zone_complete_rec(t, 'C'); }
        Tuile caseest= plateau[x][y+1]; 
        if (continu(t.E,caseest.O)) {
            res2 = verifier_zone_complete_rec(caseest, 'O');
        }

    } else if (direction == 'S' && dv[x][y][2] == '\0') {
        dv[x][y][2] = 'S';
        if (continu(t.S,t.C)) { 
            res1 = verifier_zone_complete_rec(t, 'C'); }
        Tuile casesud= plateau[x+1][y];
        if (continu(t.S,casesud.N)) {
            res2 = verifier_zone_complete_rec(casesud, 'N');
        }
        
    } else if (direction == 'O' && dv[x][y][3] == '\0') {
        dv[x][y][3] = 'O';
        if (continu(t.O,t.C)) { 
            res1 = verifier_zone_complete_rec(t, 'C'); }
        Tuile caseouest= plateau[x][y-1];
        if (continu(t.O,caseouest.E)) {
            res2 = verifier_zone_complete_rec(caseouest, 'E');
        }
        
    }

    if ((res1 == 0) || (res2 == 0) || (res3 == 0) || (res4 == 0)) { return 0; }     // si l'une des directions a un voisin nul alors la zone est incomplete
    else { return 1; }
}

//renvoie 1 si direction1 et direction2 dont partie de la même zone, 0 sinon
int meme_zone(Tuile t, char direction1,char direction2) {
    initialiser_dv();
    if(continu(direction1,direction2)) return 0; //si ils ne font pas partie du même type de paysage, on arrête immédiatement
    Tuile* adresse_tuile=&plateau[t.i][t.j];
    int res = meme_zone_rec(t,direction1,direction2,adresse_tuile);
    liberer_dv();
    return res;
}
int meme_zone_rec(Tuile t, char direction1,char direction2,Tuile* adresse_tuile) {
    int res1 = -1, res2 = -1, res3 = -1, res4 = -1;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    //abbaye, 
    if(*obtenir_direction(&t,direction1)=='A'||*obtenir_direction(adresse_tuile,direction2)=='A'){return 0;}
    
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
                res2 = meme_zone_rec(caseouest, 'E',direction2,adresse_tuile);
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
    (joueur_1.couleur == couleur) ? (joueur_1.reserve -= 1) : (joueur_2.reserve -= 1);
}




void retirer_meeple(Tuile *t) {
    (*t).meeple.emplacement = '\0';    // retirer le meeple de la tuile
    char c = (*t).meeple.couleur;      // recuperer la couleur du meeple
    (*t).meeple.couleur = '\0';    // retirer le meeple de la tuile
    // remise du meeple dans la reserve du joueur correspondant
    (joueur_1.couleur == c) ? (joueur_1.reserve += 1) : (joueur_2.reserve += 1);
}




// retourne le nombre de points gagnes pour une zone complete
/*
Rappel:
- route : 1pt/tuile
- ville :
    - si complète : 2pt/tuile +2pts si blason
    - si incomplète : 1pt/tuile +1pt si blason
- abbaye : 1pt pour la tuile centrale+ 1 par voisin (donc +1 pour chacune des 9 tuiles comptées présente)
- pré : 3pts par ville traitée complète autour, non traité dans cette fonction
- village : niet
*/
int zone_points(Tuile t, char direction) {
    //zone_points_rec appelle verifier_zone_complete qui apelle dv, donc on doit créer un autre dv
    char ***dv_dif = (char***)malloc(tlplateau * sizeof(char**));      // ligne
    for (int i = 0; i < tlplateau; i++) {
        dv_dif[i] = (char**)malloc(tcplateau * sizeof(char*));  // colonne
        for (int j = 0; j < tcplateau; j++) {
            dv_dif[i][j] = (char*)malloc(5 * sizeof(char));    // tableau de 5 caracteres
            for (int k = 0; k < 5; k++) {
                dv_dif[i][j][k] = '\0';
            }
        }
    }
    int res=zone_points_rec(t,direction,dv_dif);
    for (int j = 0; j < tlplateau; j++) {
        for (int k = 0; k < tcplateau; k++) {
            free(dv_dif[j][k]);
        }
        free(dv_dif[j]);
    }
    free(dv_dif);
    dv_dif = NULL;
    return res;
}



//gain des points

int zone_points_rec(Tuile t, char direction,char*** dv_dif) {
    int res = 0;//points de la case
    int res1 = 0, res2 = 0, res3 = 0, res4 = 0;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    //cas spécial d'une abbaye:
    if (direction == 'C' && t.C == 'A') {
        int res_abbaye = 0;     // on ajoutera +1 par tuile
        int dir[3]={-1,0,1};
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if (case_existe_coordonnees(x + dir[i], y + dir[j])) {
                    if(plateau[x+dir[i]][y+dir[j]].existe==true) {
                        res_abbaye += 1;
                    }
                }
            }
        }
        return res_abbaye;  // tuile centrale + les tuiles autour
    }

    //cas d'un pré ou d'un village (les prés se complètent à part)
    if(*obtenir_direction(&t,direction)=='P' || *obtenir_direction(&t,direction)=='v'){
        return 0;
    }

    // on ajoute le nombre de points que rapporte la tuile actuelle
    //il ne reste que les routes et villes
    if(dv_dif[x][y][0] == '\0'&&
        dv_dif[x][y][1] == '\0'&&
        dv_dif[x][y][2] == '\0'&&
        dv_dif[x][y][3] == '\0'&&
        dv_dif[x][y][4] == '\0'){ //si tuile non visité
        if (*obtenir_direction(&t,direction) == 'R') { res = 1; }
        else{
            //c'est forcément une ville
            res=1;
            if (*obtenir_direction(&t,direction)== 'B') res++;
            if(verifier_zone_complete(t,direction)) res*=2; //quand la zone est complete on double les points
        }
    }

    //cas des villes, routes
    // comptage des points
    if (direction == 'C' && dv_dif[x][y][4] == '\0') {

        dv_dif[x][y][4] = 'C';
        
        if (continu(t.C,t.N)) { res1 = zone_points_rec(t, 'N',dv_dif); }
        if (continu(t.C,t.E)) { res2 = zone_points_rec(t, 'E',dv_dif); }
        if (continu(t.C,t.S)) { res3 = zone_points_rec(t, 'S',dv_dif); }
        if (continu(t.C,t.O)) { res4 = zone_points_rec(t, 'O',dv_dif); }

    } else if (direction == 'N' && dv_dif[x][y][0] == '\0') {
        dv_dif[x][y][0] = 'N';//ajout à la liste des directions visitées
        if (continu(t.N,t.C)) {//Centre=direction
            res1 = zone_points_rec(t, 'C',dv_dif); }
        if(case_existe_coordonnees(x-1,y)){//on vérfie que la case existe vu que ça n'a pas été vérifié avant
            Tuile casenord= plateau[x-1][y];
            if (continu(t.N,casenord.S)) {//direction = direction inverse de la case voisine
                res2 = zone_points_rec(casenord, 'S',dv_dif);
            }
        }

    } else if (direction == 'E' && dv_dif[x][y][1] == '\0') {
        dv_dif[x][y][1] = 'E';
        if (continu(t.E,t.C)) {
            res1 = zone_points_rec(t, 'C',dv_dif); }
        if(case_existe_coordonnees(x,y+1)){
            Tuile caseest= plateau[x][y+1]; 
            if (continu(t.E,caseest.O)) {
                res2 = zone_points_rec(caseest, 'O',dv_dif);
            }
        }

    } else if (direction == 'S' && dv_dif[x][y][2] == '\0') {
        dv_dif[x][y][2] = 'S';
        if (continu(t.S,t.C)) { 
            res1 = zone_points_rec(t, 'C',dv_dif); }
        if(case_existe_coordonnees(x+1,y)){
            Tuile casesud= plateau[x+1][y];
            if (continu(t.S,casesud.N)) {
                res2 = zone_points_rec(casesud, 'N',dv_dif);
            }
        }

    } else if (direction == 'O' && dv_dif[x][y][3] == '\0') {
        dv_dif[x][y][3] = 'O';
        if (continu(t.O,t.C)) { 
            res1 = zone_points_rec(t, 'C',dv_dif); }
        if(case_existe_coordonnees(x,y-1)){
            Tuile caseouest= plateau[x][y-1];
            if (continu(t.O,caseouest.E)) {
                res2 = zone_points_rec(caseouest, 'E',dv_dif);
            }
        }

    }

    return res +(res1 + res2 + res3 + res4);   // retourne le resultat final
}




// retourne un tableau contenant le nombre de meeples appartenant a chaque joueur dans une zone
int* compter_meeples_zone(Tuile t, char direction) {
    int *tab = (int*)malloc(2 * sizeof(int));
    tab[0] = 0, tab[1] = 0;
    initialiser_dv();
    compter_meeples_zone_rec(t, direction, &tab);
    liberer_dv();
    return tab;
}




// comptage des meeples dans une zone, en profite pour retirer les meeples au passage
int compter_meeples_zone_rec(Tuile t, char direction, int **nb) {

    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    //si case n'existe pas
    if(!case_existe_coordonnees(x,y)){ return 0;}

    // il y a un meeple sur cette zone de la tuile
    if (t.meeple.emplacement == direction) {
        // verifier la couleur
        if (t.meeple.couleur == joueur_1.couleur) {
            (*nb)[0]++;
        } else {
            (*nb)[1]++;
        }
        retirer_meeple(&t);
    }

    //cas des villes, routes, prés, abbayes (même si une abbaye ne fera jamais de récursion)

    // terminaison quand out of bond
    /* 
        les tuiles qui sont au bord du plateau auront forcement un voisin inexistant puisque la tuile tel que x et y n'appartiennent pas à l'intervalle
        [0, tlplateau/tcplateau] est inexistante.
        donc 1 ou 2 directions d'une tuile au bord sont sur les bords du plateau et ont donc un voisin inexistant. 
    */

    // parcours de la zone
    if (direction == 'C' && dv[x][y][4] == '\0') {   // dv[x][y][4] == '\0' => la direction de cette tuile n'a pas deja ete visitee
        dv[x][y][4] = 'C';   // ajout de cette direction dans la liste des directions deja visitees

        if (continu(t.C,t.N)) { compter_meeples_zone_rec(t, 'N',nb); }   // une ville peut aussi etre nommee blason
        if (continu(t.C,t.E)) { compter_meeples_zone_rec(t, 'E',nb); }
        if (continu(t.C,t.S)) { compter_meeples_zone_rec(t, 'S',nb); }
        if (continu(t.C,t.O)) { compter_meeples_zone_rec(t, 'O',nb); }

    } else if (direction == 'N' && dv[x][y][0] == '\0') {
        dv[x][y][0] = 'N';
        if (continu(t.N,t.C)) {
             compter_meeples_zone_rec(t, 'C',nb); }
        if (case_existe_coordonnees(x-1, y) == 1) {     // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            Tuile casenord= plateau[x-1][y];
            if (continu(t.N,casenord.S)) {
                compter_meeples_zone_rec(casenord, 'S',nb);
            }
        }

    } else if (direction == 'E' && dv[x][y][1] == '\0') {
        dv[x][y][1] = 'E';
        if (continu(t.E,t.C)) {
             compter_meeples_zone_rec(t, 'C',nb); }
        if (case_existe_coordonnees(x, y+1) == 1) {
            Tuile caseest= plateau[x][y+1]; 
            if (continu(t.E,caseest.O)) {
                compter_meeples_zone_rec(caseest, 'O',nb);
            }
        }

    } else if (direction == 'S' && dv[x][y][2] == '\0') {
        dv[x][y][2] = 'S';
        if (continu(t.S,t.C)) { 
            compter_meeples_zone_rec(t, 'C',nb); }
        if (case_existe_coordonnees(x+1, y) == 1) {
            Tuile casesud= plateau[x+1][y];
            if (continu(t.S,casesud.N)) {
            compter_meeples_zone_rec(casesud, 'N',nb);
            }
        }
    } else if (direction == 'O' && dv[x][y][3] == '\0') {
        dv[x][y][3] = 'O';
        if (continu(t.O,t.C)) { 
            compter_meeples_zone_rec(t, 'C',nb); }
        if (case_existe_coordonnees(x, y-1) == 1) {
            Tuile caseouest= plateau[x][y-1];
            if (continu(t.O,caseouest.E)) {
                compter_meeples_zone_rec(caseouest, 'E',nb);
            }
        }
    }


    return 0;//fin de la recherche
}

char*** dv_final;
void initialiser_dv_final(){
    char ***dv_final = (char***)malloc(tlplateau * sizeof(char**));      // ligne
    for (int i = 0; i < tlplateau; i++) {
        dv_final[i] = (char**)malloc(tcplateau * sizeof(char*));  // colonne
        for (int j = 0; j < tcplateau; j++) {
            dv_final[i][j] = (char*)malloc(5 * sizeof(char));    // tableau de 5 caracteres
            for (int k = 0; k < 5; k++) {
                dv_final[i][j][k] = '\0';
            }
        }
    }
}

void liberer_dv_final(){
    for (int j = 0; j < tlplateau; j++) {
        for (int k = 0; k < tcplateau; k++) {
            free(dv_final[j][k]);
        }
        free(dv_final[j]);
    }
    free(dv_final);
    dv_final = NULL;
}
    


// ajoute une direction dans dv
void ajouter_direction_dv(char*** dv_tab, int x, int y, char direction){
    switch(direction){
        case 'N': dv_tab[x][y][0] = 'N'; break;
        case 'E': dv_tab[x][y][1] = 'E'; break;
        case 'S': dv_tab[x][y][2] = 'S'; break;
        case 'O': dv_tab[x][y][3] = 'O'; break;
        case 'C': dv_tab[x][y][4] = 'C'; break;
    }
}

// vérifie si une direction est déjà visitée
int direction_deja_visitee(char*** dv_tab, int x, int y, char direction){
    switch(direction){
        case 'N': return dv_tab[x][y][0] != '\0';
        case 'E': return dv_tab[x][y][1] != '\0';
        case 'S': return dv_tab[x][y][2] != '\0';
        case 'O': return dv_tab[x][y][3] != '\0';
        case 'C': return dv_tab[x][y][4] != '\0';
    }
    return 0;
}

//marche très probablement pas
// fonction récursive générique
void ajouter_zone_rec(Tuile t, char direction, char*** dv_tab){

    int x = t.i;
    int y = t.j;

    // déjà visitée
    if(direction_deja_visitee(dv_tab, x, y, direction)){
        return;
    }

    // ajouter la direction
    ajouter_direction_dv(dv_tab, x, y, direction);

    // continuer vers le centre
    if(direction != 'C' && continu(*obtenir_direction(&t,direction), t.C)){
        ajouter_zone_rec(t, 'C', dv_tab);
    }

    // continuer depuis le centre
    if(direction == 'C'){

        if(continu(t.C, t.N)){
            ajouter_zone_rec(t, 'N', dv_tab);
        }
        if(continu(t.C, t.E)){
            ajouter_zone_rec(t, 'E', dv_tab);
        }
        if(continu(t.C, t.S)){
            ajouter_zone_rec(t, 'S', dv_tab);
        }
        if(continu(t.C, t.O)){
            ajouter_zone_rec(t, 'O', dv_tab);
        }

        return;
    }

    // voisins
    if(direction == 'N'){
        if(x > 0){
            Tuile voisin = plateau[x-1][y];

            if(voisin.existe && continu(t.N, voisin.S)){
                ajouter_zone_rec(voisin, 'S', dv_tab);
            }
        }
    }

    else if(direction == 'E'){
        if(y < tcplateau-1){
            Tuile voisin = plateau[x][y+1];

            if(voisin.existe && continu(t.E, voisin.O)){
                ajouter_zone_rec(voisin, 'O', dv_tab);
            }
        }
    }

    else if(direction == 'S'){
        if(x < tlplateau-1){
            Tuile voisin = plateau[x+1][y];

            if(voisin.existe && continu(t.S, voisin.N)){
                ajouter_zone_rec(voisin, 'N', dv_tab);
            }
        }
    }
    else if(direction == 'O'){
        if(y > 0){
            Tuile voisin = plateau[x][y-1];
            if(voisin.existe && continu(t.O, voisin.E)){
                ajouter_zone_rec(voisin, 'E', dv_tab);
            }
        }
    }
}

void enlever_zone_incomplete(Tuile t, char direction){
    ajouter_zone_rec(t, direction, dv_final);
}
