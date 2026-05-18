#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "elements_jeu.h"
#include "actions_fonctionnement_github.h"


/* -------------------- DECLARATION DES VARIABLES GLOABLES -------------------- */
/* ---------------------------------------------------------------------------- */

// Variables globales declarees dans le fichier "elements_jeu.h" 

struct tuile **plateau;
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




/*
    initialiser la liste des directions des tuiles deja visitees
    apres chaque utilisation du tableau, utile pour les autres fonctions 
    utilisant ce tableau
*/
void initialiser_dv() {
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




void initialiser_tuile(int i, int j){
    plateau[i][j].N = '\0';
    plateau[i][j].E = '\0';
    plateau[i][j].S = '\0';
    plateau[i][j].O = '\0';
    plateau[i][j].C = '\0';

    plateau[i][j].i = i;
    plateau[i][j].j = j;
    plateau[i][j].existe = false;
    plateau[i][j].meeple.couleur = '\0';
    plateau[i][j].meeple.emplacement = '\0';
}




void initialiser_tuile_2(int i, int j, Tuile*** p){
    (*p)[i][j].N = '\0';
    (*p)[i][j].E = '\0';
    (*p)[i][j].S = '\0';
    (*p)[i][j].O = '\0';
    (*p)[i][j].C = '\0';

    (*p)[i][j].i = i;
    (*p)[i][j].j = j;
    (*p)[i][j].existe = false;
    (*p)[i][j].meeple.couleur = '\0';
    (*p)[i][j].meeple.emplacement = '\0';
}




void initialiser_plateau() {
    tlplateau = 3;
    tcplateau = 3;
    plateau = (Tuile**)malloc(3 * sizeof(Tuile*));      // allocation du plateau, initialement de taille 3*3
    for (int i = 0; i < 3; i++) {
        plateau[i] = (Tuile*)malloc(3 * sizeof(Tuile));
        for (int j = 0; j < 3; j++) {
            // initialiser_tuile(i,j);
            initialiser_tuile_2(i, j, &plateau);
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
}




void initialiser_joueur(Joueur *j) {
    j->score = 0;
    j->reserve = 7;
    printf("Choisir une couleur (R(ouge), J(aune), V(ert), B(leu), N(oir)) : ");
    scanf("%c", &j->couleur);
    getchar();
}



//renvoie 1 si tuile existe, sinon 0
int tuile_existe(Tuile t) {
    if (t.existe == false) { return 0; }
    return 1;
}




// peut-etre qu'on a pas besoin de la composante "existe" finalement dans [struct tuile]
// verifie si une case existe sur le plateau en connaissant ses coordonnees
//renvoie 0 si out of bounds du plateau, 1 sinon
int case_existe_coordonnees(int i, int j) {
    if (i < 0 || i >= tlplateau || j < 0 || j >= tcplateau) { return 0; }
    return 1;
}




int verifier_continuite(Tuile t) {
    int x = t.i;    // indice de la tuile a verifier
    int y = t.j;

    // indices des tuiles adjacentes sur le plateau
    int pidxs[4][2] = {{x-1, y},    // tuile Nord
                        {x, y+1},   // tuile Est
                        {x+1, y},   // tuile Sud
                        {x, y-1}};  // tuile Ouest

    // liste des des directions à regarder sur une des tuiles adjacentes
    char pdirs[4] = {plateau[pidxs[0][0]][pidxs[0][1]].S,   // tuile Nord, on regarde direction Sud cette tuile
                    plateau[pidxs[1][0]][pidxs[1][1]].O,    // tuile Est, on regarde direction Ouest cette tuile
                    plateau[pidxs[2][0]][pidxs[2][1]].N,    // tuile Sud, on regarde direction Nord de cette tuile
                    plateau[pidxs[3][0]][pidxs[3][1]].E};   // tuile Ouest, on regarde direction Est cette tuile

    char tdirs[4] = {t.N, t.E, t.S, t.O};   // liste des directions de la tuile a verifier

    int i = 0;
    while (i < 4) {     // parcours des 4 tuiles adjacentes
        Tuile p = plateau[pidxs[i][0]][pidxs[i][1]];    // une des tuiles adjacentes
        // si la direction de cette tuile adjacente est nulle (cas ou il n'y a pas encore de tuile placee a cette endroit) 
        // ou bien si cette tuile n'existe pas sur le plateau, sauter cette tuile
        if (pdirs[i] == '\0' || tuile_existe(p) == 0) { i++; }
        else if (tdirs[i] != pdirs[i]) { return 0; }    // si la direction de la tuile a verifier != la direction de la tuile adjacente, alors la tuile a verifiee ne suis PAS la continuite de l'illustration
        else { i++; }   // si la direction de la tuile a verifier == la direction de la tuile adjacente, continuer la verification
    }

    return 1;   // si tout c'est bien passe, alors la tuile a verifier suis la continuite de l'illustration
}



//rajoute une ligne ou une colonne dans la direction souhaitée
void etendre_plateau(char direction) {
    int atligne = tlplateau;        // ancienne taille ligne
    int atcolonne = tcplateau;      // ancienne taille colonne
    int ntligne = tlplateau + 1;    // nouvelle taille ligne
    int ntcolonne = tcplateau + 1;  // nouvelle taille colonne

    // creer une nouvelle matrice de 1 colonne ou ligne de plus
    Tuile **nouveau_plateau;    // nouvelle matrice

    if (direction == 'N' || direction == 'S') {
        // allocation d'une nouvelle ligne
        nouveau_plateau = (Tuile**)malloc(ntligne * sizeof(Tuile*));
        for (int i = 0; i < ntligne; i++) {
            nouveau_plateau[i] = (Tuile*)malloc(tcplateau * sizeof(Tuile));
            // initialisation du nouveau plateau
            for (int j = 0; j < tcplateau; j++) {
                initialiser_tuile_2(i, j, &nouveau_plateau);
            }
        }
        tlplateau = tlplateau + 1;

    } else if (direction == 'E' || direction == 'O') {
        // allocation d'une nouvelle colonne
        nouveau_plateau = (Tuile**)malloc(tlplateau * sizeof(Tuile*));
        for (int i = 0; i < tlplateau; i++) {
            nouveau_plateau[i] = (Tuile*)malloc(ntcolonne * sizeof(Tuile));
            // initialisation du nouveau plateau
            for (int j = 0; j < ntcolonne; j++) {
                initialiser_tuile_2(i, j, &nouveau_plateau);
            }
        }
        tcplateau = tcplateau + 1;
    }

    //initialisation du nouveau plateau
    /*for (int i = 0; i < ntligne; i++) {
        for (int j = 0; j < ntcolonne; j++) {
            initialiser_tuile(i, j);     // ça initialise le plateau "plateau" mais pas le nouveau plateau
        }
    }*/

    // copie du plateau actuel dans cette nouvelle matrice

    //si étendre au nord ou à l'est, decaler la copie
    int horizontal=0,vertical=0;
    if(direction == 'N')vertical++;
    if(direction == 'E')horizontal++;
    
    

    for (int i = 0; i < atligne; i++) {
        for (int j = 0; j < atcolonne; j++) {
            // nouveau_plateau[i+horizontal][j+vertical] = plateau[i][j];
            nouveau_plateau[i+vertical][j+horizontal] = plateau[i][j];
        }
    }

    // liberer l'ancien plateau
    for (int j = 0; j < atligne; j++)
        free(plateau[j]);
    free(plateau);

    // attribuer a l'ancien plateau le nouveau plateau
    plateau = nouveau_plateau;
}



//renvoie 1 si on trouve un meeple, 0 sinon (mettre meme_fonction=0 avant utilisation)
int verifier_meeple(Tuile t, char direction) {
    int res1 = -1, res2 = -1, res3 = -1, res4 = -1;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    char dir_init;
    int x_init, y_init;

    // si on est toujours dans la meme fonction (cas recurrence) alors on ne doit pas initialiser "dv"
    if (meme_fonction == 0) { 
        initialiser_dv(); meme_fonction = 1; 
        dir_init = direction; x_init = x; y_init = y;   // pour savoir si on est dans le tout premier appel de la fonction, c'est ici qu'on reinitialisera 'meme_fonction'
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

        if (t.C == t.N || (t.C == 'V' && t.N == 'B') || (t.C == 'B' && t.N == 'V')) { res1 = verifier_meeple(t, 'N'); }   // une ville peut aussi etre nommee blason
        if (t.C == t.E || (t.C == 'V' && t.E == 'B') || (t.C == 'B' && t.E == 'V')) { res2 = verifier_meeple(t, 'E'); }
        if (t.C == t.S || (t.C == 'V' && t.S == 'B') || (t.C == 'B' && t.S == 'V')) { res3 = verifier_meeple(t, 'S'); }
        if (t.C == t.O || (t.C == 'V' && t.O == 'B') || (t.C == 'B' && t.O == 'V')) { res4 = verifier_meeple(t, 'O'); }

    } else if (direction == 'N' && dv[x][y][0] == '\0') {  //emplacement à vérifier au NORD et non visité

        dv[x][y][0] = 'N';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.N == t.C || (t.N == 'V' && t.C == 'B') || (t.N == 'B' && t.C == 'V')) { res1 = verifier_meeple(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x-1, y) == 1) {     // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.N == plateau[x-1][y].S) || (t.N == 'V' && plateau[x-1][y].S == 'B') || (t.N == 'B' && plateau[x-1][y].S == 'V')) {
                res2 = verifier_meeple(plateau[x-1][y], 'S');
            }
        }

    } else if (direction == 'E' && dv[x][y][1] == '\0') {  //emplacement à vérifier à l'EST et non visité
        
        dv[x][y][1] = 'E';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.E == t.C || (t.E == 'V' && t.C == 'B') || (t.E == 'B' && t.C == 'V')) { res1 = verifier_meeple(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x, y+1) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.E == plateau[x][y+1].O) || (t.E == 'V' && plateau[x][y+1].O == 'B') || (t.E == 'B' && plateau[x][y+1].O == 'V')) {
                res2 = verifier_meeple(plateau[x][y+1], 'O');
            }
        }

    } else if (direction == 'S' && dv[x][y][2] == '\0') {  //emplacement à vérifier au SUD et non visité

        dv[x][y][2] = 'S';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.S == t.C || (t.S == 'V' && t.C == 'B') || (t.S == 'B' && t.C == 'V')) { res1 = verifier_meeple(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x+1, y) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.S == plateau[x+1][y].N) || (t.S == 'V' && plateau[x+1][y].N == 'B') || (t.S == 'B' && plateau[x+1][y].N == 'V')) {
                res2 = verifier_meeple(plateau[x+1][y], 'N');
            }
        }

    } else if (direction == 'O' && dv[x][y][3] == '\0') {  //emplacement à vérifier à l'OUEST et non visité

        dv[x][y][3] = 'O';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.O == t.C || (t.O == 'V' && t.C == 'B') || (t.O == 'B' && t.C == 'V')) { res1 = verifier_meeple(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x, y-1) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.O == plateau[x][y-1].E) || (t.O == 'V' && plateau[x][y-1].E == 'B') || (t.O == 'B' && plateau[x][y-1].E == 'V')) {
                res2 = verifier_meeple(plateau[x][y-1], 'E');
            }
        }

    }

    if (direction == dir_init && x == x_init && y == y_init) { meme_fonction = 0; }     // reinitialise 'meme_fonction'
    if (res1 == 1 || res2 == 1 || res3 == 1 || res4 == 1) { return 1; }     // un meeple a ete trouve lors d'une verification
    else { return 0; }  // aucun meeple n'a ete trouvee lors d'une verification
}



//renvoie 1 si la zone est complète, 0 sinon (mettre meme_fonction=0 avant utilisation)
int verifier_zone_complete(Tuile t, char direction) {
    int res1 = -1, res2 = -1, res3 = -1, res4 = -1;     // resultat des appels recursifs de la fonction
    
    // indice de la tuile actuelle
    int x = t.i;
    int y = t.j;

    char dir_init;
    int x_init, y_init;

    // si on est toujours dans la meme fonction (cas recurrence) alors on ne doit pas initialiser "dv"
    if (meme_fonction == 0) { 
        initialiser_dv(); meme_fonction = 1; 
        dir_init = direction; x_init = x; y_init = y;   // pour savoir si on est dans le tout premier appel de la fonction, c'est ici qu'on reinitialisera 'meme_fonction'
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
    if((direction=='N' && t.N=='P') ||
       (direction=='E' && t.E=='P') ||
       (direction=='S' && t.S=='P') ||
       (direction=='O' && t.O=='P') ||
       (direction=='C' && t.C=='P')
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
    if ((x == 0 && direction == 'N') || (x == tlplateau && direction == 'S') || 
        (y == 0 && direction == 'O') || (y == tcplateau && direction == 'E')) { 
            return 0; 
        }

    //terminaison qd voisin nul
    if ((direction == 'N' && plateau[x-1][y].S == '\0') ||
        (direction == 'E' && plateau[x][y+1].O == '\0') ||
        (direction == 'S' && plateau[x+1][y].N == '\0') ||
        (direction == 'O' && plateau[x][y+1].E == '\0'))
        {
        return 0;
    }

    // verification des voisins directs d'une direction d'une tuile
    if (direction == 'C' && dv[x][y][4] == '\0') {   // dv[x][y][4] == '\0' => la direction de cette tuile n'a pas deja ete visitee
        dv[x][y][4] = 'C';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.C == t.N || (t.C == 'V' && t.N == 'B') || (t.C == 'B' && t.N == 'V')) { res1 = verifier_zone_complete(t, 'N'); }   // une ville peut aussi etre nommee blason
        if (t.C == t.E || (t.C == 'V' && t.E == 'B') || (t.C == 'B' && t.E == 'V')) { res2 = verifier_zone_complete(t, 'E'); }
        if (t.C == t.S || (t.C == 'V' && t.S == 'B') || (t.C == 'B' && t.S == 'V')) { res3 = verifier_zone_complete(t, 'S'); }
        if (t.C == t.O || (t.C == 'V' && t.O == 'B') || (t.C == 'B' && t.O == 'V')) { res4 = verifier_zone_complete(t, 'O'); }
    } else if (direction == 'N' && dv[x][y][0] == '\0') {
        dv[x][y][0] = 'N';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.N == t.C || (t.N == 'V' && t.C == 'B') || (t.N == 'B' && t.C == 'V')) { res1 = verifier_zone_complete(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x-1, y) == 1) {     // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.N == plateau[x-1][y].S) || (t.N == 'V' && plateau[x-1][y].S == 'B') || (t.N == 'B' && plateau[x-1][y].S == 'V')) {
                res2 = verifier_zone_complete(plateau[x-1][y], 'S');
            }
        }
    } else if (direction == 'E' && dv[x][y][1] == '\0') {
        dv[x][y][1] = 'E';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.E == t.C || (t.E == 'V' && t.C == 'B') || (t.E == 'B' && t.C == 'V')) { res1 = verifier_zone_complete(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x, y+1) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.E == plateau[x][y+1].O) || (t.E == 'V' && plateau[x][y+1].O == 'B') || (t.E == 'B' && plateau[x][y+1].O == 'V')) {
                res2 = verifier_zone_complete(plateau[x][y+1], 'O');
            }
        }
    } else if (direction == 'S' && dv[x][y][2] == '\0') {
        dv[x][y][2] = 'S';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.S == t.C || (t.S == 'V' && t.C == 'B') || (t.S == 'B' && t.C == 'V')) { res1 = verifier_zone_complete(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x+1, y) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.S == plateau[x+1][y].N) || (t.S == 'V' && plateau[x+1][y].N == 'B') || (t.S == 'B' && plateau[x+1][y].N == 'V')) {
                res2 = verifier_zone_complete(plateau[x+1][y], 'N');
            }
        }
    } else if (direction == 'O' && dv[x][y][3] == '\0') {
        dv[x][y][3] = 'O';   // ajout de cette direction dans la liste des directions deja visitees

        if (t.O == t.C || (t.O == 'V' && t.C == 'B') || (t.O == 'B' && t.C == 'V')) { res1 = verifier_zone_complete(t, 'C'); }   // une ville peut aussi etre nommee blason

        if (case_existe_coordonnees(x, y-1) == 1) {    // on verifie si la tuile a ces coordonnees existe, sinon inutile de regarder
            if ((t.O == plateau[x][y-1].E) || (t.O == 'V' && plateau[x][y-1].E == 'B') || (t.O == 'B' && plateau[x][y-1].E == 'V')) {
                res2 = verifier_zone_complete(plateau[x][y-1], 'E');
            }
        }
    }

    if (direction == dir_init && x == x_init && y == y_init) { meme_fonction = 0; }     // reinitialise 'meme_fonction'
    if ((res1 == 0) || (res2 == 0) || (res3 == 0) || (res4 == 0)) { return 0; }     // si l'une des directions a un voisin nul alors la zone est incomplete
    else { return 1; }
}




char* verifier_zones_tuile(Tuile t) {
    char *tab = (char*)malloc(5 * sizeof(char));    // tableau des emplacements des zones completes
    char dirs[4] = {t.N, t.E, t.S, t.O};    // stocke les valeurs de chaque direction de la tuile

    // on fait une comparaison de t.C avec les autres directions car celle qui fait que les tuiles sont connectees entre eux
    /*
        Il y a 5 cas :
            Cas 1 : toutes les directions sont connectees entre eux (via t.C)
            Cas 2 : toutes les directions sont connectees sauf une alors on regarde si celle-ci appartient a une zone complete
            Cas 3 : toutes les directions sont connectees sauf deux alors on regarde separement si chacune appartient a une zone complete
            Cas 4 : toutes les directions sont connectees sauf trois alors on regarde separement si chacune appartient a une zone complete
                ( cas des voisins adjacents )
            Cas 5 : aucune des directions n'est connectees entre eux alors on regarde separement si chacune (y compris t.C) appartient a une 
                zone complete
    */

    for (int i = 0; i < 4; i++) {
        tab[i] = '\0';  // initialisation de la case du tableau finale
        if (dirs[i] != t.C) {   // si la tuile n'est pas connectee
            if (dirs[i] != 'P' && dirs[i] != 'v') {     // on exclue les types 'pre' et 'village'
                // verifie si la direction appartient a une zone complete, si oui on l'ajoute aux zones complètes
                if (i == 0) { 
                    if (verifier_zone_complete(t, 'N') == 1) {
                         tab[0] = 'N'; } 
                } else if (i == 1) { 
                    if (verifier_zone_complete(t, 'E') == 1) {
                         tab[1] = 'E'; } 
                } else if (i == 2) { 
                    if (verifier_zone_complete(t, 'S') == 1) {
                         tab[2] = 'S'; } 
                } else { 
                    if (verifier_zone_complete(t, 'O') == 1) {
                         tab[3] = 'O'; } 
                }
            }
        }
    }

    /* etant donne que la connetion entre les tuiles est faite via t.C, t.C est ajoutee a part car si plusieurs directions font partie de la meme zone, 
    on ne renvoie qu'une d'elles. et dans le cas ou elles sont toutes deconnectees entre elles t.C seule forme toujours une zone complete. */
    tab[4] = '\0';  // initialisation de la case du tableau finale
    if (t.C != 'P' && t.C != 'v') {    // on exclue les types 'pre' et 'village'
        // verifie si la direction appartient a une zone complete
        if (verifier_zone_complete(t, 'C') == 1) { tab[4] = 'C'; }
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