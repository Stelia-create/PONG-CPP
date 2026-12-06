#ifndef SCREENLEA_HPP
#define SCREENLEA_HPP

#include <vector>

// Affiche l'écran de départ
// Le programme attend que le joueur appuie sur Espace
void affichageDebutPartie();

// Affiche le terrain, les raquettes, la balle et les scores
//
// coord_balle : position du centre de la balle {x, y}
// coord_raq_D : position du centre de la raquette de droite (joueur humain)
// coord_raq_G : position du centre de la raquette de gauche (ordinateur)
// scoreC      : score de l'ordinateur
// scoreH      : score du joueur humain
void affichageTerrain(
    const std::vector<int>& coord_balle,
    const std::vector<int>& coord_raq_D,
    const std::vector<int>& coord_raq_G,
    int scoreC,
    int scoreH
);

// Affiche l'écran de pause
// (cette fonction n'est pas encore utilisée dans main.cpp)
void affichagePause();

// Affiche l'écran de fin de partie
// YOU WIN si le joueur humain a plus de points, sinon YOU LOSE
void afficherFinPartie(int scoreH, int scoreC);

#endif