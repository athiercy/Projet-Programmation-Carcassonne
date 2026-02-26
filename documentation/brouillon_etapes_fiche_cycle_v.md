# Règles du jeu

- ### Contenu de la boite

  - plateau de score
  - 5*8 (40) meeples (jaune, rouge, vert, bleu, noir), aussi appellés partisans
  - 5*1 abbés (non implémenté)
  - 84 tuiles
    - 12 rivières (non implémenté, verso foncé)
    - 1 tuile de départ (verso foncé)
- ### Configuration de départ

  - Tuile de départ placé au centre
  - Plusieurs piles, face cachée (pour faciliter l'accès aux tuiles, pas une par joueur)
  - plateau de score (à disposer au bord). Placer un meeple de chaque sur la case 0.
  - Réserve personnelle de chaque joueur
    - 7 meeples d’une couleur au choix (jaune, rouge, vert, bleu, noir) \[je pense 8 meeples dans la version web]
      - Conseil : toujours garder au moins un meeple dans la réserve
  - Le premier joueur est au choix, puis la partie se déroule en sens horaire.
- ### Réalisation des actions lors d’un tour

  - Placement d’une tuile

    - Possibilité de changer l’orientation de la tuile (rotation vers la droite ou la gauche)
    - Contrainte : la tuile doit continuer l’illustration de la ou les tuiles déjà placées
    - Si il n’est pas possible de placer la tuile, remettre la tuile dans la boite et en piocher une nouvelle
  - Pose d’un meeple sur la tuile (optionnel)

    - Choix de placement : sur la ville, sur la route, sur l’abbaye
    - Nomination des meeples selon les tuiles :
      - Voleur = sur une route
      - Chevalier = dans une ville
      - Moine = dans une abbaye
    - Contrainte : un meeple ne peut être placé que s’il n’y a pas d’autre meeple sur la route ou dans la ville
- ### Évaluation d’une zone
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
- ### Fin de la partie

  - Évaluation finale (à la fin de la partie)
  - Chaque route incomplète rapporte 1 point / tuile
  - Chaque ville incomplète rapporte 1 point / tuile + 1 point / blason
  - Chaque abbaye incomplète rapporte 1 point + 1 point / tuile adjacente
  - A la fin du tour du joueur qui place la dernière tuile
  - Le vainqueur est le joueur ayant marqué le plus de points

<br>
<br>
<br>
<br>

# Analyse des besoins et faisabilité

- Définition du problème
  - Comment illustrer l'avancement du placement de tuile (sans graphique) ?
  - Comment placer une tuile ?
    - Contrainte : la tuile doit continuer l’illustration de la ou les tuiles déjà placées
  - Comment poser un meeple ?
    - Contrainte : un meeple ne peut être placé que s’il n’y a pas d’autre meeple sur la section d’une route ou dans la ville
  - Comment réaliser l’évaluation d’une zone ?

<br>
<br>
<br>
<br>

# Spécifications

- Comment répondre aux « besoins »
  - Illustration de l'avancement du placement de tuile
    - Utilisation d’un tableau 2D de pointeurs vers une tuile
    - Un compteur pour compter le nombre de tuiles restantes
  - Placement d'une tuile
    - Lecture des éléments N, E, S, O, CENTRE d’une tuile
    - Lecture des coordonnées d’une case
  - Pose d'un meeple
  - Evaluation d'une zone
- Cahier des charges « fonctionnels »
  - « se concentre sur les résultats attendus, ce que va faire le produit, le pourquoi ? »

<br>
<br>
<br>
<br>

# Conception architecturale

- Définition de l’architecture
  - Liste des composants du programme
	- Modèle
	- Vue
	- Contrôleur
- Cahier des charges « techniques »
  - « précise les moyens à utiliser pour atteindre un résultat souhaité, le comment ? »
- **Rapport d’analyse    // !!!!!!!!!**

<br>
<br>
<br>
<br>

# Conception détaillée

- Méthode d’implémentation des composants
	- Structures de données
		- Tuile
		```
		struct tuile {
	char[100] N, E, S, O, C;
};
		```
	- Fonctions
	- etc… 

=======
# Règles du jeu

- ### Contenu de la boite

  - plateau de score
  - 5*8 (40) meeples (jaune, rouge, vert, bleu, noir), aussi appellés partisans
  - 5*1 abbés (non implémenté)
  - 84 tuiles
    - 12 rivières (non implémenté, verso foncé)
    - 1 tuile de départ (verso foncé)
- ### Configuration de départ

  - Tuile de départ placé au centre
  - Plusieurs piles, face cachée (pour faciliter l'accès aux tuiles, pas une par joueur)
  - plateau de score (à disposer au bord). Placer un meeple de chaque sur la case 0.
  - Réserve personnelle de chaque joueur
    - 7 meeples d’une couleur au choix (jaune, rouge, vert, bleu, noir) \[je pense 8 meeples dans la version web]
      - Conseil : toujours garder au moins un meeple dans la réserve
  - Le premier joueur est au choix, puis la partie se déroule en sens horaire.
- ### Réalisation des actions lors d’un tour

  - Placement d’une tuile

    - Possibilité de changer l’orientation de la tuile (rotation vers la droite ou la gauche)
    - Contrainte : la tuile doit continuer l’illustration de la ou les tuiles déjà placées
    - Si il n’est pas possible de placer la tuile, remettre la tuile dans la boite et en piocher une nouvelle
  - Pose d’un meeple sur la tuile (optionnel)

    - Choix de placement : sur la ville, sur la route, sur l’abbaye
    - Nomination des meeples selon les tuiles :
      - Voleur = sur une route
      - Chevalier = dans une ville
      - Moine = dans une abbaye
    - Contrainte : un meeple ne peut être placé que s’il n’y a pas d’autre meeple sur la route ou dans la ville
- ### Évaluation d’une zone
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
- ### Fin de la partie

  - Évaluation finale (à la fin de la partie)
  - Chaque route incomplète rapporte 1 point / tuile
  - Chaque ville incomplète rapporte 1 point / tuile + 1 point / blason
  - Chaque abbaye incomplète rapporte 1 point + 1 point / tuile adjacente
  - A la fin du tour du joueur qui place la dernière tuile
  - Le vainqueur est le joueur ayant marqué le plus de points[

<br>
<br>
<br>
<br>

# Analyse des besoins et faisabilité

- Définition du problème
  - Comment illustrer l'avancement du placement de tuile (sans graphique) ?
  - Comment placer une tuile ?
    - Contrainte : la tuile doit continuer l’illustration de la ou les tuiles déjà placées
  - Comment poser un meeple ?
    - Contrainte : un meeple ne peut être placé que s’il n’y a pas d’autre meeple sur la section d’une route ou dans la ville
  - Comment réaliser l’évaluation d’une zone ?

<br>
<br>
<br>
<br>

# Spécifications

- Comment répondre aux « besoins »
  - Illustration de l'avancement du placement de tuile
    - Utilisation d’un tableau 2D de pointeurs vers une tuile
    - Un compteur pour compter le nombre de tuiles restantes
  - Placement d'une tuile
    - Lecture des éléments N, E, S, O, CENTRE d’une tuile
    - Lecture des coordonnées d’une case
  - Pose d'un meeple
  - Evaluation d'une zone
- Cahier des charges « fonctionnels »
  - « se concentre sur les résultats attendus, ce que va faire le produit, le pourquoi ? »

<br>
<br>
<br>
<br>

# Conception architecturale

- Définition de l’architecture
  - Liste des composants du programme
	- Modèle
	- Vue
	- Contrôleur
- Cahier des charges « techniques »
  - « précise les moyens à utiliser pour atteindre un résultat souhaité, le comment ? »
- **Rapport d’analyse    // !!!!!!!!!**

<br>
<br>
<br>
<br>

# Conception détaillée

- Méthode d’implémentation des composants
	- Structures de données
		- Tuile
		```
		struct tuile {
	char[100] N, E, S, O, C;
};
		```
	- Fonctions
	- etc… 
