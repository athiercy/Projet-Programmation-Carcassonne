#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "elements_jeu.h"
#include "lecture_csv.h"
#include "actions_principales.h"
#include "actions_fonctionnement.h"


void test_chargement_fichier_plateau() {
    Tuile **plateau_test;
    char *filename = "./../data/plateaux_tests/plateau_test_1.csv";
    charger_fichier_csv_plateau(filename, &plateau_test, 5, 5);

    for (int i = 0; i < 1; i++) {
        for (int j = 0; j < 2; j++) {
            printf("plateau_test[%d][%d].%c : %c \n", i, j, 'N', plateau_test[i][j].N);
            printf("plateau_test[%d][%d].%c : %c \n", i, j, 'E', plateau_test[i][j].E);
            printf("plateau_test[%d][%d].%c : %c \n", i, j, 'S', plateau_test[i][j].S);
            printf("plateau_test[%d][%d].%c : %c \n", i, j, 'O', plateau_test[i][j].O);
            printf("plateau_test[%d][%d].%c : %c \n", i, j, 'C', plateau_test[i][j].C);
            printf("plateau_test[%d][%d].%c : %d \n", i, j, 'i', plateau_test[i][j].i);
            printf("plateau_test[%d][%d].%c : %d \n", i, j, 'j', plateau_test[i][j].j);
            printf("plateau_test[%d][%d].%s : %d \n", i, j, "existe", plateau_test[i][j].existe);
            printf("------------------------------------------------ \n");
        }
    }
}


void test_chargement_fichier() {
    char *filename = "./../data/tuiles_base_simplifiees.csv";   // chemin relatif a verifier (bizarre... pas le bon mais fonctionne) 
    charger_fichier_csv(filename);

    for (int i = 0; i < 2; i++) {
        printf("pioche[%d].%c : %c \n", i, 'N', pioche[i].N);
        printf("pioche[%d].%c : %c \n", i, 'E', pioche[i].E);
        printf("pioche[%d].%c : %c \n", i, 'S', pioche[i].S);
        printf("pioche[%d].%c : %c \n", i, 'O', pioche[i].O);
        printf("pioche[%d].%c : %c \n", i, 'C', pioche[i].C);
        printf("pioche[%d].%c : %d \n", i, 'i', pioche[1].i);
        printf("pioche[%d].%c : %d \n", i, 'j', pioche[1].j);
        printf("pioche[%d].%s : %d \n", i, "existe", pioche[1].existe);
        printf("------------------------------------------------ \n");
    }
}


void test_initialiser() {
    initialiser();

    printf("plateau[1][1].%c : %c \n", 'N', plateau[1][1].N);
    printf("plateau[1][1].%c : %c \n", 'E', plateau[1][1].E);
    printf("plateau[1][1].%c : %c \n", 'S', plateau[1][1].S);
    printf("plateau[1][1].%c : %c \n", 'O', plateau[1][1].O);
    printf("plateau[1][1].%c : %c \n", 'C', plateau[1][1].C);
    printf("plateau[1][1].%c : %d \n", 'i', plateau[1][1].i);
    printf("plateau[1][1].%c : %d \n", 'j', plateau[1][1].j);
    printf("plateau[1][1].%s : %d \n", "existe", plateau[1][1].existe);
    printf("\n");
    printf("Joueur 1          |   Joueur 2 \n");
    printf("Score : %d        |   Score : %d \n", joueur_1.score, joueur_2.score);
    printf("Reserve : %d      |   Reserve : %d \n", joueur_1.reserve, joueur_2.reserve);
    printf("Couleur : %c      |   Couleur : %c \n", joueur_1.couleur, joueur_2.couleur);
}


void test_continuite() {
    initialiser();  // pour initialiser le plateau puis l'utiliser

    Tuile test_tuile_1;
    test_tuile_1.N = 'P';
    test_tuile_1.E = 'P';
    test_tuile_1.S = 'P';
    test_tuile_1.O = 'P';
    test_tuile_1.C = 'A';
    test_tuile_1.i = 1;
    test_tuile_1.j = 2;

    int check_1 = verifier_continuite(test_tuile_1);    // erreur -> 0
    printf("Check continuite (erreur) : %d \n", check_1);

    Tuile test_tuile_2;
    test_tuile_2.N = 'V';
    test_tuile_2.E = 'P';
    test_tuile_2.S = 'P';
    test_tuile_2.O = 'V';
    test_tuile_2.C = 'V';
    test_tuile_2.i = 1;
    test_tuile_2.j = 2;

    int check_2 = verifier_continuite(test_tuile_2);    // succes -> 1
    printf("Check continuite (succes) : %d \n", check_2);
}


void test_etendre_plateau() {
    initialiser();
    char dir = 'E';     // Est
    etendre_plateau(dir);
}


void test_verifier_meeple() {
    char *filename = "./../data/plateaux_tests/plateau_test_1.csv";
    charger_fichier_csv_plateau(filename, &plateau, 5, 5);      // plateau test

    // placement des meeples
    plateau[0][1].meeple.emplacement = 'O';
    plateau[0][4].meeple.emplacement = 'C';
    plateau[1][4].meeple.emplacement = 'S';
    plateau[2][1].meeple.emplacement = 'N';
    plateau[3][1].meeple.emplacement = 'O';

    int scheck = verifier_meeple(plateau[3][2], 'C');    // succes -> 1
    printf("Check : %d \n", scheck);

    int fcheck = verifier_meeple(plateau[2][3], 'O');    // echec -> 0
    printf("Check : %d \n", fcheck);
}


int main(void) {
    // test_chargement_fichier();
    // printf("\n");
    // printf("\n");
    // test_initialiser();
    // printf("\n");
    // printf("\n");
    // test_continuite();
    // printf("\n");
    // printf("\n");
    // test_etendre_plateau();
    // printf("\n");
    // printf("\n");
    test_verifier_meeple();
    return 0;
}