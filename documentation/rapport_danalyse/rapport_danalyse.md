# Rapport d'analyse | avant le 06/03/2026
*Projet de programmation - Jeu Carcassonne - VELIA Christine et THIERCY Ariane*

<br>
  
## Sommaire
1. [Définition du projet](#définition-du-projet)
2. [Analyse des besoins et faisabilité](#analyse-des-besoins-et-faisabilité)
    1. [Règles du jeu](#règles-du-jeu)
    2. [Liste des besoins](#liste-des-besoins)
3. [Spécifications](#spécifications)
    1. [Solutions apportées aux besoins](#solutions-apportées-aux-besoins)
    2. [Cahier des charges](#cahier-des-charges--déroulement-complet-dune-partie)
    3. [Solutions apportées au cahier des charges](#solutions-apportées-au-cahier-des-charges)
4. [Conception architecturale](#conception-architecturale)
    1. [Défintiion de l'architecture](#définition-de-larchitecture)
      1. [Liste des composants du programme](#liste-des-composants-du-programme)
          1. [Arborescence du projet](#arborescence-du-projet)
      2. [Description des fichiers](#description-des-fichiers)
5. [Conception détaillée](#conception-détaillée)
    1. [Méthode d'implémentation des composants](#méthode-dimplémentation-des-composants)
        1. [lecture_csv.c](#lecture_csvc)
        2. [elements_jeu.h](#elements_jeuh)
        3. [interface.c](#interfacec)
        4. [actions_principales.c](#actions_principalesc)
        5. [actions_fonctionnement.c](#actions_fonctionnementc)
6. [Zones : Meeples et Complétion](#zones--meeples-et-complétion)
7. [Glossaire](#glossaire)




<div style="page-break-after:always">

  ## Définition du projet
  Ce projet a pour objectif de reproduire le jeu de plateau Carcassonne en C.  
  L’entièreté du projet est disponible sur [Github](https://github.com/Pilouli/Projet-Programmation-Carcassonne) et peut être téléchargé en utilisant cette commande :

      git clone [https://github.com/Pilouli/Projet-Programmation-Carcassonne.git](https://github.com/Pilouli/Projet-Programmation-Carcassonne.git)

  Ce projet est développé par [Christine Velia](mailto:christine.velia@etudiant.univ-perp.fr) et [Ariane Thiercy](mailto:ariane.thiercy@etudiant.univ-perp.fr), étudiantes de 2ème année en licence informatique à l’Université de Perpignan Via Domitia, en utilisant VS code.

  L’affichage se fera dans le terminal en exécutant un fichier jeu\_carcassonne.exe. Un affichage avec [raylib](https://www.raylib.com/) est considéré, mais dû à sa complexité il ne sera probablement pas implémenté à temps.

  Les images et informations dans ce rapport sont sur un projet en cours de développement et sont sujettes à changement.

</div>




<div style="page-break-after:always">

  ## Analyse des besoins et faisabilité 
  ### Règles du jeu
  #### Contenu de la boite
  - Plateau de score.
  - 5*8 (40) meeples (jaune, rouge, vert, bleu, noir), aussi appellés partisans.
  - 84 tuiles :
    - 71 paysages.
    - 1 tuile de départ (verso foncé).

  #### Configuration de départ
  - Tuile de départ placé au centre.
  - Plusieurs piles, face cachée (pour faciliter l'accès aux tuiles, pas une par joueur).
  - Réserve personnelle de chaque joueur :
    - 7 meeples d’une couleur au choix (jaune, rouge, vert, bleu, noir).
      - > **Conseil** : toujours garder au moins un meeple dans la réserve.
  - (Disposer au bord le plateau de score. Placer un meeple par joueur sur la case 0.) <p style="color:red">(pas implémenté dans le projet).</p>
  - Le premier joueur est au choix, puis la partie se déroule en sens horaire.

  #### Réalisation des actions lors d’un tour
  - Placement d’une tuile
    - Possibilité de changer l’orientation de la tuile (rotation vers la droite ou la gauche).
    - > **Contrainte** : la tuile doit être contre une tuile et continuer l’illustration des tuiles adjacentes.
    - Si il n’est pas possible de placer la tuile, remettre la tuile dans la boîte et en piocher une nouvelle.
  - Pose d’un meeple sur la tuile (optionnel)
    - On ne peut placer qu'un meeple par tour. Un meeple ne peut être placé que sur la tuile placée lors du même tour.
    - Il peut être placé sur:  
      - Une route (Voleur)  
      - Une ville (Chevalier)  
      - Une abbaye (Moine)  
      - Un pré (Fermier)
    - > **Contrainte** : un meeple ne peut être placé que s’il n’y a pas d’autre meeple sur la route ou dans la ville.
      - Pour placer plusieurs meeples dans une même zone, il faut placer les tuiles séparément, puis les connecter avec une troisième tuile.

  #### Évaluation d’une zone
  - Quand une zone est complétée, des points sont distribués. Un joueur peut gagner des points quand il possède au moins 1 meeple dans la structure.  
  - Plusieurs meeples dans une même zone :  
    - Un joueur a plus de meeples : Il remporte la totalité des points.  
      - Exemple: Une ville à 4 points est complétée. Joueur Jaune a 2 meeple et Joueur Bleu en a 1: Joueur jaune remporte 4 pts.  
    - Les joueurs ont le même nombre de meeples : chaque joueur remporte la totalité des points. 
      - Exemple: Une ville à 4 points est complétée. Joueur Jaune a 2 meeple et Joueur Bleu en a 2: Joueur jaune et Joueur Bleu remportent 4 pts chacun.  
  - Complétée lorsque:  
    - Route : extrémités reliées à un village, une ville ou une abbaye, ou formant une boucle.  
    - Ville : entourée de murs et sans trous  
    - Abbaye : entourée de 8 tuiles  
  - Gains de points par tuile  
    - Route : 1 pt  
    - Ville : 2pt \+ 2pt par blason  
    - Abbaye : 1pt pour l’abbaye \+ 1 pt par voisin (9pts)  
  - Après chaque évaluation, remettre les meeples avec lesquels des points ont été gagnés dans la réserve.  
  - Chaque joueur avance le meeple du plateau de score du nombre de points qu’il a gagné (si \+ de 50 pts, coucher le meeple) <p style="color:red">(pas implémenté dans le projet).</p>

  #### Fin de la partie
  -  Évaluation finale  
    -  Chaque route incomplète rapporte 1 point par tuile.  
    -  Chaque ville incomplète rapporte 1 point par tuile \+ 1 point par blason.  
    -  Chaque abbaye incomplète rapporte 1 point \+ 1 point par tuile adjacente.  
    -  Chaque pré rapporte 3 points par ville complète adjacente.  
    -  A la fin du tour du joueur qui place la dernière tuile.  
  -  Le vainqueur est le joueur ayant marqué le plus de points.

  <br>
  <br>

  ### Liste des besoins
  Les tuiles doivent être stockées dans un fichier nommé « tuiles.csv » où chaque colonne correspond à un paysage sur un emplacement de la tuile, respectivement, de gauche à droite : Nord, Est, Sud, Ouest, Centre. <br>
  Il faut définir séparément une manière de stocker le plateau, les tuiles et les meeples. <br>
  Le déroulement d’une partie est divisé entre l’initialisation, les actions des joueurs et la fin de partie. <br>
  Le joueur pourra jouer soit contre un autre joueur soit contre l’ordinateur.


</div>



<div style="page-break-after:always">

  ## Spécifications
  Le projet étant développé en C, nous utiliserons des termes techniques dans cette partie du rapport. Ces termes seront colorés en <span style="color:skyblue;display:inline">bleu</span> ainsi que mis en relief. Si vous ne comprenez pas un terme, veuillez vous reporter au [glossaire](#glossaire).

  ### Solutions apportées aux besoins
  * Caractérisation d’une tuile (fichier \-\> tuiles.csv)  
    * Pour caractériser une tuile nous avons choisi d’utiliser comme type de structures de données une <span style="color:skyblue; font-style:italic">structure struct tuile</span> contenant un tableau listant les 5 éléments de direction de <span style="color:skyblue; font-style:italic">type char</span> et un meeple qui est de type <span style="color:skyblue; font-style:italic">struct meeple</span>.  
    * Nous avons choisi une structure car nous avons besoin de regrouper des informations qui caractérisent une tuile, telles que les différentes directions et la présence ou non d’un meeple. Les tuiles étaient originellement des <span style="color:skyblue; font-style:italic">char</span> individuels mais cela a été changé en un tableau pour faciliter la recherche de voisins.  
  * Caractérisation d’un plateau  
    * Pour définir un plateau nous avons choisi d’utiliser un <span style="color:skyblue; font-style:italic">tableau 2D</span> étendu dynamiquement composé de <span style="color:skyblue; font-style:italic">structures struct tuile</span>, initialement de taille 1\*1.  
    * Après délibération, nous avons fini par choisir un tableau 2D comme manière intuitive et logique pour représenter un plateau composé de tuiles, et l’extension nous permet de nous adapter à un grand plateau.  
  * Caractérisation d’une pioche  
    * Pour définir une pioche nous avons choisi d’utiliser un <span style="color:skyblue; font-style:italic">tableau 1D</span> de pointeurs vers une <span style="color:skyblue; font-style:italic">structure struct tuile</span>.  
    * Nous avons choisi ce type de structure car sa manipulation est simple pour une utilisation dans des fonctions impliquant la pioche.  
  * Caractérisation d’un meeple  
    * Pour caractériser un meeple nous avons choisi d’utiliser une <span style="color:skyblue; font-style:italic">structure struct meeple</span> contenant la couleur du meeple (<span style="color:skyblue; font-style:italic">char</span>) et la direction où le meeple sera posé (<span style="color:skyblue; font-style:italic">char</span>) .  
    * La raison est la même que pour la caractérisation d’une tuile.  
  * Caractérisation de la réserve de meeples  
    * Il y aura une réserve de meeple par joueur, représentée par un entier de <span style="color:skyblue; font-style:italic">type short</span>. Ce chiffre sera modifié au cours de la partie (-1 quand on place, \+1 quand on récupère un meeple)  
  * Caractérisation du déroulement d’une partie  
    * Séparation entre les différentes périodes du jeu  
      * initialisation de la configuration de départ  
      * actions du jeu  
      * finalisation, vérification finale  
  * Caractérisation d’une zone  
    * Une **ville** est vérifiée par récurrence. Un blason est également considéré comme une ville. Pour la vérifier, on part de l’emplacement que l’on souhaite vérifier et on regarde ses voisins. Si les voisins sont du même type que notre emplacement, on regarde leurs voisins, sans regarder les voisins déjà visités, jusqu’à ce qu’il n’y ait plus de voisin du même type. Si un seul des voisins de la zone est NULL (inexistant), la ville est incomplète, sinon, la ville est complète.  
    * Le même procédé est utilisé pour vérifier s’il n’y a pas d’autre meeple, en ignorant les voisins NULL.  
    * On utilise une recherche similaire pour les **prés**, qu’on simplifie (pas de pré qui passe entre route et ville, etc), sauf qu’il n’y a pas d’intérêt à savoir qu’un pré est “complet” vu que le nombre de points compté est basé sur le nombre de villes complètes avoisinantes. Les prés ne sont pris en compte qu’à la fin.  
    * On utilise aussi le même processus pour les **routes**.  
    * Une **abbaye** est vérifiée quand tous les voisins y compris ceux en diagonale existent, et il est impossible de placer 2 meeples sur une abbaye vu qu’elles ne font qu’une tuile.   
  * Pour plus d’informations, se référer à la partie “[Zones : Meeples et Complétion](#zones--meeples-et-complétion)”  
  * Caractérisation d’un joueur  
    * Chaque joueur est défini par une couleur, et une réserve de meeple.

  <br>
  <br>

  ### Cahier des charges : Déroulement complet d'une partie
  * Initialiser la configuration de départ  
    * Choisir une couleur pour le meeple de chaque joueur.  
    * Placer la tuile centrale (initialiser le plateau).  
    * Initialiser la réserve de meeples pour chaque joueur (7 au départ).  
    * Afficher la réserve.  
    * Définir la pile de tuile (pioche).  
  * Tour d’un joueur :   
    * Afficher le plateau.  
    * Piocher une tuile dans la pioche et l’afficher  
      * > **Contrainte** : il faut qu’on ait la possibilité de remettre la tuile dans la pioche.  
    * Placer d’une tuile sur le plateau  
      * > **Contrainte** : la tuile doit continuer l’illustration de la ou les tuiles déjà placées.  
      * Avoir la possibilité de changer l’orientation d’une tuile.
    * Poser un meeple sur une zone de la tuile  
      * > **Contrainte** : un meeple ne peut être placé que s’il n’y a pas d’autre meeple sur la section d’une route ou dans la ville.  
      * Vérifier qu’il n’y ait pas d’autres meeples sur une zone.  
    * Évaluer une zone  
      * Vérifier si la zone est complétée  
        * Gérer le cas de plusieurs meeples dans une zone.  
        * Compter le nombre de points gagnés pour chaque joueur  
          * Afficher le nombre de points.  
          * Mettre à jour le nombre de points total.  
        * Remettre les meeples dans la réserve à la fin d’une évaluation.  
        * Actualiser la réserve des meeples. 
  * Terminer la partie lorsque le joueur place la dernière tuile dans la pile.  
  * Faire une évaluation finale  
    * Compter le nombre de points.  
    * Afficher les points.  
    * Afficher le vainqueur.

  <br>
  <br>

  ### Solutions apportées au cahier des charges
  * **Initialiser la configuration de départ :** il y a 5 étapes lors de l’initialisation.  
    * <ins>1ère étape</ins> : *chargement du fichier .csv*.  
    * <ins>2e étape</ins> : *créer la pioche*. Créer un tableau 1D et affecter à chaque case i, une tuile du fichier chargé en parcourant ce tableau.
    * <ins>3e étape</ins> : *initialisation du plateau*. Le plateau est une matrice étendue dynamiquement, initialement de taille 1\*1 avec seulement la tuile de départ, puis étendue selon les placements des joueurs en allouant une nouvelle matrice.  
    * <ins>4e étape</ins> : *initialisation des joueurs*. Deux structures `joueur 1` et `joueur 2` sont créées. Le score est initialisé à 0 et le nombre de meeples dans la réserve est initialement fixé à 7.
    * <ins>5e étape</ins> : *choix de la couleur du meeple*. Récupérer la valeur saisie par l'utilisateur.  
  * **Piocher une tuile dans la pioche et l’afficher :** il y a 1 étape lors de cette action.  
    * <ins>1ère étape</ins> : *génération d’une tuile aléatoire*. Générer un nombre aléatoire puis sélectionner la tuile à la case d’indice de ce nombre dans la pioche. Pour remettre cette tuile dans la pioche, on génère une nouvelle tuile au hasard.  
  * **Affichage de la configuration de départ (image 1) :** il y a 4 étapes lors de cette action.  
    * <ins>1ère étape</ins> : *affichage de la 1ère ligne.* Afficher une ligne composée des noms des joueurs et des points gagnés.  
    * <ins>2e étape</ins> : *affichage de la réserve de meeples.*   
    * <ins>3e étape</ins> : *affichage de la tuile*. La tuile est un carré de 3\*3 caractères, encadrée par des \_ et |. Chaque emplacement est représenté dans sa direction respective par une des lettres ci dessous:    
      * R \= route, A \= abbaye, V \= ville, v \= village, P \= pré, B \= blason.  
    * <ins>4e étape</ins> : *affichage du plateau*. Le plateau est un rectangle de nombre de tuiles en ligne x nombre de tuiles en colonne. Pour chaque case (i, j) du plateau, afficher la tuile. Si toutes les directions d’une tuile (i, j) sont à NULL, ne pas afficher la tuile. Possibilité de se déplacer sur le plateau en cliquant sur une de ses lettres :   
      * n \= nord, e \= est, s \= sud, o \= ouest.  
  * **Décider de l’action du joueur \(image 1\) :** il y a 3 choix lors de cette action.  
    * <ins>1er choix</ins> : *Le joueur rentre 1* *: afficher l’aide.*  
    * <ins>2e choix</ins> : Le joueur rentre 2 : *orientation de la tuile*. Faire une rotation dans le sens horaire des directions de la tuile concernée.  
    * <ins>3e choix</ins> : *Le joueur rentre 3 : placer la tuile*. Commencer le processus de placement de tuile.  
  * **Placer une tuile sur le plateau :** il y a 3 étapes lors de cette action.  
    * <ins>1ère étape</ins> : *lecture des coordonnées*. L’utilisateur rentre au clavier les coordonnées (i,j) qui correspondent à l’emplacement où il veut placer la tuile.  
    * <ins>2e étape</ins> : *vérification de la continuité de l’illustration*. L'illustration est continue si tous les voisins directs de la tuile sont identiques (exemple: le nord de la tuile à placer est une ville, le sud de la tuile au-dessus est une ville, l'illustration est continue). À noter qu'un blason est une ville. Si la continuité n’est pas vérifiée, mettre un message d’erreur et renvoyer à « Décider de l’action du joueur ».  
    * <ins>3e étape</ins> : *mettre à jour le plateau*.  
  * **Poser un meeple sur une zone de la tuile :** il y 4 étapes lors de cette action.  
    * <ins>1ère étape</ins> : *proposer de placer un meeple*. Le joueur rentre 1 pour placer un meeple et 2 pour ne pas en placer.  
    * <ins>2e étape</ins> : *ajout d’un meeple sur une zone de la tuile concernée*. Lire au clavier l’emplacement où le joueur veut placer un meeple (N, E, S, O, C) .  Créer un meeple et saisir la couleur du meeple du joueur, ainsi que l’emplacement sur la tuile (Nord, Est, Sud, Ouest, Centre).  
    * <ins>3e étape</ins> : *vérification de la présence d’un meeple sur la zone concernée*. Si la zone contient un meeple (voir “[Zones : Meeples et Complétion](#zones--meeples-et-complétion)”) alors on ne peut pas poser le meeple dessus et on renvoie à la 1ère étape, sinon on ajoute ce meeple sur la tuile concernée.  
    * <ins>4e étape</ins> : *coloration de la zone de la tuile*. Colorer de la couleur du meeple correspondant, la zone de la tuile concernée.  
  * **Évaluer une zone :** il y a 3 étapes lors de cette action. Cette action est répétée 5 fois, 1 par emplacement de la tuile (en faisant attention à ne pas compter plusieurs fois la même zone).  
    * <ins>1ère étape</ins> : *vérification de la zone complète ou non*. (voir “[Zones : Meeples et Complétion](#zones--meeples-et-complétion)”).  
    * <ins>2e étape</ins> : *attribution des points*. Attribuer les points selon le nombre de meeples dans une zone. Donc il faut compter le nombre de meeples par couleur dans une zone. Cela implique un parcours de la zone.  
    * <ins>3e étape</ins> : *remise des meeples dans les réserves respectives*. Pour chaque meeple, ajouter un meeple dans la réserve du joueur propriétaire et mettre l’information meeple dans la tuile à NULL.  
  * **Terminer la partie :** il y a 1 étape lors de cet évènement.   
    * <ins>1ère étape</ins> : *évènement déclencheur de la fin*. Lorsque le nombre de tuiles dans la pioche est égale à 0 ou qu’on ne peut plus placer de tuile, la partie est terminée. Cela implique de surveiller le nombre de tuiles dans la pioche durant toute la partie.  
  * **Faire l’évaluation finale :** il y a 2 étapes dans cette action.  
    * <ins>1ère étape</ins> : *dernier comptage des points*. Parcourir le tableau et repérer les zones. Déterminer si ces zones sont complètes. Si incomplètes, compter le nombre de points par tuile de ces zones.  
    * <ins>2e étape</ins> : *détermination du vainqueur*. Comparer les points des deux joueurs. Celui qui a le plus grand nombre de points gagne.

  <br>
  <br>

  ### Illustration de quelques spécifications
  * Image 1 : placement d'une tuile
    ![Placement d'un meeple](./images/image_placement_meeple.jpg "Placement d'un meeple")
    
  * Image 2 : pose d'un meeple
    ![Pose d'un meeple](./images/image_pose_meeple.jpg "Pose d'un meeple")

  * Image 3 : plateau trop grand pour l'affichage \(commenté\)
    ![Affichage du plateau](./images/image_affichage_plateau.png "Affichage du plateau")

</div>




<div style="page-break-after:always">

  ## Conception architecturale
  ### Définition de l'architecture
  #### Liste des composants du programme
  ##### Arborescence du projet
  ```
  jeu_carcassonne/
        |--- src/
        |       |--- modele/
        |       |       |--- lecture_csv.c
        |       |--- vue/
        |       |       |--- interface.c
        |       |--- controleur/
        |       |       |--- actions_principales.c
        |       |       |--- actions_fonctionnement.c
        |       |--- jeu_carcassonne.c
        |--- include/
        |       |--- lecture_csv.h
        |       |--- elements_jeu.h
        |       |--- interface.h
        |       |--- actions_principales.h
        |       |--- actions_fonctionnement.h
        |--- bin/
        |       |--- jeu_carcassonne.exe
        |--- obj/
        |       |--- lecture_csv.o
        |       |--- elements_jeu.o
        |       |--- interface.o
        |       |--- actions_principales.o
        |       |--- actions_fonctionnement.o
        |       |--- jeu_carcassonne.o
        |--- lib/
        |--- data/
        |       |--- tuiles.csv
        |--- Makefile
  ```

  <br>
  <br>

  #### Description des fichiers
  * Fichier « [lecture\_csv](#lecture_csvc) »  
    * Pour gérer l’ouverture du fichier des tuiles.  
  * Fichier « [elements\_jeu](#elements_jeuh) »  
    * Ce fichier va regrouper toutes les structures de données représentant les éléments qui composent le jeu. Ces éléments sont le plateau, la tuile, le meeple, la pioche et la réserve de meeples.  
  * Fichier « [interface](#interfacec) » 
    * Ce fichier va regrouper toutes les fonctions permettant de manipuler l’interface visuelle du jeu. On retrouvera des fonctions telles que les affichages et les mises à jour.  
  * Fichier « [actions\_principales](#actions_principalesc) » 
    * Ce fichier va regrouper toutes les fonctions permettant à l’utilisateur d’effectuer des actions dans le jeu. On retrouvera des fonctions telles que le placement de tuile et la pose d’un meeple.  
  * Fichier « [actions\_fonctionnement](#actions_fonctionnementc) » 
    * Ce fichier va regrouper toutes les fonctions contribuant au fonctionnement du déroulement d’une partie et du programme. Ces fonctions peuvent servir à d’autres fonctions dans le programme.  
  * <ins>Fichier final</ins> : « jeu\_carcassonne.c »
    * Contient le main().

</div>




<div style="page-break-after:always">

  ## Conception détaillée
  ### Méthode d’implémentation des composants
  #### lecture\_csv.c
  * Fonctions
      ```C
      void charger_fichier_csv() {
          /*
              Fonction : charge un fichier .csv et initialise la pioche
              Paramètres :
                  filename : [char*] -> le nom du fichier
              Retour : rien
          */
      }
      ```

  ---

  #### elements\_jeu.h
  * Structures de données
      * Joueur (2 par parite : joueur 1 et joueur 2)
          ```C
          struct joueur {
            char couleur[1];
            short reserve;
            int score;
            // couleur : J(aune), R(ouge), V(ert), B(leu), N(oir)
            // reserve : un entier représentant le nombre de meeples dans la réserve, initialement 7
            // score : nombre de points, initialement 0
          };
          ```
      * Meeple
          ```C
          struct meeple {
              char couleur[1], emplacement[10];
              // couleur : J(aune), R(ouge), V(ert), B(leu), N(oir)
              // emplacement : sa position sur une tuile
          };
          ```
      * Tuile
          ```C
          struct tuile {
              char D[5][10];
              struct meeple meeple;
              int i, j;
              // D : directions d'une tuile
                // 5 lignes pour les types de paysage de chaque direction N, E, S, O, C
                // 10 colonnes pour la largeur des mots dans chaque direction N, E, S, O, C
              // meeple : le meeple placé sur cette tuile
              // i, j : position sur le plateau
          };
          ``` 
      * Plateau
          ```C
          struct tuile **plateau;     // un tableau 2D de tuile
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
                  '''
                    Il faut probablement ajouter des paramètres pour décider comment le déplacement de l’affichage se comporte (voir image 3), probablement quelque chose comme le point le plus en haut à gauche, la largeur et la hauteur. à voir pendant l’implémentation.
                  '''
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

              Détails de l'affichage :
                  Les emplacements sont indiqués par des lettres :
                      R = route, A = abbaye, V = ville, v = village, P = pré, B = blason
                  S'il y a un meeple, la structure est coloriée de la couleur du joueur
          */
      }
      ```

      ```C
      void afficher_aide() {
          /* 
              Fonction : affiche les règles du jeu
              Paramètres : aucun
              Retour : rien
          */
      }
      ```

      ```C
      void afficher_interface() {
          /* 
              Fonction : affiche l'interface complète : les joueurs et leurs scores, leurs réserves de meeple, la tuile à placer (selon dans quelle étape de la partie on se trouve, le plateau et les possibilités d'actions du joueur).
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
          Fonction : réalise l'évaluation finale et affiche les scores ainsi que le gagnant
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
          Retour : [struct tuile] -> une tuile
        */
      }
      ```
      
      ```C
      void placer_tuile() {
        /*
          Fonction : place une tuile sur le plateau
          Paramètres :
            tuile : [struct tuile] -> une tuile
            plateau : [struct tuile**] -> le plateau
          Retour : rien
        */
      }
      ```

      ```C
      int poser_meeple() {
        /*
          Fonction : pose un meeple sur le plateau
          Paramètres :
            meeple : [struct meeple] -> un meeple dont l'emplacement a été décidé par le joueur
            tuile : [struct tuile] -> la tuile placée lors du tour
          Retour : [int] -> 1 si meeple posé, 0 sinon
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

      ```C
      void tourner_tuile() {
        /*
          Fonction : change l'orientation d'une tuile (Nord devient Est, Est devient Sud, etc...)
          Paramètres :
            tuile : [struct tuile] -> une tuile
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
      int verifier_contuinite_illustration() {
        /*
          Fonction : vérifie si un tuile placée continue l'illustration d'une tuile déjà placée
          Paramètres :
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
          Paramètres :
            direction_emplacement : [int] -> une des directions de la tuile
            tuile : [struct tuile] -> une tuile
            plateau : [struct tuile**] -> le plateau
          Retour : [int] -> 1 si oui, 0 sinon 
        */
      }
      ```

      ```C
      void retirer_meeple() {
        /*
          Fonction : reprendre un meeple placée sur une tuile. 
                     Mettre l’information meeple sur la tuile à NULL. 
                     Ajouter un meeple dans la réserve du joueur concerné. 
          Paramètres : 
            tuile : [struct tuile] -> la tuile concernée  
          Retour : rien
        */
      }
      ```

      ```C  
      void ajouter_meeple() { 
        /*
          Fonction : ajouter un meeple sur une tuile. 
                     Remplir les informations du meeple dans la tuile. 
                     Retirer un meeple dans la réserve du joueur concerné. 
          Paramètres :   
            tuile : [struct tuile] -> la tuile concernée 
            meeple : [struct meeple] -> le meeple à ajouter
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

</div>




<div style="page-break-after:always">

  ## Zones : Meeples et Complétion
  La différence majeure entre la vérification de complétion et la vérification de meeple,est qu’on n’arrête pas la recherche de la zone quand il manque un voisin pour les meeples.  Les exemples utilisés dans cette partie sont sur un très petit plateau.

  <img src=".\images\image_intro_zones_meeples_completion.png" style="float:left; margin-right:10px">

  Deux emplacements sont considérés comme **connectés** s’ils sont **du même type et qu’ils sont voisins directement adjacents** (centre/ouest, nord/sud de deux tuiles placées l’une au-dessus de l’autre, etc). Attention, pour que deux emplacements au bord d’une tuile soient connectés, il faut que le centre soit du même type (on ne peut pas connecter par un “coin”) : par exemple, si on a un pré au nord et un pré à l’ouest, il faut un pré au centre pour qu’ils soient connectés.  
  Ici, les villes de couleurs différentes ne sont pas connectées. La ville jaune est connectée par le centre de la tuile en bas à gauche.

  <br>
  <br>

  ### Ville et route
  Les routes et villes ont exactement le même processus de vérification, elles partagent donc la même section.

  Un carré représente une sous partie de tuile, une tuile fait 3\*3 carrés. Les tuiles/emplacements vides sont grises. Les couleurs de fond servent uniquement à mieux visualiser les villes/routes.   
  ATTENTION: une ville peut aussi être nommée blason dans le fichier csv.

  **Complétion**: Une ville/route est vérifiée par récurrence. Pour la vérifier, on part de l’emplacement que l’on souhaite vérifier et on regarde ses voisins. Si les voisins sont du même type que notre emplacement, on regarde leurs voisins, sans regarder les voisins déjà visités, jusqu’à ce qu’il n’y ait plus de voisin du même type. **Si un seul des voisins de la zone est NULL (inexistant), la zone est incomplète, sinon, la zone est complète.**

  **Meeples**: Une ville/route est vérifiée par récurrence. Pour la vérifier, on part de l’emplacement que l’on souhaite vérifier et on regarde ses voisins. Si les voisins sont du même type que notre emplacement, on regarde leurs voisins, sans regarder les voisins déjà visités, jusqu’à ce qu’il n’y ait plus de voisin du même type. **Si un seul des emplacements de la zone contient un meeple, la zone est occupée, sinon, la zone est libre.**

  <div style="display:flex; justify-content:center">
  <img src=".\images\image_ville_zones_meeples_completion.png" style="margin-right:10px;">
  <img src=".\images\image_route_zones_meeples_completion.png" style="margin-left:10px">
  </div>

  * Ville (image gauche) :
    * Ici il y a 3 villes non connectées, elles sont séparées.
    * La <span style="color:lemonchiffon">ville</span> est incomplète car il manque un voisin à <span style="color:red">V</span>. La <span style="color:palegreen">ville</span> est complète. La <span style="color:paleturquoise">ville</span> est incomplète.
  * Route (image droite) :
    * Ici il y a une La <span style="color:lemonchiffon">route</span>. Le programme ne doit surtout pas finir dans une boucle sans fin. Il faudra donc stocker les emplacements déjà visités.
    * La <span style="color:lemonchiffon">route</span> est complète : il n'y a aucun voisin nul.

  <br>
  <br>

  ### Abbaye
  Un carré représente une tuile. Les tuiles grises sont vides. une abbaye est toujours au centre d’une tuile et ne nécessite pas de vérification de meeples. Les directions peuvent donc être ignorées.   
  **Complétion**: Une abbaye est complète si elle a 8 tuiles voisines, le terme voisins ici inclus ceux dans les coins.

  **Meeples**: une abbaye est toujours au centre d’une tuile et ne **nécessite pas de vérification de meeples.**

  <img src=".\images\image_abbaye_zones_meeples_completion.png" style="float:left; margin-right:10px">

  <span style="color:palegreen">L'abbaye</span> n'a pas de voisin au nord-ouest, elle est incomplète.
  <br>
  <span style="color:lemonchiffon">L'abbaye</span> a 8 voisins, elle est complète.

  <br><br><br><br><br><br>
  <br>
  <br>

  ### Pré
  Un carré représente une sous partie de tuile, une tuile fait 3\*3 carrés. Les tuiles/emplacements vides sont grises. Les couleurs de fond servent uniquement à mieux visualiser les villes.Les prés sont simplifiés (pas de pré qui passe entre route et ville, etc). On ne s’occupe de la complétion des prés qu’en fin de partie.

  **Complétion**: Il est inutile de connaître la complétion d’un pré, il faut vérifier la complétion des villes avoisinant le pré. Pour vérifier, on part de l’emplacement que l’on souhaite vérifier et on regarde ses voisins. Si les voisins sont du même type que notre emplacement, on regarde leurs voisins, sans regarder les voisins déjà visités, jusqu’à ce qu’il n’y ait plus de voisin du même type. Pour chaque nouvel emplacement, on vérifie s’il y a une ville, et on vérifie si elle est complète, en gardant une trace des villes déjà visitées.

  **Meeples**: Même algorithme que pour route et ville : Un pré est vérifié par récurrence. Pour le vérifier, on part de l’emplacement que l’on souhaite vérifier et on regarde ses voisins. Si les voisins sont du même type que notre emplacement, on regarde leurs voisins, sans regarder les voisins déjà visités, jusqu’à ce qu’il n’y ait plus de voisin du même type. **Si un seul des emplacements de la zone contient un meeple, le pré est occupé, sinon, le pré est libre.**

  <img src=".\images\image_pre_zones_meeples_completion.png" style="float:left; margin-right:10px">

  Le <span style="color:palegreen">pré</span> a une <span style="color:lemonchiffon">ville</span> complète et une <span style="color:peachpuff">ville</span> non complète comme voisins. Les autres voisins, contrairement aux autres zones, sont ignorés.
  <br>
  Le <span style="color:paleturquoise">pré</span> , bien qu’il puisse être considéré comme « complet », ne rapporte aucun point vu qu’il n’y a pas de ville complète avoisinante.

  <br><br><br><br>
  <br>
  <br>

  ### Village
  Les villages sont des zones qui ne servent qu’à délimiter les autres zones, on ne peut pas placer de meeple dessus.

</div>




<div style="page-break-after:always">

  ## Glossaire  
  Les définitions ici sont extraites du cours “Programmation en C et structures de données, Semestre 3 \- L2 Informatique, Année universitaire 2025/2026, Université de Perpignan Via Domitia” de [M. Guillaume Revy](https://perso.univ-perp.fr/guillaume.revy/) 

  ### Structure: 
  - En langage C, une **structure** permet de définir un **type composé**, c’est-à-dire, de regrouper un **ensemble d’éléments** au sein d’une **même entité**, n’occupant pas nécessairement des zones contigües en mémoire : les champs d’une structure peuvent être de tout type, notamment des tableaux.  
  - La définition d’une structure suit la syntaxe suivante.
    ```C
      struct nom{  
          // type1 champ1;  
          // type2 champ2;  
          // ...  
      };
    ```

  ### Type:
  - Une variable est une donnée qu’un programme peut manipuler. Toute variable possède un type, un identificateur (nom), et une valeur correspondant à son type.  
  - Principaux types du langage C :
  
    ```C
    entier : short (16 bits), int (32 bits), long int (64 bits)
    → 0, 17, −208, …

    caractère : char (8 bits)
    → ’a’, ’A’, ’ ;’, …

    réel : float (32 bits), double (64 bits), long double (80 bits)
    → 2.0, 0.3, −1.17, …

    modificateur de représentation (entier et caractère) : 
    → unsigned (non signé → positif)
    ```
    

  ### Tableau 2D (aussi connu comme matrice/array):
  - Un **tableau 1D** est une **structure de données unidimensionnelle** qui permet de stocker un **ensemble de valeurs de même type** en leur associant un nom commun. L’accès à chacune de ces valeurs se fait par un indice.  
  - Un **tableau 2D** (à deux dimensions) est en fait un **tableau de tableaux**, c’est-à-dire, un tableau où chaque case contient un tableau.

  ![Description d'un tableau 2D](./images/image_tableau_2d.png "Description d'un tableau 2D")

</div>