# Projet PONG — C++ / OpenCV

## Présentation
Projet de fin de cours d'informatique

Objectif : développer le jeu PONG en C++ avec OpenCV, 
permettant à un joueur humain d'affronter l'ordinateur

## Organisation du projet

Le jeu est divisé en quatre modules :

1. Intelligence artificielle de l'ordinateur
2. Physique de la balle et collisions
3. Joueur humain et fonctionnement du jeu
4. Interface graphique avec OpenCV

## Technologies utilisées

- C++
- OpenCV
- CMake
- Git et GitHub

## Aperçu

Écran d'accueil :

![Écran d'accueil](readme/accueil.png)

Partie en cours :

![Partie en cours](readme/partie.png)

## État du projet

Le jeu est terminé.

Ce qui a été fait :

- IA : la raquette de l'ordinateur suit la balle
  dans les limites du terrain
- Physique : rebonds sur les murs et sur les raquettes,
  trajectoire modifiée selon le mouvement de la raquette,
  vitesse de départ aléatoire
- Joueur humain : raquette déplacée avec Z et S
  ou avec les flèches, mouvement fluide tant que la touche est tenue
- Score : détection des points, retour au centre après un but,
  fin de partie à 10 points
- Interface : écran de départ, terrain, scores
  et écran de fin (YOU WIN / YOU LOSE)
- Difficulté progressive : toutes les 200 images environ,
  la balle et les raquettes accélèrent

Commandes :

- Espace : lancer la partie
- Z et S ou flèches haut et bas : déplacer la raquette
- Echap : quitter

Compilation : OpenCV 4 et CMake sont nécessaires.
Le jeu a été compilé et lancé sous Windows avec MSVC
et OpenCV 4.14.