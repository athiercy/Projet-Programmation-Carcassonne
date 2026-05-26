# Carcassonne

## Crédits

Ce projet est développé par [Christine Velia](mailto:christine.velia@etudiant.univ-perp.fr) et [Ariane Thiercy](mailto:ariane.thiercy@etudiant.univ-perp.fr), étudiantes de 2ème année en licence informatique à l’Université de Perpignan Via Domitia, en utilisant VS code.

## Lancer le Jeu~

Vous aurez besoin de git, make et probablement gcc sur votre ordinateur

il peut être téléchargé en utilisant, dans un terminal

`git clone https://github.com/Pilouli/Projet-Programmation-Carcassonne.git`

et compilé avec

`…\Projet-Programmation-Carcassonne\Jeu> make`

et enfin lancé avec

`…\Projet-Programmation-Carcassonne\Jeu\bin> ./jeu\_carcassonne`~

## Règles

Le jeu est présenté sous une forme simplifiée : pas d'extensions, et pas de prés qui passent partout.
Seulement 2 Joueurs peuvent participer

La seule chose à décider avant de jouer, c'est quelle couleur vous allez choisir.

**Votre but est de marquer le plus de points possible. Vous pouvez gagner des points en plaçant des personnages (Meeples) sur le paysage.**

Le premier tour se déroule de la manière suivante :
le joueur actif est surligné, le joueur 1 commence à chaque fois. vous avez 7 meeples de base, représentés par des lettres sous votre nom
les tuiles peuvent être placées sur un plateau, représenté de cette manière.
\_|\_ 0 \_|\_ 1 \_|\_ 2 \_|
_|     |     |     |
0|     |     |     |
\_|\_ \_ \_|\_ \_ \_|\_ \_ \_|
_|     |  R  |     |
1|     |P R V|     |
\_|\_ \_ \_|\_ R \_|\_ \_ \_|
_|     |     |     |
2|     |     |     |
\_|\_ \_ \_|\_ \_ \_|\_ \_ \_|
une tuile de départ (toujours la même) est placé au centre du plateau.

on va vous donner une tuile aléatoire, du type

\_\_ \_ \_
|  P  |
TUILE -> |P P V|
|\_ V \_|
elle a 5 emplacements (Nord, Sud, Est, Ouest, Centre) sur lesquels sont représentés de manière simpliste 6 types de paysage :
v - village (on ne peut rien faire avec, sert juste à décorer)
P - pré
A - abbaye
R - route
V - ville
B - blason (considérez que c'est une ville qui rapporte plus de points)
2 emplacements sont connectés s'ils sont placés directement à coté et qu'ils ont le même type de paysage (à noter que V et B comptent comme le même paysage) : on appelle ça une zone

vous pouvez placer cette tuile sur n'importe quelle case vide, en rentrant d'abord le numéro de la ligne sur laquelle vous voulez placer la case, puis la colonne
mais pour que l'emplacement soit valide, il faut que la tuile soit connectée à une autre, et qu'elle "continue son illustration
c'est à dire que

- la tuile doit être connectée à une autre tuile
- le nord de la tuile doit avoir le même paysage que le sud de la tuile au nord, ainsi de suite pour chaque direction
  vous avez aussi d'autres options, que vous pouvez utiliser en rentrant les nombres NÉGATIFS proposés à l'écran

ensuite vous avez le choix de placer ou non un meeple sur cette tuile
il faut donc rentrer l'emplacement sur lequel poser ce meeple (N pour nord, O pour ouest, etc)
cependant il faut qu'il n'y ait pas d'autre meeple sur la zone (ce qui n'est le cas que dans les tours suivants)
les meeples placés sont représentés en coloriant l'endroit où ils ont été placés de la couleur du joueur

viennent les premiers points :
si la zone est complète, c'est à dire :

- Abbaye : il y a 8 tuiles placées autour
- Ville/Blason et route: tous les bouts sont encadrés
  exemple :

\_|\_ 0 \_|\_ 1 \_|\_ 2 \_|
_|     |  R  |     |
0|     |R V V|     |-> là l'est de la ville n'est pas encadré, elle n'est pas complète
\_|\_ \_ \_|\_ V \_|\_ \_ \_|
_|     |  V  |     |
1|     |P R P|     |
\_|\_ \_ \_|\_ V \_|\_ \_ \_|
_|     |  V  |     |
2|     |P V P|     |->la ville est entourée d'autres paysages, elle est complète
\_|\_ \_ \_|\_ P \_|\_ \_ \_|

Donc si la zone est complète,et qu'elle a au moins un meeple elle rapporte des points :

- Abbaye : 9 points
- Ville : 2 points par tuile si c'est une ville 'V', 4 si c'est une ville 'B'
- Route : 2 points par tuile^
  On récupère les meeples des zones complètes (attention vous n'avez que 7 meeples, surveillez votre réserve !)

à noter : on peut placer plusieurs meeples dans une zone de manière détournée, en plaçant 2 meeples dans 2 zones non reliées, puis en les reliant plus tard avec une 3e tuile
Le joueur qui a placé le plus de meeples dans la zone gagne les points, mais si les 2 joueurs le même nombre de meeple dans la zone, ils remportent tous les deux les points (ex: si une ville donne 10 points et qu'il y a 2 meeples du joueur 1 et 2 du joueur 2, on donne 10 points à joueur 1 et 10 points à joueur 2)

On répète jusqu'à ne plus avoir de tuiles (mais on peut aussi arrêter la partie avant en rentrant (-3) lors du placement de tuiles)

à la toute fin, il reste des points à prendre

- Abbaye : 1pt + 1 point par tuile voisine (maximum 7 tuiles voisines)
- Ville : 1 points par tuile +1 points par tuile blason
- Route : 1 point par tuile
- Pre : 3 points par ville voisine complete

Le joueur avec le plus de points gagne.