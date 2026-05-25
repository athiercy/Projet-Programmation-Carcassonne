#include <stdio.h>
#include <string.h>//strlen
#include <stdlib.h> //system


#include "elements_jeu.h"
#include "actions_fonctionnement.h"

/* --------------- DECLARATION DES VARIABLES GLOBALES ET MACROS --------------- */
/* ---------------------------------------------------------------------------- */

//OS
#ifdef _WIN32
    #include <windows.h> //nb colonnes et lignes sur windows
#else //linux
    #include <sys/ioctl.h>
    #include <unistd.h>
#endif

//couleurs affichage
#define DEFAUT "\033[0m"

//couleurs texte
#define NOIR  "\033[30m"
#define ROUGE "\033[31m"
#define JAUNE "\033[33m" 
#define VERT  "\033[32m" 
#define BLEU  "\033[34m" 
#define VIOLET  "\033[35m" //noir affiché en violet

//couleurs surligneur
#define SURLIGNE_ROUGE  "\033[41m"
#define SURLIGNE_JAUNE  "\033[43m"
#define SURLIGNE_VERT   "\033[42m"
#define SURLIGNE_BLEU   "\033[44m"
#define SURLIGNE_VIOLET "\033[45m"
#define SURLIGNE_BLANC  "\033[47m"

int terminal_rows,terminal_cols;

/* --------------------------- FONCTIONS UTILITAIRES --------------------------- */
/* ---------------------------------------------------------------------------- */

//renvoie le nombre de lignes et de colonnes du terminal selon l'OS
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
        terminal_cols=w.ws_col;
        terminal_rows=w.ws_row;
    #endif

}

//renvoie le nombre de chiffres dans un nombre
int nb_chiffres(int n){
    char buffer[4];
    sprintf(buffer, "%d", n);
    return strlen(buffer);
}

//colore le texte
//options : 'R' 'J' 'V' 'B' 'N' (+ 'W' pour surligner en blanc/ecrire en noir), 0 pour rien
void afficher_texte_colore(char* texte,char couleur, char surligne)
{
    char *c = "";
    char *s = "";

    // couleur texte
    switch (couleur){
        case 'R': c = ROUGE; break;
        case 'J': c = JAUNE; break;
        case 'V': c = VERT;  break;
        case 'B': c = BLEU;  break;
        case 'N': c = VIOLET;  break;//noir affiché en violet
        case 'W': c = NOIR;  break;
        default:  c = "";    break;
    }

    // surlignage optionnel
    switch (surligne){
        case 'R': s = SURLIGNE_ROUGE; break;
        case 'J': s = SURLIGNE_JAUNE; break;
        case 'V': s = SURLIGNE_VERT;  break;
        case 'B': s = SURLIGNE_BLEU;  break;
        case 'N': s = SURLIGNE_VIOLET;  break;
        case 'W': s = SURLIGNE_BLANC; break;
        default:  s = "";       break;
    }

    printf("%s%s%s%s", c, s, texte, DEFAUT);
}

//affiche un charactère du tableau, coloré s'il y a un meeple
void print_paysage(Tuile t,char direction){
    char paysage=*obtenir_direction(&t,direction);
    if(paysage=='\0'){printf(" ");}
    else if(t.meeple.couleur=='\0'||t.meeple.emplacement!=direction){printf("%c",paysage);}
    else {
        char paysage_string[2]= {paysage,'\0'};//transforme paysage en string
        afficher_texte_colore(paysage_string,t.meeple.couleur,0);
    }
}

//imprime " "*nb_espaces, utilisé pour centrer différents affichages 
void imprimer_espaces(int nb_espaces){
    for (int i = 0; i < nb_espaces; i++)
    {
        printf(" ");
    }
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
    int nb_colonnes_affichables=(int)(terminal_cols-2)/6;
    int nb_lignes_affichables=(int)(terminal_rows-1)/3;
    int colonnes_affichees;

    if (tcplateau > nb_colonnes_affichables)
        colonnes_affichees = nb_colonnes_affichables;
    else
        colonnes_affichees = tcplateau;

    int largeur_plateau = colonnes_affichees * 6 + 2;

    int nb_espaces = (terminal_cols - largeur_plateau) / 2;
    imprimer_espaces(nb_espaces); //centrer plateau

    printf("_|");
    for(int j=0;j<nb_colonnes_affichables&&y+j<tcplateau;j++){//1e ligne
        printf("_ %d _|",j);
    }
    printf("\n");
    for(int i=0;i<nb_lignes_affichables&&x+i<tlplateau;i++){

        imprimer_espaces(nb_espaces);

        printf(" |");
        for(int j=0;j<nb_colonnes_affichables&&y+j<tcplateau;j++){
            Tuile t=plateau[x+i][y+j];
            //(t.existe) ? printf("  %c  |",t.N) : printf("     |"); 
            printf("  ");
            print_paysage(t,'N');
            printf("  |");
        }
        printf("\n");

        imprimer_espaces(nb_espaces);

        printf("%d|",i);
        for(int j=0;j<nb_colonnes_affichables&&y+j<tcplateau;j++){
            Tuile t=plateau[x+i][y+j];
            //(t.existe) ? printf("%c %c %c|",t.O,t.C,t.E) : printf("     |");
            print_paysage(t,'O');
            printf(" ");
            print_paysage(t,'C');
            printf(" ");
            print_paysage(t,'E');
            printf("|");
        }
        printf("\n");

        imprimer_espaces(nb_espaces);

        printf("_|");
        for(int j=0;j<nb_colonnes_affichables&&y+j<tcplateau;j++){
            Tuile t=plateau[x+i][y+j];
            //(t.existe) ? printf("_ %c _|",t.S) : printf("_ _ _|");
            if(!t.existe){printf("_ _ _|");}
            else{
            printf("_ ");
            print_paysage(t,'S');
            printf(" _|");
            }
        }
        printf("\n");
        
    }
}

//affiche, centré sur le terminal et coloré selon les couleurs des joueurs
//JOUEUR 1  x pts                                       x pts JOUEUR 2
//reserve*meeples                                     reserve*meeples
void afficher_joueurs(){
    //premiere ligne
    (joueur_actif==&joueur_1)?
        afficher_texte_colore("JOUEUR 1",0,joueur_1.couleur) :
        printf("JOUEUR 1");
    printf("   %dpts",joueur_1.score);

    // terminal_cols-(8*2 (JOUEUR X)+6*2(   pts)+nb_chiffres(joueur_1.score)+nb_chiffres(joueur_2.score))
    int nb_espaces=terminal_cols-28-nb_chiffres(joueur_1.score)-nb_chiffres(joueur_2.score);
    for(int i=0;i<nb_espaces;i++){
        printf(" ");
    }
    printf("%dpts   ",joueur_2.score);
    (joueur_actif==&joueur_2)?
        afficher_texte_colore("JOUEUR 2",0,joueur_2.couleur) :
        printf("JOUEUR 2");
    
    printf("\n");

    //2e ligne
    char couleur[2] = {'\0'}; //mets joueur_x.couleur en string pour pouvoir la passer dans afficher_texte_colore
    couleur[0] = joueur_1.couleur;
    for (int i = 0; i < joueur_1.reserve; i++){
        afficher_texte_colore(couleur,joueur_1.couleur,0);
        printf(" ");
    }
    
    // terminal_cols-joueur_1.score*2 ("joueur_1.couleur ")
    nb_espaces=terminal_cols-joueur_1.reserve*2-joueur_2.reserve*2;
    imprimer_espaces(nb_espaces);


    couleur[0] = joueur_2.couleur;
    for (int i = 0; i < joueur_2.reserve; i++){   
        printf(" ");
        afficher_texte_colore(couleur,joueur_2.couleur,0);
        
    }

    printf("\n");
    
}

/* --------------------------- FONCTIONS PRINCIPALES --------------------------- */
/* ---------------------------------------------------------------------------- */

//initialise la taille du terminal, supprime tout le terminal précédent, afficher_joueurs, nb_tuiles_restantes, le plateau à partir de la case i j
void afficher_haut_interface(int i,int j){
    taille_terminal();
    system("clear");
    afficher_joueurs();
    printf("Nombre de tuiles restantes : %d\n",nb_tuiles_restantes);
    afficher_plateau(i,j);
}

//sert à afficher une tuile de la pioche (ne marche pas pour un affichage plateau)
void afficher_tuile(Tuile t){
    printf("          _ _ _ \n");
    printf("         |  %c  |\n",t.N);
    afficher_texte_colore("TUILE -> ",0,joueur_actif->couleur);
    printf("|%c %c %c|\n",t.O,t.C,t.E);
    printf("         |_ %c _|\n",t.S);
}

//affiche les règles du jeu dans le lecteur pdf par défaut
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

/*affiche les choix possibles selon le tour
placer_tuile : 1
poser un meeple :2
emplacement meeple:3*/
void afficher_choix(int i){
    if(i==1){
        printf("\nChoix spéciaux : nombres négatifs\n-1 pour tourner la tuile\n-2 pour repiocher\n-3 pour finir la partie\n-4 pour ouvrir l'aide\n-5 en cas d'erreur de coordonnées\n");
        afficher_texte_colore("Rentrer les coordonnées de la tuile (d'abord ligne, puis ENTREE,colonne,ENTREE)\n",'W','W');
    }
    if(i==2){
        printf("\nChoix spéciaux : nombres négatifs\n-1 pour ouvrir l'aide\n");
        afficher_texte_colore("Voulez vous placer un meeple\n1:OUI\n0:NON\n",'W','W');
    }
    if(i==3){
        printf("\n0 pour ouvrir l'aide\n");
        afficher_texte_colore("Indiquez l'emplacement sur lequel vous souhaitez placer le meeple (N,E,S,O,C)\n",'W','W');

    }
}

//affiche quelle zone rapporte des points, le nombre de points et le ou les joueurs qui ont gagné les points
void afficher_points(Tuile t, char emplacement, int points,int joueur)
{
    char paysage=*obtenir_direction(&t, emplacement);
    char *zone, *direction;;

    switch (paysage)
    {
        case 'V':
        case 'B':
            zone = "La ville";
            break;
        case 'R':
            zone = "La route";
            break;
        case 'A':
            zone = "L'abbaye";
            break;
        case 'P':
            zone = "Le pré";
            break;
    }
    switch (emplacement){
        case 'N':
            direction = "nord";
            break;
        case 'E':
            direction = "est";
            break;
        case 'S':
            direction = "sud";
            break;
        case 'O':
            direction = "ouest";
            break;
        case 'C':
            direction = "centre";
            break;
        default:
            direction = "";
            break;
    }
    printf("\n");
    if(paysage=='P')
        printf("%s %s de la tuile [%d,%d] a %d villes complètes: il donne %d points\n",zone, direction,t.i,t.j,(int)points/3, points);
    else
        printf("%s %s de la tuile [%d,%d] est complète : elle donne %d points\n",zone, direction,t.i,t.j, points);
    

    if(joueur==1||joueur==0){
        afficher_texte_colore("Joueur 1",0,joueur_1.couleur);
    }
    if(joueur==0){
        printf(" et ");
    }
    if(joueur==2||joueur==0){
        afficher_texte_colore("Joueur 2",0,joueur_2.couleur);
    }
    if(joueur==1||joueur==2){
        printf(" a + de meeples, il gagne les points \n");
    }
    if(joueur==0){
        printf("ont autant de de meeples, ils gagnent tous les deux les points (félicitations!) \n");
    }
        
    
}

//affiche les scores des 2 joueurs et qui a gagné
void afficher_fin_de_partie(){
    char texte[100];
    printf("\n");
    snprintf(texte, sizeof(texte),
         "Joueur 1 : %d pts\n",
         joueur_1.score);
    afficher_texte_colore(texte,0,joueur_1.couleur);//"Joueur 1 : %d pts"

    snprintf(texte, sizeof(texte),
         "Joueur 2 : %d pts\n",
         joueur_2.score);
    afficher_texte_colore(texte,0,joueur_2.couleur);//"Joueur 2 : %d pts"

    printf("\n");

    if(joueur_1.score>joueur_2.score){//Joueur 1 gagnant
        int score_gagnant=joueur_1.score-joueur_2.score;
        snprintf(texte, sizeof(texte),
         "Joueur 1 a gagné avec %d points de différence \n",
         score_gagnant);
        afficher_texte_colore(texte,0,joueur_1.couleur);
    }

    if(joueur_1.score<joueur_2.score){//Joueur 2 gagnant
        int score_gagnant=joueur_2.score-joueur_1.score;
        snprintf(texte, sizeof(texte),
         "Joueur 2 a gagné avec %d points de différence \n",
         score_gagnant);
        afficher_texte_colore(texte,0,joueur_2.couleur);
    }
    if(joueur_1.score==joueur_2.score){
        afficher_texte_colore("...Egalité?\n",'W','W');
    }
}