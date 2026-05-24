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
char ***dv=NULL,***dv_dif=NULL,***dv_final=NULL;     // tableau de même taille que plateau, pour noter les directions déjà visitées




/* ------------------------------------ DV ------------------------------------ */
/* ---------------------------------------------------------------------------- */

//explication
/*
les dv (listes de Directions déjà Visitées) servent à noter où l'on est déjà passer dans une fonction récursive, afin de ne pas faire une recherche infinie. Elles sont toutes identiques en conception : un plateau de la même taille que plateau, mais au lieu de tuiles chaque "tuile" est un tableau de 5 int qui représentent chaqu'un une direction N(ord), E(st), S(ud), O(uest), C(entre). 

- dv est la plus basique, utilisée par exemple dans verifier_meeple
- dv_dif (différent) est quand on utilise une fonction qui en appelle une autre qui elle même utilise dv
- dv_final est utilisée lors de l'évaluation finale, pour noter toute zone incomplète où l'on est déjà passé. Elle est nécessaire car evaluation_finale appelle zone_points, qui elle même appelle dv_dif

Quand appelées elles sont initialisées, si elles sont Nulles on les alloue, et quand on a fini de les utiliser on les libère de la mémoire. Chacune a ses propres fonctions car une fonction liberer globale demanderai une modification de toutes les fonctions qui appellent un dv
*/

//allocation de la mémoire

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

void allouer_dv_dif() {
    dv_dif = (char***)malloc(tlplateau * sizeof(char**));      // ligne
    for (int i = 0; i < tlplateau; i++) {
        dv_dif[i] = (char**)malloc(tcplateau * sizeof(char*));  // colonne
        for (int j = 0; j < tcplateau; j++) {
            dv_dif[i][j] = (char*)malloc(5 * sizeof(char));    // tableau de 5 caracteres
            for (int k = 0; k < 5; k++) {
                dv_dif[i][j][k] = '\0';
            }
        }
    }
}

void allouer_dv_final() {
    dv_final = (char***)malloc(tlplateau * sizeof(char**));      // ligne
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

//initialisation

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

void initialiser_dv_dif(){
    // dv[tlplateau][tcplateau][5][1] = dv[ligne][colonne][nombre de chaine de caracteres][longueur des chaines de caracteres]

    if (dv_dif == NULL) { allouer_dv_dif(); }   // alloue dv si le tableau est nul
    else {
        for (int i = 0; i < tlplateau; i++) {
            for (int j = 0; j < tcplateau; j++) {
                for (int k = 0; k < 5; k++) {
                    if (dv_dif[i][j][k] != '\0') {      // reinitialise seulement les valeurs qui ont ete ecrite
                        dv_dif[i][j][k] = '\0';
                    }
                }
            }
        }
    }
}

void initialiser_dv_final(){
    // dv[tlplateau][tcplateau][5][1] = dv[ligne][colonne][nombre de chaine de caracteres][longueur des chaines de caracteres]

    if (dv_final == NULL) { allouer_dv_final(); }   // alloue dv si le tableau est nul
    else {
        for (int i = 0; i < tlplateau; i++) {
            for (int j = 0; j < tcplateau; j++) {
                for (int k = 0; k < 5; k++) {
                    if (dv_final[i][j][k] != '\0') {      // reinitialise seulement les valeurs qui ont ete ecrite
                        dv_final[i][j][k] = '\0';
                    }
                }
            }
        }
    }
}

//liberer la mémoire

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

void liberer_dv_dif() {
    for (int j = 0; j < tlplateau; j++) {
        for (int k = 0; k < tcplateau; k++) {
            free(dv_dif[j][k]);
        }
        free(dv_dif[j]);
    }
    free(dv_dif);
    dv_dif = NULL;
}

void liberer_dv_final() {
    for (int j = 0; j < tlplateau; j++) {
        for (int k = 0; k < tcplateau; k++) {
            free(dv_final[j][k]);
        }
        free(dv_final[j]);
    }
    free(dv_final);
    dv_final = NULL;
}


/* ------------------ INITIALISATION & ACTIONS SUR GLOBALES ------------------ */
/* ---------------------------------------------------------------------------- */

//PLATEAU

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

    ajouter_tuile_plateau(pioche[0],1,1);// placement de la tuile de depart au centre du plateau
    retirer_tuile_pioche(0);// retrait de la tuile centrale de la pioche
}

void liberer_plateau() {
    for (int i = 0; i < tlplateau; i++) {
        free(plateau[i]);
    }
    free(plateau);
    plateau = NULL;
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


//TUILES (+pioche & meeples)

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

void ajouter_tuile_plateau(Tuile t, int x, int y){
    plateau[x][y] = t; // ajouter au plateau
    plateau[x][y].i=x;
    plateau[x][y].j=y;
    plateau[x][y].existe = true;
}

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


//JOUEURS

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

//DV

// ajoute une direction dans la liste des directions deja visitees
void ajouter_direction_dv(char*** dv_tab, int x, int y, char direction){
    switch(direction){
        case 'N': dv_tab[x][y][0] = 'N'; break;
        case 'E': dv_tab[x][y][1] = 'E'; break;
        case 'S': dv_tab[x][y][2] = 'S'; break;
        case 'O': dv_tab[x][y][3] = 'O'; break;
        case 'C': dv_tab[x][y][4] = 'C'; break;
    }
}


/* --------------------------- FONCTIONS UTILITAIRES --------------------------- */
/* ---------------------------------------------------------------------------- */

// vérifie si une direction est déjà visitée
int direction_deja_visitee(char*** dv_tab, int x, int y, char direction){
    // dv[x][y][_] == '\0' => la direction de cette tuile n'a pas deja ete visitee
    // N=0 E=1 S=2 O=3 C=4
    switch(direction){
        case 'N': return dv_tab[x][y][0] != '\0';
        case 'E': return dv_tab[x][y][1] != '\0';
        case 'S': return dv_tab[x][y][2] != '\0';
        case 'O': return dv_tab[x][y][3] != '\0';
        case 'C': return dv_tab[x][y][4] != '\0';
    }
    return 0;
}

// verifie si une case existe sur le plateau en connaissant ses coordonnees
// renvoie 1 si existe, sinon 0
int case_existe_coordonnees(int i, int j) {
    if (i < 0 || i >= tlplateau || j < 0 || j >= tcplateau) { return 0; }
    return 1;
}

//transforme un char direction en un pointeur vers la direction de la tuile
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

//utilisé pour vérifier si on peut placer une tuile
//renvoie 1 si continu, sinon 0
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


/* --------------------------- FONCTIONS RECURSIVES --------------------------- */
/* ---------------------------------------------------------------------------- */

//résultats d'une fonction récursive
typedef struct {
    int res1;
    int res2;
    int res3;
    int res4;
} Res_recursion;

//fonctions de parcours de voisins, plusieurs versions selon les paramètres de fonction_rec

//recursion basique : effectue le parcours des voisins selon la fonction récursive donnée, renvoie une structure {res1,...,res4}. Ne vérifie pas si les directions sont déjà visitées.
Res_recursion recursion(Tuile t,char direction,int (*fonction_rec)(Tuile, char)){

    Res_recursion r = {-1, -1, -1, -1}; // resultat des appels recursifs de la fonction

    int x = t.i;
    int y = t.j;

    // verification des voisins directs d'une direction d'une tuile

    if(direction == 'C') {//Cas centre

        if(continu(t.C, t.N))
            r.res1 = fonction_rec(t, 'N');
        if(continu(t.C, t.E))
            r.res2 = fonction_rec(t, 'E');
        if(continu(t.C, t.S))
            r.res3 = fonction_rec(t, 'S');
        if(continu(t.C, t.O))
            r.res4 = fonction_rec(t, 'O');
    }

    else if(direction == 'N') {//Cas nord
        if(continu(t.N, t.C))
            r.res1 = fonction_rec(t, 'C');
        if(case_existe_coordonnees(x-1, y)) {//on vérifie que la case existe vu que ça n'a pas été vérifié avant
            Tuile casenord = plateau[x-1][y];
            if(continu(t.N, casenord.S))
                r.res2 = fonction_rec(casenord, 'S');//direction = direction inverse de la case voisine
        }
    }

    else if(direction == 'E') {//cas est
        if(continu(t.E, t.C))
            r.res1 = fonction_rec(t, 'C');
        if(case_existe_coordonnees(x, y+1)) {
            Tuile caseest = plateau[x][y+1];
            if(continu(t.E, caseest.O))
                r.res2 = fonction_rec(caseest, 'O');
        }
    }

    else if(direction == 'S') {//cas sud 
        if(continu(t.S, t.C))
            r.res1 = fonction_rec(t, 'C');
        if(case_existe_coordonnees(x+1, y)) {
            Tuile casesud = plateau[x+1][y];
            if(continu(t.S, casesud.N))
                r.res2 = fonction_rec(casesud, 'N');
        }
    }

    else if(direction == 'O') {//cas ouest
        if(continu(t.O, t.C))
            r.res1 = fonction_rec(t, 'C');
        if(case_existe_coordonnees(x, y-1)) {
            Tuile caseouest = plateau[x][y-1];
            if(continu(t.O, caseouest.E))
                r.res2 = fonction_rec(caseouest, 'E');
        }
    }

    return r;

}

//fonction recursion qui demande quel dv est utilisé (utilisée dans enlever_zone)
Res_recursion recursion_dv_specifie(Tuile t,char direction,char***dv_tab,int (*fonction_rec)(Tuile, char,char***)){

    Res_recursion r = {-1, -1, -1, -1}; // resultat des appels recursifs de la fonction

    int x = t.i;
    int y = t.j;

    // verification des voisins directs d'une direction d'une tuile

    if(direction == 'C') {//Cas centre

        if(continu(t.C, t.N))
            r.res1 = fonction_rec(t, 'N',dv_tab);
        if(continu(t.C, t.E))
            r.res2 = fonction_rec(t, 'E',dv_tab);
        if(continu(t.C, t.S))
            r.res3 = fonction_rec(t, 'S',dv_tab);
        if(continu(t.C, t.O))
            r.res4 = fonction_rec(t, 'O',dv_tab);
    }

    else if(direction == 'N') {//Cas nord
        if(continu(t.N, t.C))
            r.res1 = fonction_rec(t, 'C',dv_tab);
        if(case_existe_coordonnees(x-1, y)) {//on vérifie que la case existe vu que ça n'a pas été vérifié avant
            Tuile casenord = plateau[x-1][y];
            if(continu(t.N, casenord.S))
                r.res2 = fonction_rec(casenord, 'S',dv_tab);//direction = direction inverse de la case voisine
        }
    }

    else if(direction == 'E') {//cas est
        if(continu(t.E, t.C))
            r.res1 = fonction_rec(t, 'C',dv_tab);
        if(case_existe_coordonnees(x, y+1)) {
            Tuile caseest = plateau[x][y+1];
            if(continu(t.E, caseest.O))
                r.res2 = fonction_rec(caseest, 'O',dv_tab);
        }
    }

    else if(direction == 'S') {//cas sud 
        if(continu(t.S, t.C))
            r.res1 = fonction_rec(t, 'C',dv_tab);
        if(case_existe_coordonnees(x+1, y)) {
            Tuile casesud = plateau[x+1][y];
            if(continu(t.S, casesud.N))
                r.res2 = fonction_rec(casesud, 'N',dv_tab);
        }
    }

    else if(direction == 'O') {//cas ouest
        if(continu(t.O, t.C))
            r.res1 = fonction_rec(t, 'C',dv_tab);
        if(case_existe_coordonnees(x, y-1)) {
            Tuile caseouest = plateau[x][y-1];
            if(continu(t.O, caseouest.E))
                r.res2 = fonction_rec(caseouest, 'E',dv_tab);
        }
    }

    return r;

}


//variables globales à actions_fonctionnement pour ne pas avoir à les mettre en paramètre et donc refaire une fonction recursion à chaque fois

//utilisé dans meme_zone : tuile.direction2
char* autre_direction;
//utilisé dans compter_meeples_zone, nb_meeples[2]={0}
int nb_meeples[2];

//renvoie 1 si on trouve un meeple, 0 sinon
int verifier_meeple(Tuile t, char direction) {
    initialiser_dv();
    int res=verifier_meeple_rec(t,direction);
    liberer_dv();
    return res;
}

int verifier_meeple_rec(Tuile t, char direction){
    Res_recursion resultats;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    // conditions d'arrêt

    if(!case_existe_coordonnees(x,y)){ return 0;}//si case n'existe pas, on arrête
    if(direction_deja_visitee(dv,x,y,direction)){return 0;}//si direction déjà visitée
    if (t.meeple.emplacement == direction) { return 1; }    // s'il y a un meeple, retourner 1
    
    //si existe, non visité et n'a pas de meeple

    ajouter_direction_dv(dv,x,y,direction);//ajout à la liste des directions visitées
    resultats=recursion(t,direction,verifier_meeple_rec);//fait verifier_meeple_rec pour tout voisin existant et dont le playsage est identique


    //retourne si un meeple a ete trouve lors d'une verification
    return (resultats.res1 == 1 || resultats.res2 == 1 || resultats.res3 == 1 || resultats.res4 == 1);     
}




//renvoie 1 si la zone est complète, 0 sinon, (renvoie automatiquement 0 pour pré et village)
int verifier_zone_complete(Tuile t, char direction) {
    initialiser_dv();
    int res = verifier_zone_complete_rec(t,direction);
    liberer_dv();
    return res;
}

int verifier_zone_complete_rec(Tuile t, char direction) {
    Res_recursion resultats;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;
    char* paysage=obtenir_direction(&t,direction); //valeur de t.direction
    printf("ver zone ; tuile : %d %d direction : %c, paysage : %c \n",x,y,direction,*paysage);
    //on rapelle que les valeurs possibles de paysage sont A(bbaye),R(oute),V(ille),B(lason),P(re),v(illage)

    //conditions d'arrêt pour tout paysage

    if(!case_existe_coordonnees(x,y)){ return 0;}//si case n'existe pas, on arrête
    if(direction_deja_visitee(dv,x,y,direction)){return 1;}//si direction déjà visitée
    

    //cas d'une ABBAYE:
    if(*paysage=='A'){
        //s'il manque une case l'abbaye n'est pas complete
        if(!(case_existe_coordonnees(x-1, y) && 
            case_existe_coordonnees(x, y+1) &&
            case_existe_coordonnees(x+1, y) && 
            case_existe_coordonnees(x, y-1))){
                return 0;}
                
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
        
    //cas d'un PRE (les prés ne se complètent pas) ou d'un VILLAGE
    if(*paysage=='P' || *paysage=='v'){return 0;}


    //cas des VILLES et des ROUTES


    //conditions d'arrêt 
    
    //(voisin nul ou inexistant (normalement on ne rencontrera jamais de voisins inexistants))
    //C ne peut pas avoir de voisins nuls ou inexistants 
    //si case n'existe pas, la condition s'arrête en avance donc pas d'erreur hors limites
    if( ((direction == 'N')&&(x <= 0 || plateau[x-1][y].S == '\0'))||
        ((direction == 'E')&&(y >= tcplateau-1 || plateau[x][y+1].O == '\0'))||
        ((direction == 'S')&&(x >= tlplateau-1 || plateau[x+1][y].N == '\0'))||
        ((direction == 'O')&&(y <= 0 || plateau[x][y-1].E == '\0')))
        {return 0;}


    //si t.direction a tous ses voisins

    ajouter_direction_dv(dv,x,y,direction);//ajout à la liste des directions visitées
    resultats=recursion(t,direction,verifier_zone_complete_rec);//fait verifier_zone_complete_rec pour tout voisin existant et dont le paysage est identique

    // si l'une des directions a un voisin nul alors la zone est incomplete
    return !(resultats.res1 == 0 || resultats.res2 == 0 || resultats.res3 == 0 || resultats.res4 == 0);
}




//utilisé dans verifier_zones_tuiles
//renvoie 1 si direction1 et direction2 dont partie de la même zone, 0 sinon
int meme_zone(Tuile t, char direction1,char direction2) {
    initialiser_dv();
    if(continu(direction1,direction2)) return 0; //si ils ne font pas partie du même type de paysage, on arrête immédiatement
    autre_direction=obtenir_direction(&plateau[t.i][t.j],direction2);
    int res = meme_zone_rec(t,direction1);
    liberer_dv();
    return res;
}


int meme_zone_rec(Tuile t, char direction1) {
    Res_recursion resultats;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    //conditions d'arrêt

    if(!case_existe_coordonnees(x,y)){ return 0;}//si case n'existe pas, on arrête
    if(direction_deja_visitee(dv,x,y,direction1)){return 0;}//si direction déjà visitée
    if(obtenir_direction(&plateau[x][y],direction1)==autre_direction){return 1;}//on a trouvé la même tuile, et la même direction
    
    //si t.direction1 existe, non visité et n'est pas &t.direction1 != &tuile_originale.direction2

    ajouter_direction_dv(dv,x,y,direction1);//ajout à la liste des directions visitées
    resultats=recursion(t,direction1,meme_zone_rec);//fait meme_zone_rec pour tout voisin existant et dont le paysage est identique


    //retourne si un des voisins a trouvé adresse_tuile->direction2
    return ((resultats.res1 == 1) || (resultats.res2 == 1) || (resultats.res3 == 1) || (resultats.res4 == 1));
}




// retourne le nombre de points gagnes pour une zone
int zone_points(Tuile t, char direction) {
    //zone_points_rec appelle verifier_zone_complete qui apelle dv, donc on doit utiliser dv_dif
    initialiser_dv_dif();
    initialiser_dv(); //dans zone_points_rec on utilise verifier_zone_complete_rec pour éviter d'avoir à réinitialiser le dv , notamment pour les prés, donc on le manipule ici
    
    int res=zone_points_rec(t,direction);
    liberer_dv();
    liberer_dv_dif();
    return res;
}

int zone_points_rec(Tuile t, char direction) {
    int res = 0;//points de la case
    Res_recursion resultats;     // resultat des appels recursifs de la fonction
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
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;
    char* paysage=obtenir_direction(&t,direction); //valeur de t.direction
    //on rapelle que les valeurs possibles de paysage sont A(bbaye),R(oute),V(ille),B(lason),P(re),v(illage) 

    //conditions d'arrêt pour tout paysage

    if(!case_existe_coordonnees(x,y)){ return 0;}//si case n'existe pas, on arrête
    if(direction_deja_visitee(dv_dif,x,y,direction)){return 0;}//si direction déjà visitée
    //on pourrait ajouter (si tuile deja visitee), mais il se peut qu'il y ait un cas ultra spécifique auquel on ait pas pensé où ça ne marcherai pas du coup on ne préfère pas

    //cas d'une abbaye:
    if (*paysage== 'A') {
        int dir[3]={-1,0,1};
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if (case_existe_coordonnees(x + dir[i], y + dir[j])) {
                    if(plateau[x+dir[i]][y+dir[j]].existe) {
                        res += 1;// on ajoutera +1 par tuile
                    }
                }
            }
        }
        return res;  // tuile centrale + les tuiles autour
    }

    //cas d'un vilage
    if(*paysage=='v'){return 0;}

    //cas d'un pré
    if (*paysage == 'P'){
        //parcours similaire au parcours récursif, mais à la place de la récursion ajoute au résultat et on enlève la ville de dv si les conditions sont respectées :
        //si direction est une ville, qu'elle n'a pas encore été visitée et qu'elle est complète
        

        if (direction == 'C'){ // Cas centre
            // on détourne continu pour qu'il vérifie si le voisin est une ville
            if (continu('V', t.N) && !direction_deja_visitee(dv, x, y, 'N') && verifier_zone_complete_rec(t, 'N')){ 
                //verifier_zone_complete_rec pour ne pas réinitialiser dv
                res += 3;
                enlever_zone(t, 'N', dv);
            }
            if (continu('V', t.E) && !direction_deja_visitee(dv, x, y, 'E') && verifier_zone_complete_rec(t, 'E')){
                res += 3;
                enlever_zone(t, 'E', dv);
            }
            if (continu('V', t.S) && !direction_deja_visitee(dv, x, y, 'S') && verifier_zone_complete_rec(t, 'S')){
                res += 3;
                enlever_zone(t, 'S', dv);
            }
            if (continu('V', t.O) && !direction_deja_visitee(dv, x, y, 'O') && verifier_zone_complete_rec(t, 'C')){
                printf("ville trouvée");
                res += 3;
                enlever_zone(t, 'O', dv);
            }
            printf("continu : %d, dv deja visite : %d, verif zone complete : %d",continu('V', t.O),!direction_deja_visitee(dv, x, y, 'O'),verifier_zone_complete_rec(t, 'C'));
        }

        else if (direction == 'N'){ // Cas nord
            if (continu('V', t.C) && !direction_deja_visitee(dv, x, y, 'C') && verifier_zone_complete_rec(t, 'C')){
                res += 3;
                enlever_zone(t, 'C', dv);
            }
            if (case_existe_coordonnees(x - 1, y)){ // on vérifie que la case existe vu que ça n'a pas été vérifié avant
                Tuile casenord = plateau[x - 1][y];
                if (continu('V', casenord.S) && !direction_deja_visitee(dv, x - 1, y, 'S') && verifier_zone_complete_rec(casenord, 'S')){
                    res += 3;
                    enlever_zone(casenord, 'S', dv);
                }
            }
        }

        else if (direction == 'E'){ // cas est
            if (continu('V', t.C) && !direction_deja_visitee(dv, x, y, 'C') && verifier_zone_complete_rec(t, 'C')){
                res += 3;
                enlever_zone(t, 'C', dv);
            }
            if (case_existe_coordonnees(x, y + 1)){
                Tuile caseest = plateau[x][y + 1];
                if (continu('V', caseest.O) && !direction_deja_visitee(dv, x, y + 1, 'O') && verifier_zone_complete_rec(caseest, 'O')){
                    res += 3;
                    enlever_zone(caseest, 'O', dv);
                }
            }
        }
        
        else if (direction == 'S'){ // cas sud
            if (continu('V', t.C) && !direction_deja_visitee(dv, x, y, 'C') && verifier_zone_complete_rec(t, 'C')){
                res += 3;
                enlever_zone(t, 'C', dv);
            }
            if (case_existe_coordonnees(x + 1, y)){
                Tuile casesud = plateau[x + 1][y];
                if (continu('V', casesud.N) && !direction_deja_visitee(dv, x + 1, y, 'N') && verifier_zone_complete_rec(casesud, 'N')){
                    res += 3;
                    enlever_zone(casesud, 'N', dv);
                }
            }
        }

        else if (direction == 'O'){ // cas ouest
            if (continu('V', t.C) && !direction_deja_visitee(dv, x, y, 'C') && verifier_zone_complete_rec(t, 'C')){
                res += 3;
                enlever_zone(t, 'C', dv);
            }
            if (case_existe_coordonnees(x, y - 1)){
                Tuile caseouest = plateau[x][y - 1];
                if (continu('V', caseouest.E) && !direction_deja_visitee(dv, x, y - 1, 'E') && verifier_zone_complete_rec(caseouest, 'E')){
                    res += 3;
                    enlever_zone(caseouest, 'E', dv);
                }
            }
        }
    printf("tuile : %d %d pre: %c points : %d\n",x,y,direction,res);
    }

    //cas des routes et villes

    // on ajoute le nombre de points que rapporte la tuile actuelle
    if(dv_dif[x][y][0] == '\0'&&
        dv_dif[x][y][1] == '\0'&&
        dv_dif[x][y][2] == '\0'&&
        dv_dif[x][y][3] == '\0'&&
        dv_dif[x][y][4] == '\0'){ //si tuile non visité
        if (*paysage == 'R') { res = 1; }
        else if(*paysage=='V' || *paysage=='B'){
            res=1;
            if (*paysage== 'B') res++;
            if(verifier_zone_complete_rec(t,direction)) res*=2; //quand la zone est complete on double les points
            
            
        }
    }

    //pour pré, route et ville

    ajouter_direction_dv(dv_dif,x,y,direction);//ajout à la liste des directions visitées
    resultats=recursion(t,direction,zone_points_rec);//fait zone_points_rec pour tout voisin existant et dont le playsage est identique

    //récursion() initialise les résultats à -1, on corrige
    if(resultats.res1==-1){resultats.res1=0;}
    if(resultats.res2==-1){resultats.res2=0;}
    if(resultats.res3==-1){resultats.res3=0;}
    if(resultats.res4==-1){resultats.res4=0;}

    // retourne le nombre de points
    return res +(resultats.res1 + resultats.res2 + resultats.res3 + resultats.res4);   
}




// retourne un tableau contenant le nombre de meeples appartenant a chaque joueur dans une zone
//tab[0]: nb meeples j1, tab[1]: nb meeples j2
int* compter_meeples_zone(Tuile t, char direction) {
    nb_meeples[0]=nb_meeples[1]=0;//tableau de 

    initialiser_dv();
    compter_meeples_zone_rec(t, direction);
    liberer_dv();
    return nb_meeples;
}

// comptage des meeples dans une zone, en profite pour retirer les meeples au passage
int compter_meeples_zone_rec(Tuile t, char direction) {

    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    // conditions d'arrêt

    if(!case_existe_coordonnees(x,y)){ return 0;}//si case n'existe pas, on arrête
    if(direction_deja_visitee(dv,x,y,direction)){return 0;}//si direction déjà visitée

    //si il y a un meeple sur cette zone de la tuile, on ajoute +1 au joueur correspondant, et on l'enlève
    if (t.meeple.emplacement == direction) {
        // verifier la couleur
        if (t.meeple.couleur == joueur_1.couleur) {
            nb_meeples[0]++;
        } else {
            nb_meeples[1]++;
        }
        retirer_meeple(&t);
    }

    ajouter_direction_dv(dv,x,y,direction);//ajout à la liste des directions visitées
    recursion(t,direction,compter_meeples_zone_rec);//fait compter_meeples_zone_rec pour tout voisin existant et dont le playsage est identique


    return 0;//fin de la recherche
}
    

//marque de manière récursive toutes les parties d'une zone comme visitées sur une liste de directions visitées
int enlever_zone(Tuile t, char direction, char*** dv_tab){
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    // déjà visitée, arret 
    if(direction_deja_visitee(dv_tab, x, y, direction)){return 0;}

    // ajouter la direction sur le dv
    ajouter_direction_dv(dv_tab, x, y, direction);
    recursion_dv_specifie(t,direction,dv_tab,enlever_zone);

    return 0;
}


//renvoie un tab[5] où chaque case est soit 0 soit le char d'une zone complète unique
char* verifier_zones_tuile(Tuile t) {
    char *tab = (char*)malloc(5 * sizeof(char));    // tableau des emplacements des zones completes

    for (int i = 0; i < 5; i++) {
        tab[i] = '\0';  // initialisation de la case du tableau finale
    }
    // verifie si la direction appartient a une zone complete, si oui on l'ajoute aux zones complètes
    if (verifier_zone_complete(t, 'N')) {tab[0] = 'N';}
    if (verifier_zone_complete(t, 'E')) {tab[1] = 'E';} 
    if (verifier_zone_complete(t, 'S')) {tab[2] = 'S';} 
    if (verifier_zone_complete(t, 'O')) {tab[3] = 'O';} 
    if (verifier_zone_complete(t, 'C')) {tab[4] = 'C';} 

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
