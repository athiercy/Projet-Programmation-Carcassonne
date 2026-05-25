#include <stdio.h>
#include <ctype.h>//toupper
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "actions_fonctionnement.h"
#include "actions_principales.h"
#include "lecture_csv.h"
#include "interface.h"
/*
librairies inutiles :
#include <stdbool.h>
#include <ctype.h>
#include <errno.h>
#include <time.h> //pour srand
#include "elements_jeu.h"
*/

// pour le plateau test
void charger_fichier_csv_plateau(char* nom, Tuile*** p, int ligs, int cols) {
    char row[50];  // une ligne dans le fichier
    int col = 0;    // une colonne dans le fichier
    char dir[5] = {0};  // pour stocker la première lettres de chaque paysage

    FILE* f = fopen(nom, "r");
    *p = (Tuile**)malloc(ligs * sizeof(Tuile*));
    for (int i = 0; i < ligs; i++) {
        (*p)[i] = (Tuile*)malloc(cols * sizeof(Tuile));
    }

    printf("Ouverture de : '%s'\n", nom);
    if (f != NULL) {
        for (int i = 0; i < ligs; i++) {
            for (int k = 0; k < cols; k++) {
                fgets(row, 50, f);      // recupere la ligne i du fichier csv
                char* paysage = strtok(row, ", "); // les colonnes sont séparées par virgule
                while(paysage){// parcours de la ligne mot par mot
                    if(strstr(paysage, "village") != NULL){
                        dir[col]='v';
                    }
                    else dir[col] = toupper(paysage[0]);      // lettre en majuscule
                    paysage = strtok(NULL, ", ");
                    col++;
                }
                // ajout de chaque direction dans la tuile (i, k) du plateau
                (*p)[i][k].N = dir[0];
                (*p)[i][k].E = dir[1];
                (*p)[i][k].S = dir[2];
                (*p)[i][k].O = dir[3];
                (*p)[i][k].C = dir[4];

                (*p)[i][k].i = i;   // position sur le plateau
                (*p)[i][k].j = k;   // position sur le plateau
                (*p)[i][k].existe = true;   // existe sur le plateau
                (*p)[i][k].meeple.couleur = '\0';
                (*p)[i][k].meeple.emplacement = '\0';
                
                col = 0;    // réinitialise l'indice de la colonne lors du passage à la ligne suivante
                for (int j = 0; j < 5; j++) {   // réinitialisation du tableau des directions
                    dir[j] = '\0';
                }
            }
        }
        fclose(f);
    } else { printf("f == NULL \n"); }

    
}


void test_chargement_fichier_plateau() {
    Tuile **plateau_test;
    FILE* f;
    char row[50];
    char *filename = "./../data/plateaux_tests/plateau_test_1.csv";

    // verifie que le fichier existe
    if ((f = fopen(filename, "r")) != NULL) {
        charger_fichier_csv_plateau(filename, &plateau_test, 5, 5);

        // test allocation
        if (plateau_test == NULL) { perror("Erreur"); exit(EXIT_FAILURE); }

        // verification de la coherence des valeurs du plateau avec le fichier
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                fgets(row, 50, f);      // recupere la ligne i du fichier csv
                char *paysage = strtok(row, ",");   // recupere un à un chaque mot de la ligne separee par une virgule
                int k = 0;      // pour le comptage du nombre de mot lu
                while (paysage != NULL) {   // tant qu'il y a des mots a lire sur la ligne
                    // compare la premiere lettre du mot lu avec la lettre de la direction de la tuile
                    if (k == 0) { assert(toupper(paysage[0]) == plateau_test[i][j].N); k++; }
                    else if (k == 1) { assert(toupper(paysage[0]) == plateau_test[i][j].E); k++; }
                    else if (k == 2) { assert(toupper(paysage[0]) == plateau_test[i][j].S); k++; }
                    else if (k == 3) { assert(toupper(paysage[0]) == plateau_test[i][j].O); k++; }
                    else if (k == 4) { assert(toupper(paysage[0]) == plateau_test[i][j].C); k++; }
                    paysage = strtok(NULL, ",");    // lit le prochain mot de la ligne
                }

                // test les autres composantes de la tuile
                assert(plateau_test[i][j].i == i);
                assert(plateau_test[i][j].j == j);
                assert(plateau_test[i][j].existe == true);
                assert(plateau_test[i][j].meeple.couleur == '\0');
                assert(plateau_test[i][j].meeple.emplacement == '\0');
            }
        }
    } else {
        perror("Erreur");   // affiche l'erreur
        exit(EXIT_FAILURE);
    }
    printf("test_chargement_fichier_plateau passé\n");
}


void test_chargement_fichier_initialisation_pioche() {
    FILE* f;
    char row[50];
    char *filename = "./../data/tuiles_base_simplifiees.csv";   // chemin relatif a verifier (bizarre... pas le bon mais fonctionne) 
    
    if ((f = fopen(filename, "r")) != NULL) {
        charger_fichier_csv(filename);
        
        // test allocation de la pioche
        if (pioche == NULL) { perror("Erreur"); exit(EXIT_FAILURE); }

        for (int i = 0; i < 72; i++) {
            fgets(row, 50, f);      // recupere la ligne i du fichier csv
            char *paysage = strtok(row, ",");   // recupere un à un chaque mot de la ligne separee par une virgule
            int k = 0;      // pour le comptage du nombre de mot lu
            while (paysage != NULL) {   // tant qu'il y a des mots a lire sur la ligne
                // compare la premiere lettre du mot lu avec la lettre de la direction de la tuile
                if (k == 0) { assert(toupper(paysage[0]) == pioche[i].N); k++; }
                else if (k == 1) { assert(toupper(paysage[0]) == pioche[i].E); k++; }
                else if (k == 2) { assert(toupper(paysage[0]) == pioche[i].S); k++; }
                else if (k == 3) { assert(toupper(paysage[0]) == pioche[i].O); k++; }
                else if (k == 4) { assert(toupper(paysage[0]) == pioche[i].C); k++; }
                paysage = strtok(NULL, ",");    // lit le prochain mot de la ligne
            }

            // test les autres composantes de la tuile
            assert(pioche[i].i == i);
            assert(pioche[i].j == -1);
            assert(pioche[i].existe == false);
            assert(pioche[i].meeple.couleur == '\0');
            assert(pioche[i].meeple.emplacement == '\0');
        }
    } else {
        perror("Erreur");   // affiche l'erreur
        exit(EXIT_FAILURE);
    }
    printf("test_chargement_fichier_initialisation_pioche passé\n");
}


void test_initialiser_plateau() {
    initialiser_plateau();

    // test allocation du plateau
    if (plateau == NULL) { perror("Erreur"); exit(EXIT_FAILURE); }

    assert(tlplateau == 3);
    assert(tcplateau == 3);
    // test des valeurs du plateau initialise
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            // les directions sont nulles
            if (i != 1 || j != 1) {     // car la tuile "plateau[1][1]" a les valeurs de pioche[0]
                assert(plateau[i][j].N == '\0');
                assert(plateau[i][j].E == '\0');
                assert(plateau[i][j].S == '\0');
                assert(plateau[i][j].O == '\0');
                assert(plateau[i][j].C == '\0');

                assert(plateau[i][j].i == i);
                assert(plateau[i][j].j == j);
                assert(plateau[i][j].existe == false);
                assert(plateau[i][j].meeple.couleur == '\0');
                assert(plateau[i][j].meeple.emplacement == '\0');
            }
        }
    }

    // les valeurs de la premiere tuile de la pioche
    assert(plateau[1][1].N == 'R');
    assert(plateau[1][1].E == 'V');
    assert(plateau[1][1].S == 'R');
    assert(plateau[1][1].O == 'P');
    assert(plateau[1][1].C == 'R');

    assert(plateau[1][1].i == 1);
    assert(plateau[1][1].j == 1);
    assert(plateau[1][1].existe == true);
    assert(plateau[1][1].meeple.couleur == '\0');
    assert(plateau[1][1].meeple.emplacement == '\0');
    printf("test_initialiser_plateau passé\n");

}


void test_initialiser_joueur() {//ne marche plus depuis la maj de la fonction initialiser_joueur (joueur_1.couleur == joueur_2.couleur ne marche avec joueur test)
    printf("----- TEST INITIALISATION JOUEUR ----- \n");

    initialiser_joueur(&joueur_1,'J');
    assert(joueur_1.score == 0);
    assert(joueur_1.reserve == 7);
    assert(joueur_1.couleur != ' ' && joueur_1.couleur != '\0');  // test ne fonctionne pas lorsque qu'on entre double shift
    initialiser_joueur(&joueur_2,'V');
    assert(joueur_2.score == 0);
    assert(joueur_2.reserve == 7);
    assert(joueur_2.couleur != ' ' && joueur_1.couleur != '\0');

    printf("test_initialiser_joueur passé\n");

}


void test_initialiser() {   // je pense que ce test est inutile puisque l'on test les fonctions dans cette fonction independemment
    initialiser();
    test_chargement_fichier_initialisation_pioche();
    test_initialiser_plateau();
    //test_initialiser_joueur();
    printf("test_initialiser passé\n");

}


void test_continuite() {
    printf("----- TEST CONTINUITE ----- \n");

    initialiser();  // pour initialiser le plateau puis l'utiliser

    Tuile test_tuile_1;
    test_tuile_1.N = 'P';
    test_tuile_1.E = 'P';
    test_tuile_1.S = 'P';
    test_tuile_1.O = 'P';
    test_tuile_1.C = 'A';
    test_tuile_1.i = 1;
    test_tuile_1.j = 2;

    // echec => 0
    assert(verifier_continuite(test_tuile_1) == 0);

    Tuile test_tuile_2;
    test_tuile_2.N = 'V';
    test_tuile_2.E = 'P';
    test_tuile_2.S = 'P';
    test_tuile_2.O = 'V';
    test_tuile_2.C = 'V';
    test_tuile_2.i = 1;
    test_tuile_2.j = 2;

    // succes => 1
    assert(verifier_continuite(test_tuile_2) == 1);

    liberer_plateau();
    printf("test_continuite passé\n");
}


void test_etendre_plateau() {
    printf("----- TEST ETENDRE PLATEAU ----- \n");

    initialiser();      // pour initialiser le plateau puis l'utiliser
    assert(tlplateau == 3);
    assert(tcplateau == 3);
    int atligne = tlplateau, atcolonne = tcplateau;     // ancienne taille du plateau

    char dir = 'E';     // Est
    etendre_plateau(dir);
    
    if (dir == 'N' || dir == 'S') { assert(tlplateau == atligne + 1); }
    else if (dir == 'E' || dir == 'O') { assert(tcplateau == atcolonne + 1); }

    liberer_plateau();
    printf("test_etendre_plateau passé\n");
}


void test_verifier_meeple() {
    char *filename = "./../data/plateaux_tests/plateau_test_2.csv";
    charger_fichier_csv_plateau(filename, &plateau, 5, 5);      // plateau test
    tlplateau = 5; tcplateau = 5;

    // placement des meeples
    plateau[0][1].meeple.emplacement = 'O';
    plateau[0][4].meeple.emplacement = 'C';
    plateau[1][4].meeple.emplacement = 'S';
    plateau[2][1].meeple.emplacement = 'N';
    plateau[3][1].meeple.emplacement = 'O';

    // succes => 1
    assert(verifier_meeple(plateau[3][2], 'C') == 1);
    // echec => 0
    assert(verifier_meeple(plateau[2][3], 'O') == 0);

    liberer_plateau();
    printf("test_verifier_meeple passé\n");
}


void test_verifier_zone_complete() {
    char *filename = "./../data/plateaux_tests/plateau_test_3.csv";
    charger_fichier_csv_plateau(filename, &plateau, 2, 2);      // plateau test
    tlplateau = 2; tcplateau = 2;

    // echec = zone incomplete => 0
    assert(verifier_zone_complete(plateau[1][0], 'C') == 0);
    assert(verifier_zone_complete(plateau[1][1], 'C') == 0);
    assert(verifier_zone_complete(plateau[0][0], 'N') == 0);
    // succes = zone complete => 1
    assert(plateau[0][1].existe);
    assert(plateau[0][0].existe);
    
    assert(verifier_zone_complete(plateau[0][1], 'O') == 1);

    // pour tester avec l'ABBAYE
    char *filename2 = "./../data/plateaux_tests/plateau_test_2.csv";
    charger_fichier_csv_plateau(filename2, &plateau, 5, 5);      // plateau test
    tlplateau = 5; tcplateau = 5;

    // echec = zone incomplete => 0 car il n'y a que deux tuiles autour de celle-ci
    assert(verifier_zone_complete(plateau[0][4], 'C') == 0);

    liberer_plateau();
    printf("test_verifier_zone_complete passé\n");
}

void charger_fichier_csv_test(char* nom,int taille) {
    char row[50];  // une ligne dans le fichier
    int col = 0;    // une colonne dans le fichier
    char dir[5] = {0};  // pour stocker la première lettres de chaque paysage

    FILE* f = fopen(nom, "r");
    pioche = (Tuile*)malloc(taille * sizeof(Tuile));    // 72 tuiles dans la pioche

    if (f) {
        for (int i = 0; i < taille; i++) {
            fgets(row, 50, f);      // recupere la ligne i du fichier csv
            char* paysage = strtok(row, ", "); // les colonnes sont séparées par virgule
            while(paysage){// parcours de la ligne mot par mot
                if(strcmp(paysage,"village")==0){
                    dir[col]='v';
                }
                else dir[col] = toupper(paysage[0]);      // lettre en majuscule
                paysage = strtok(NULL, ", ");
                col++;
            }

            // ajout de chaque direction dans la tuile i de la pioche
            pioche[i].N = dir[0];
            pioche[i].E = dir[1];
            pioche[i].S = dir[2];
            pioche[i].O = dir[3];
            pioche[i].C = dir[4];

            pioche[i].i = i;   // position dans la pioche
            pioche[i].j = -1;   // position sur le plateau
            pioche[i].existe = false;   // n'existe pas sur le plateau
            pioche[i].meeple.couleur = '\0';
            pioche[i].meeple.emplacement = '\0';

            nb_tuiles_restantes++;
            
            col = 0;    // réinitialise l'indice de la colonne lors du passage à la ligne suivante
        }
        fclose(f);
    } else { printf("f == NULL \n"); }

    
}

//initialise pioche et plateau
void initialiser_test(char *ftuiles,int taille) {
    //initialisation de la pioche
    charger_fichier_csv_test(ftuiles,taille);      // chargement du fichier tuiles.csv
    // initialisation du plateau
    initialiser_plateau();

    }

void test_verifier_zones_tuile() {
    char *filename = "./../data/plateaux_tests/plateau_test_3.csv";
    charger_fichier_csv_plateau(filename, &plateau, 2, 2);      // plateau test
    tlplateau = 2; tcplateau = 2;

    char *resultat_attendu = "N";   // il n'y a pas 'C' car la zone n'est pas complete
    char *resultat_obtenu = verifier_zones_tuile(plateau[1][1]);
    // verifier qu'il y a bien toutes les lettres appartenant a une zone complete
    for (int i = 0; i < 5; i++) {
        assert(resultat_obtenu[i] == resultat_attendu[i]);
    }
    
    free(resultat_obtenu);
    liberer_plateau();
    printf("test_verifier_zones_tuile passé\n");
}


void test_ajout_retrait_meeple() {
    char *filename = "./../data/plateaux_tests/plateau_test_1.csv";
    charger_fichier_csv_plateau(filename, &plateau, 5, 5);      // plateau test 1
    tlplateau = 5;
    tcplateau = 5;

    printf("----- TEST AJOUT RETRAIT MEEPLE ----- \n");

    // initialisation des 2 joueurs
    initialiser_joueur(&joueur_1,'J');      // Jaune
    initialiser_joueur(&joueur_2,'V');      // Vert

    assert(joueur_1.reserve == 7);
    assert(joueur_2.reserve == 7);

    // ajout de 2 meeples des deux joueurs
    ajouter_meeple(&plateau[0][4], 'C', 'J');
    assert(plateau[0][4].meeple.emplacement == 'C');
    assert(plateau[0][4].meeple.couleur == 'J');
    assert(joueur_1.reserve == 6);

    ajouter_meeple(&plateau[2][1], 'N', 'V');
    assert(plateau[2][1].meeple.emplacement == 'N');
    assert(plateau[2][1].meeple.couleur == 'V');
    assert(joueur_2.reserve == 6);

    // retrait de 2 meeples des deux joueurs
    retirer_meeple(&plateau[0][4]);
    assert(plateau[0][4].meeple.emplacement == '\0');
    assert(plateau[0][4].meeple.couleur == '\0');
    assert(joueur_1.reserve == 7);

    retirer_meeple(&plateau[2][1]);
    assert(plateau[2][1].meeple.emplacement == '\0');
    assert(plateau[2][1].meeple.couleur == '\0');
    assert(joueur_2.reserve == 7);

    liberer_plateau();
}


void test_zone_points() {
    printf("----- TEST ZONE POINTS ----- \n");

    char *filename1 = "./../data/plateaux_tests/plateau_test_3.csv";
    charger_fichier_csv_plateau(filename1, &plateau, 2, 2);      // plateau test
    tlplateau = 2; tcplateau = 2;

    // pour plateau[0][1], payasge type ville, zone complete => res = 6
    assert(zone_points(plateau[0][1], 'O') == 6);

    liberer_plateau();

    // pour tester avec l'ABBAYE
    char *filename2 = "./../data/plateaux_tests/plateau_test_2.csv";
    charger_fichier_csv_plateau(filename2, &plateau, 5, 5);      // plateau test
    tlplateau = 5; tcplateau = 5;

    // pour plateau[0][4], payasge type abbaye, zone complete => res = 4
    assert(zone_points(plateau[0][4], 'C') == 4);

    liberer_plateau();

}


void test_nombre_de_meeples() {
    printf("----- TEST NOMBRE DE MEEPLES ----- \n");

    char *filename1 = "./../data/plateaux_tests/plateau_test_3.csv";
    charger_fichier_csv_plateau(filename1, &plateau, 2, 2);      // plateau test
    tlplateau = 2; tcplateau = 2;

    // initialisation des joueurs
    initialiser_joueur(&joueur_1,'J');
    initialiser_joueur(&joueur_2,'V');

    // placement des meeples
    // zone 'Route'
    plateau[0][1].meeple.emplacement = 'S';
    plateau[0][1].meeple.couleur = 'V';     // joueur_2

    // zone 'Ville'
    plateau[0][0].meeple.emplacement = 'S';
    plateau[0][0].meeple.couleur = 'J';     // joueur_1
    plateau[1][1].meeple.emplacement = 'O';
    plateau[1][1].meeple.couleur = 'V';     // joueur_2

    int *tab1 = compter_meeples_zone(plateau[0][1], 'S');      // tab[0] = 0 et tab[1] = 1
    printf("tab1[0] : %d - tab1[1] : %d \n", tab1[0], tab1[1]);
    // assert(tab1[0] == 0 && tab1[1] == 1);
    int *tab2 = compter_meeples_zone(plateau[1][0], 'E');      // tab[0] = 1 et tab[1] = 1
    assert(tab2[0] == 1 && tab2[1] == 1);

    liberer_plateau();
}


void test_affichage_tuile(){
    Tuile t;
    t.N = 'V';
    t.E = 'R';
    t.S = 'R';
    t.O = 'v';
    t.C = 'M';

    t.i = 0;
    t.j = 0;
    t.existe = false;
    t.meeple.couleur = '\0';
    t.meeple.emplacement = '\0';
    afficher_tuile(t);
}

void test_debut_partie(){;
    system("clear");
    initialiser();
    
    Tuile* t=&plateau[1][1];
    while(nb_tuiles_restantes&&t->existe){
        changer_joueur_actif();
        afficher_haut_interface(0,0);
        printf("taille interface: %d %d\n",terminal_rows,terminal_cols);
        assert(t->existe);
        t=placer_tuile();
        placer_meeple(t);
        evaluer_zone(t);
        afficher_texte_colore("Appuyez sur entrée pour continuer",'W','W');
        while(getchar()!='\n'); //attendre entrée
    }
    printf("arret");
    evaluation_fin_partie();
}

int main(void) {
    //srand(time(NULL));
    test_chargement_fichier_plateau();
    test_chargement_fichier_initialisation_pioche();
    test_initialiser_plateau();
    test_initialiser_joueur();//ne fonctionne plus vu qu'il rajoute un joueur_test alors que les fonctions se basent uniquement sur joueur_1 et joueur_2
    test_initialiser();
    test_continuite();
    test_etendre_plateau();
    test_verifier_meeple();
    test_verifier_zone_complete();
    test_verifier_zones_tuile();
    test_ajout_retrait_meeple();
    test_zone_points();
    test_affichage_tuile();
    test_debut_partie();
    return 0;
}