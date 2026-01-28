# Règles du jeu

- Configuration de départ
    - Tuile de départ placé au centre
    - Plusieurs piles, face cachée
    - Réserve personnelle de chaque joueur
        - 7 meeples d’une couleur au choix (jaune, rouge, vert, bleu, noir) \[je pense 8 meeples dans la version web]
            - Conseil : toujours garder au moins un meeple dans la réserve

- Réalisation des actions lors d’un tour
    - Placement d’une tuile
        - Possibilité de changer l’orientation de la tuile (rotation vers la droite ou la gauche)
        - Contrainte : la tuile doit continuer l’illustration de la ou les tuiles déjà placées
        - Si il n’est pas possible de placer la tuile, remettre la tuile dans la boite et en piocher une nouvelle

    - Pose d’un meeple
        - Choix de placement : sur la ville, sur la route, sur l’abbaye
        - Nomination des meeples selon les tuiles :
            - Voleur = sur une route
            - Chevalier = dans une ville
            - Moine = dans une abbaye
        - Contrainte : un meeple ne peut être placé que s’il n’y a pas d’autre meeple sur la section d’une route ou dans la ville

    - Évaluation d’une zone
        - Route complétée lorsque ses deux extrémités sont reliées à un village, une ville ou une abbaye ou entre elles en formant une boucle
        - Ville complétée lorsqu’elle est entourée de mur + pas de trou à l’intérieur
        - Abbaye complétée lorsqu’elle est complètement entourée de 8 tuiles
        - Après chaque évaluation, remettre le meeple avec lesquels des points ont été gagnés dans la réserve

- Gains de points
    - Cas d’une route complète
        - Chaque tuile de cette route rapporte 1 point
    - Cas d’une ville complète
        - Chaque tuile dans une ville rapporte 2 points + 2 points/blason si il y a un blason dans une ville complétée
    - Cas d’une abbaye complète
        - 1 point / tuile l’entourant + elle-même = 9 points

    - Plusieurs meeples dans une même zone
        - Cas plusieurs joueurs impliqués dans l’évaluation d’une même zone complétée : la totalité des points est attribuée au joueur qui possède le plus de meeples dans cette zone (route ou ville)
        - Cas plusieurs joueurs possèdent le même nombre de meeples dans une telle zone : chacun de ces joueurs marque la totalité des points

    - Évaluation finale (à la fin de la partie)
        - Chaque route incomplète rapporte 1 point / tuile
        - Chaque ville incomplète rapporte 1 point / tuile + 1 point / blason
        - Chaque abbaye incomplète rapporte 1 point + 1 point / tuile adjacente

- Fin de la partie
    - A la fin du tour du joueur qui place la dernière tuile
    - Le vainqueur est le joueur ayant marqué le plus de points

<br>
<br>
<br>
<br>

# Analyse des besoins et faisabilité

- Définition du problème
    - Comment placer une tuile ?
        - Contrainte : la tuile doit continuer l’illustration de la ou les tuiles déjà placées
    - Comment poser une meeple ?
        - Contrainte : un meeple ne peut être placé que s’il n’y a pas d’autre meeple sur la section d’une route ou dans la ville
    - Comment réaliser l’évaluation d’une zone ?
    - Comment illustrer l'avancement du placement de tuile (sans graphique) ?

<br>
<br>
<br>
<br>

# Spécifications

- Comment répondre aux « besoins »
    - Illustration de l'avancement du placement de tuile
        - Contrainte : la tuile doit continuer l’illustration de la ou les tuiles déjà placées
    - Placement d'une tuile
        - Pose d'un meeple
        - Evaluation d'une zone
- Cahier des charges « fonctionnels »
        - /\* se concentre sur les résultats attendues, ce que va faire le produit, le pourquoi ? \*/

<br>
<br>
<br>
<br>

# Conception architecturale

- Définition de l’architecture
    - Liste des composants du programme
- Cahier des charges « techniques »
    - /\* précise les moyens à utiliser pour atteindre un résultat souhaité, le comment ? \*/
- **Rapport d’analyse	// !!!!!!!!!**

<br>
<br>
<br>
<br>

# Conception détaillée

- \[…]

