# Rapport d'analyse | avant le 06/03/2026
*Projet de programmation - Jeu Carcassonne - VELIA Christine et THIERCY Ariane*

## Sommaire
1. [Définition du projet](#définition-du-projet)
2. [Analyse des besoins et faisabilité](#analyse-des-besoins-et-faisabilité)
    1. [Règles du jeu](#règles-du-jeu)
    2. [Liste des besoins](#liste-des-besoins)
3. [Spécifications](#spécifications)
    1. [Solutions apportées aux besoins](#solutions-apportées-aux-besoins)
    2. [Cahier des charges](#cahier-des-charges)
    3. [Solutions apportées au cahier des charges](#solutions-apportées-au-cahier-des-charges)
4. [Conception architecturale](#conception-architecturale)
    1. [Défintiion de l'architecture](#définition-de-larchitecture)
    2. [Liste des composants du programme](#liste-des-composants-du-programme)
        1. [Arborescence du projet](#arborescence-du-projet)
        2. [Description des fichiers](#description-des-fichiers)
5. [Conception détaillée](#conception-détaillée)
    1. [Méthode d'implémentation des composants](#méthode-dimplémentation-des-composants)
        1. [lecture_csv.c](#lecture_csvc)
        2. [elements_jeu.h](#elements_jeuh)
        3. [interface.c](#interfacec)
        4. [actions_principales.c](#actions_principalesc)
        5. [actions_fonctionnement.c](#actions_fonctionnementc)

<br>
<br>
<br>
<br>

## Définition du projet
Ce projet a pour objectif de reproduire le jeu Carcassonne en C. Son développement commence en février 2026 et finit en avril de la même année. 
–rajouter liens github et coordonnées de contact (@ mail)

<br>
<br>
<br>
<br>

## Analyse des besoins et faisabilité 

### Règles du jeu
#### Contenu de la boite
- plateau de score
- 5*8 (40) meeples (jaune, rouge, vert, bleu, noir), aussi appellés partisans
- 5*1 abbés (non implémenté)
- 84 tuiles
  - 12 rivières (non implémenté, verso foncé)
  - 1 tuile de départ (verso foncé)

#### Configuration de départ
- Tuile de départ placé au centre
- Plusieurs piles, face cachée (pour faciliter l'accès aux tuiles, pas une par joueur)
- plateau de score (à disposer au bord). Placer un meeple de chaque sur la case 0.
- Réserve personnelle de chaque joueur
  - 7 meeples d’une couleur au choix (jaune, rouge, vert, bleu, noir) \[je pense 8 meeples dans la version web]
    - > Conseil : toujours garder au moins un meeple dans la réserve
- Le premier joueur est au choix, puis la partie se déroule en sens horaire.

#### Réalisation des actions lors d’un tour
- Placement d’une tuile
  - Possibilité de changer l’orientation de la tuile (rotation vers la droite ou la gauche)
  - > Contrainte : la tuile doit continuer l’illustration de la ou les tuiles déjà placées
  - Si il n’est pas possible de placer la tuile, remettre la tuile dans la boite et en piocher une nouvelle
- Pose d’un meeple sur la tuile (optionnel)
  - Choix de placement : sur la ville, sur la route, sur l’abbaye
  - Nomination des meeples selon les tuiles :
    - Voleur = sur une route
    - Chevalier = dans une ville
    - Moine = dans une abbaye
  - > Contrainte : un meeple ne peut être placé que s’il n’y a pas d’autre meeple sur la route ou dans la ville

#### Évaluation d’une zone
- un joueur peut gagner des points quand il possède au moins 1 meeple dans la structure
- Complétée lorsque:
  - Route : extrémités reliées à un village,une ville ou une abbaye, ou formant une boucle.
  - Ville : entourée de murs et sans trous
  - Abbaye : entourée de 8 tuiles
- Gains de points par tuile
  - Route : 1 pt
  - Ville : 2pt + 2pt par blason
  - Abbaye : 1pt pour l’abbaye + 1 pt par voisin (9pts)
  - Plusieurs meeples dans une même zone
    - Cas plusieurs joueurs impliqués dans l’évaluation d’une même zone complétée : la totalité des points est attribuée au joueur qui possède le plus de meeples dans cette zone (route ou ville)
    - Cas plusieurs joueurs possèdent le même nombre de meeples dans une telle zone : chacun de ces joueurs marque la totalité des points
  - Après chaque évaluation, remettre le meeple avec lesquels des points ont été gagnés dans la réserve
  - Avancer le meeple du plateau de score du nombre de points gagnés (si + de 50 pts, coucher le meeple)
  - remettre en réserve les meeples (seulement ceux évalués) des tuiles complétées

#### Fin de la partie
- Évaluation finale (à la fin de la partie)
- Chaque route incomplète rapporte 1 point / tuile
- Chaque ville incomplète rapporte 1 point / tuile + 1 point / blason
- Chaque abbaye incomplète rapporte 1 point + 1 point / tuile adjacente
- A la fin du tour du joueur qui place la dernière tuile
- Le vainqueur est le joueur ayant marqué le plus de points

<br>
<br>

### Liste des besoins
* Caractérisation d'une tuile (fichier -> tuiles.csv)
  * Type de paysage dans chaque direction (Nord, Est, Sud, Ouest, Centre)
  * Définition du type de structure de données à utiliser
* Caractérisation d'un plateau
  * Définition du type de structure de données à utiliser
* Caractérisation d’un meeple
  * Définition de la représentation d’un meeple
* Caractérisation de la réserve de meeples
* Caractérisation du déroulement d’une partie
  * Distinction entre les différentes périodes du jeu
    * Initialisation de la configuration de départ
    * Actions du jeu
    * Finalisation, vérification finale
* Caractérisation d’une zone


<br>
<br>
<br>
<br>

## Spécifications
### Solutions apportées aux besoins
* Caractérisation d’une tuile (fichier \-\> tuiles.csv)  
  * Pour caractériser une tuile nous avons choisi d’utiliser comme type de structures de données une ‘structure’ contenant les éléments de direction qui sont de type ‘char’ et un meeple qui est de type ‘structure’.  
  * La raison est que nous avons besoin de regrouper des informations qui caractérisent une tuile, telles que les différentes directions et la présence ou non d’un meeple.  
* Caractérisation d’un plateau  
  * Pour définir un plateau nous avons choisi d’utiliser comme type de structures de données un tableau 2D d’une structure de tuile.  
  * La raison est que nous avons besoin d’un tableau 2D avec chaque case représentant une tuile.  
* Caractérisation d’un meeple  
  * Pour caractériser un meeple nous avons choisi d’utiliser comme type de structures de données une ‘structure’ contenant la couleur du meeple et la direction où le meeple sera posé.  
  * La raison est la même que pour la caractérisation d’une tuile.  
* Caractérisation de la réserve de meeples  
  * Pour définir une réserve de meeples nous avons choisi d’utiliser comme type de structures un tableau 1D d’une structure de meeple.  
* Caractérisation du déroulement d’une partie  
  * Distinction entre les différentes périodes du jeu  
    * initialisation de la configuration de départ  
    * actions du jeu  
    * finalisation, vérification finale  
* Caractérisation d’une zone

<br>
<br>

### Cahier des charges
* Initialiser la configuration de départ  
  * Placer la tuile centrale  
    * Afficher le nombre de meeples pour chaque joueur (7 au départ)  
    * Choisir une couleur pour le meeple  
    * Définir la pile de tuile (pioche)  
* Réalisation des actions possibles lors d’un tour d’une partie:  
  * Piocher une tuile dans une pile et la voir  
    * > Contrainte : il faut qu’on ait la possibilité de remettre la tuile dans la pioche  
  * Placer d’une tuile sur le plateau  
    * > Contrainte : la tuile doit continuer l’illustration de la ou les tuiles déjà placées  
    * Avoir la possibilité de changer l’orientation d’une tuile  
  * Poser un meeple sur une zone de la tuile  
    * > Contrainte : un meeple ne peut être placé que s’il n’y a pas d’autre meeple sur la section d’une route ou dans la ville  
    * Vérifier qu’il n’y ait pas d’autres meeples sur une zone.  
  * Évaluer une zone  
    * Gérer le cas de plusieurs meeples dans une zone  
    * Remettre les meeples dans la réserve à la fin d’une évaluation  
    * Repérer les zones complétées  
      * Reconnaître une zone  
* Suivre l’évolution du paysage  
* Compter le nombre de points/tuile gagnés pour chaque joueur  
  * Afficher le nombre de points  
* Actualiser la réserve des meeples  
* Attribuer les points  
* Terminer la partie lorsque le joueur pioche la dernière tuile dans la pile  
* Faire une évaluation finale

<br>
<br>

### Solutions apportées au cahier des charges
* Initialiser la configuration de départ  
  * Placer la tuile centrale   
    * Définition du plateau de tuile  
    * Détermination de la taille du plateau pour localiser le centre du plateau ou afficher la tuile initiale au centre de l’écran  
    * Chargement du fichier csv  
      * La tuile initiale est la première tuile du fichier .csv  
  * Afficher le nombre de meeples pour chaque joueur (7 au départ)  
    * Caractérisation d’un meeple par la première lettre des couleurs disponibles  
  * Choisir une couleur pour le meeple  
    * Lecture du choix de la couleur par joueur  
  * Définir la pile de tuile (pioche)  
    * Utilisation d’un tableau 1D de pointeurs vers une tuile de la pioche  
    * Définition d’une tuile  
      * Utilisation d’une structure dans laquelle on connaît le type de paysage dans les différentes directions (N, E, S, O et Centre)  
* Réaliser les trois actions principales:  
  * Piocher une tuile dans une pile et la voir  
    * Génération d’une tuile aléatoirement (comme dans la version web)  
    * Remise d’une tuile dans la pioche  
      * Choix de prendre une nouvelle tuile (génération aléatoire)  
    * Affichage d’une tuile tirée aléatoirement  
      * Affichage de chaque direction de la tuile  
  * Placer une tuile sur le plateau  
    * Lecture des coordonnées d’une case  
    * Modification du plateau (mise à jour)  
    * Changer l’orientation d’une tuile  
      * Rotation vers la droite des directions d’une tuile  
    * Confirmer le placement d’une tuile (si on considère que l’on peut changer l’emplacement de la tuile durant un tour, comme dans la version web)  
      * Lecture d’une confirmation du placement  
    * Vérifier la continuité de l’illustration des tuiles déjà placées avec celle qui vient d’être placée  
      * Comparaison du type de paysage pour une direction d’une tuile avec le type de paysage pour une direction opposée d’une autre tuile adjacente  
      * Comment savoir si l’illustration formée est la bonne ?  
        * Connaître l’illustration finale pour déterminer la continuation  
  * Poser un meeple sur une zone de la tuile  
    * Vérifier qu’il n’y ait pas d’autres meeples sur une zone. Sachant que pour l’instant on fait une version sans graphique.  
      * Comptage du nombre de meeples dans une zone  
    * (Coloration du morceau de tuile correspondant à l’endroit où le joueur veut poser son meeple)  
    * Ajout du meeple sur la tuile  
  * Évaluer une zone  
    * (Utilisation du principe du voisinage de Moore ???)  
    * (Comptage du nombre de tuiles appartenant au voisinage de Moore d’une tuile spécifique)  
    * Comparaison du type de paysage de tuilei et d’une tuile spécifique  
    * Gérer le cas de plusieurs meeples dans une zone  
      * Comptage du nombre de meeples dans une zone  
    * Remettre les meeples dans la réserve à la fin d’une évaluation  
      * (voir “actualisation de la réserve de meeples”)
    * Repérer les zones complétées  
      * Parcours du plateau  
      * Reconnaître une zone  
        * \[...\]  
      * Analyser toutes les directions d’une tuile  
        * Pour une route: repérage d’une suite linéaire d’informations ‘route’ dont le début et la fin de cette ligne soit un village, une ville ou une abbaye (cas particulier d’une boucle)  
        * Pour une ville: repérage d’un groupement d’informations ‘ville’ (le type de paysage sur la tuile peut être ‘blason’ ou ‘ville’)  
          * algorithme:  
          * partir de la tuile placée  
          * **décider dans quelle direction partir**   
            * vérifier que le centre est une ville  
            * regarder dans quelles directions il y a aussi des villes  
            * aller dans toutes les tuiles connectées (  
* Suivre l’évolution du paysage  
  * Affichage du plateau de tuiles  
  * Comptage du nombre de tuiles restantes dans la pile  
  * Mise à jour du plateau à chaque tour  
* Compter le nombre de points/tuile pour chaque joueur  
  * Afficher le nombre de points   
* Actualiser la réserve des meeples  
  * Savoir si le joueur décide de poser un meeple ou non.   
    * Si oui, décrémentation du nombre de meeples.  
  * Incrémentation du nombre de meeples, lors de la récupération d’un meeple  
  * Vérification d’avoir toujours au moins un meeple dans la réserve  
* Attribuer les points  
  * Joueur par joueur, comptage des points/tuile puis addition du nombre de points gagnés avec le nombre de points actuelle  
  * Parcours du plateau  
  * Comptage des meeples  
    * Détecter quel meeple appartient à quel joueur  
  * Vérification du type de zone  
* Terminer la partie  
  * Comptage du nombre de tuiles restantes dans la pile. S' il reste 0 tuile dans la pile, la partie est terminée.  
* Faire une évaluation finale  
* \[...\]

<br>
<br>
<br>
<br>

## Conception architecturale
### Définition de l'architecture

<br>
<br>

### Liste des composants du programme
#### Arborescence du projet
```
mon_projet/
|--- src/
|     |--- modele/
|     |       lecture_csv.c
|     |--- vue/
|     |       interface.c
|     |--- controleur/
|             actions_principales.c
|             actions_fonctionnement.c
|          jeu_carcassonne.c
|--- include/
|         lecture_csv.h  
|         elements_jeu.h  
|         interface.h  
|         actions_principales.h  
|         actions_fonctionnement.h
|--- bin/
|         jeu_carcassonne.exe
|--- obj/
|         lecture_csv.o  
|         elements_jeu.o 
|         interface.o  
|         actions_principales.o  
|         actions_fonctionnement.o
|         jeu_carcassonne.o
|--- lib/
|--- data/
          tuiles.csv
     Makefile
```

#### Description des fichiers
* Fichier ‘lecture\_csv’  
    * Pour gérer l’ouverture du fichier des tuiles  
* Fichier ‘elements\_jeu’  
    * Ce fichier va regrouper toutes les structures de données représentant les éléments qui composent le jeu.
    Ces éléments sont le plateau, la tuile, le meeple, la pioche et la réserve de meeples.
* Fichier ‘interface’
    * Ce fichier va regrouper toutes les fonctions permettant de manipuler l'interface visuelle du jeu.
    On retrouvera des fonctions telles que les affichages et les mises à jour.   
* Fichier ‘actions\_principales’
    * Ce fichier va regrouper toutes les fonctions permettant à l'utilisateur d'effectuer des actions dans le jeu.
    On retrouvera des fonctions telles que le placement de tuile, la pose d'un meeple (et l'évaluation d'une zone ???).
* Fichier \'actions\_fonctionnement\'
    * Ce fichier va regrouper toutes les fonctions contribuant au fonctionnement du déroulement d'une partie et du programme.
    Ces fonctions peuvent servir à d'autres fonctions dans le programme.
* **Fichier finale :** jeu\_carcassonne.c
    * Ce fichier contiendra la fonction principale et donc l'exécution du jeu.

<br>
<br>
<br>
<br>

## Conception détaillée
### Méthode d’implémentation des composants
#### lecture\_csv.c
* Fonctions
    ```C
    void charger_fichier_csv(
        /*
            Fonction : charge un fichier .csv
            Paramètres :
                filename : [char*] -> le nom du fichier
            Retour : rien
        */
    )
    ```
    * Méthode  
        * \[expliquer comment faire\]

---

#### elements\_jeu.h
* Structures de données
    * Meeple
        ```C
        struct meeple {
            char couleur[100], emplacement[100];
            // couleur : J(aune), R(ouge), V(ert), B(leu), N(oir)
            // emplacement : sa position sur une tuile
        };
        ```
    * Tuile
        ```C
        struct tuile {
            char N[100], E[100], S[100], O[100], C[100];
            struct meeple meeple;
            // N, E, S, O, C : type de paysage dans chaque direction d'une tuile
            // meeple : le meeple placé sur cette tuile
        };
        ``` 
    * Plateau
        ```C
        struct tuile **plateau;     // un tableau 2D de tuile
        ```
    * Réserve de meeples
        ```C
        struct meeple reserve;      // un tableau 1D de meeple
        ```
    * Pioche
        ```C
        struct tuile *pioche;   // un tableau 1D de tuile
        ```

---

#### interface.c
* Fonctions
    ```C
    void afficher_plateau() {
        /* 
            Fonction : affiche le plateau
            Paramètres :
                plateau : [struct tuile**] -> le plateau
                n : [int] -> la taille du plateau
            Retour : rien  
        */
    }
    ```

    ```C
    void mettre_a_jour_plateau() {
        /* 
            Fonction : met à jour le plateau
            Paramètres :
                plateau : [struct tuile**] -> le plateau
                n : [int] -> la taille du plateau
            Retour : rien
        */
    }
    ```

    ```C
    void afficher_tuile() {
        /* 
            Fonction : affiche une tuile
            Paramètres :
                tuile : [struct tuile] -> la tuile
            Retour : rien
        */
    }
    ```

    ```C
    void afficher_regles() {
        /* 
            Fonction : affiche les règles du jeu
            Paramètres : aucun
            Retour : rien
        */
    }
    ```

---

#### actions\_principales.c
* Fonctions
  * Déroulement de la partie
    ```C
    void initialiser() {
      /*
        Fonction : initialise une partie
        Paramètres : aucun
        Retour : rien
      */
    }
    ```

    ```C
    void jouer() {
      /*
        Fonction : permet de jouer une partie
        Paramètres : aucun
        Retour : rien
      */
    }
    ```

    ```C
    void evaluer() {
      /*
        Fonction : réalise l'évaluation finale (avant la fin du jeu)
        Paramètres : aucun
        Retour : rien
      */
    }
    ```
  * Actions possibles
    ```C
    struct tuile piocher_tuile() {
      /*
        Fonction : permet à l'utilisateur de piocher une tuile
        Paramètres : aucun
        Retour : [struct tuile] une tuile
      */
    }
    ```
    
    ```C
    void placer_tuile() {
      /*
        Fonction : place une tuile sur le plateau
        Paramètres :
          tuile : [struct tuile] -> une tuile
        Retour : rien
      */
    }
    ```

    ```C
    void poser_meeple() {
      /*
        Fonction : pose un meeple sur le plateau
        Paramètres :
          meeple : [struct meeple] -> un meeple
        Retour : rien
      */
    }
    ```

    ```C
    void evaluer_zone() {
      /*
        Fonction : évalue une zone
        Paramètres : aucun
        Retour : rien
      */
    }
    ```

---

#### actions\_fonctionnement.c
* Fonctions
    ```C
    struct tuile generer_tuile_aleatoire() {
      /*
        Fonction : génère une tuile aléatoirement
        Paramètres : aucun
        Retour : [struct tuile] -> une tuile
      */
    }
    ```

    ```C
    void orienter_tuile() {
      /*
        Fonction : change l'orientation d'une tuile
        Paramètres :
          tuile : [struct tuile] -> une tuile
        Retour : rien
      */
    }
    ```

    ```C
    int verifier_contuinite_illustration() {
      /*
        Fonction : vérifie si un tuile placée continue l'illustration d'une tuile déjà placée
        Paramètres :
          tuile : [struct tuile] -> une tuile
          plateau : [struct tuile**] -> le plateau
        Retour : [int] -> 1 si oui, 0 sinon
      */
    }
    ```

    ```C
    int verifier_nombre_meeple_dans_zone() {
      /*
        Fonction : compte le nombre de meeples dans une zone
        Paramètres : aucun
        Retour : [int] -> le nombre de meeples
      */
    }
    ```

    ```C
    int est_complete() {
      /*
        Fonction : vérifie si une zone est complète
        Paramètres : [...]
        Retour : [int] -> 1 si oui, 0 sinon 
      */
    }
    ```

    ```C
    int route_complete() {}
    ```
    
    ```C
    int ville_complete() {}
    ```
    
    ```C
    int abbaye_complete() {}
    ```