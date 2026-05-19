#include <stdio.h>
#include <stdlib.h> 

#ifdef _WIN32
    #include <windows.h> //nb colonnes et lignes sur windows
#else 
    #include <sys/ioctl.h>//linux
    #include <unistd.h>//linux
#endif

#include "interface.h"
#include "elements_jeu.h"

int terminal_rows,terminal_cols;


//sert à afficher une tuile de la pioche (ne marche pas pour un affichage plateau)
void afficher_tuile(Tuile t){
    printf(" _ _ _ \n");
    printf("|  %c  |\n",t.N);
    printf("|%c %c %c|\n",t.O,t.C,t.E);
    printf("|_ %c _|\n",t.S);
}

//affiche le plateau à partir de la case x,y
void afficher_plateau(int x,int y)
{
    /*
    largeur tableau en char: 1 (n° ligne)+1 (|)+nb_colonnes_affichées*6(%c %c %c|)
    nb_colonnes_affichées=int(terminal_cols/6)-2
    longueur tableau en char: 1 (n° colonne)+nb_lignes_affichées*3(%c%c%c)
    nb_lignes_affichées=int(terminal_rows/3)-1
    */
    int nb_colonnes_affichées=(int)(terminal_rows-2)/6;
    int nb_lignes_affichées=(int)(terminal_cols-1)/3;

    printf("_|");
    for(int j=0;j<nb_colonnes_affichées&&y+j<tcplateau;j++){//1e ligne
        printf("_ %d _|",j);
    }
    printf("\n");
    for(int i=0;i<(int)nb_lignes_affichées&&x+i<tlplateau;i++){
        printf(" |");
        for(int j=0;j<nb_colonnes_affichées&&y+j<tcplateau;j++){
            Tuile t=plateau[x+i][y+j];
            (t.existe) ? printf("  %c  |",t.N) : printf("     |"); 
        }
        printf("\n");

        printf("%d|",i);
        for(int j=0;j<nb_colonnes_affichées&&y+j<tcplateau;j++){
            Tuile t=plateau[x+i][y+j];
            (t.existe) ? printf("%c %c %c|",t.O,t.C,t.E) : printf("     |");
        }
        printf("\n");

        printf("_|");
        for(int j=0;j<nb_colonnes_affichées&&y+j<tcplateau;j++){
            Tuile t=plateau[x+i][y+j];
            (t.existe) ? printf("_ %c _|",t.S) : printf("_ _ _|");
        }
        printf("\n");
        
    }
}

void taille_terminal(){
    /*
    le code pour déterminer la taille des lignes et des colonnes est issu de stackoverflow
    https://stackoverflow.com/questions/23369503/get-size-of-terminal-window-rows-columns
    */
    #ifdef _WIN32
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
        terminal_cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        terminal_rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    #else 
        struct winsize w;
        ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
        terminal_cols=w.ws_row;
        terminal_rows=w.ws_col;
    #endif

}


//affiche le rapport d'analyse/aide dans le lecteur pdf par défaut
void afficher_aide()
{
    const char *nom="../../documentation/rapport_danalyse/rapport_danalyse.pdf";

    //selon l'os défini, change la commandeS
    #ifdef _WIN32
        char cmd[256];
        sprintf(cmd, "start %s", nom); //stocke start [nom] dans cmd
    #else
        char cmd[256];
        sprintf(cmd, "xdg-open %s", nom);
    #endif
        system(cmd);//envoie la bonne commande au système
}