#ifndef COMPORTEMENT_BALLE_HPP
#define COMPORTEMENT_BALLE_HPP

#include <vector>

// Conventions communes :
// - Origine (0, 0) en haut à gauche, X vers la droite, Y vers le bas
// - Les coordonnées sont celles des centres des objets
// - Raquette gauche : ordinateur, raquette droite : joueur humain

// Donne la position de départ de la balle (au milieu du terrain)
// Retour : {x, y}
std::vector<int> position_B();

// Choisit au hasard la vitesse de départ de la balle
// Retour : {vitesse en x, vitesse en y}
// La vitesse en x vaut -6, -5, -4, 4, 5 ou 6
// La vitesse en y est comprise entre -5 et 5
std::vector<int> param_vit();

// Augmente la vitesse de la balle de 1 sur chaque composante
// Si la vitesse en y est nulle, elle reste nulle
void accelerer(std::vector<int>& vitesse);

// Fait avancer la balle d'un pas et gère les rebonds
// (murs du haut et du bas, raquettes)
//
// coord_balle      : position du centre de la balle (modifiée)
// cpl_vit          : vitesse de la balle {x, y} (modifiée si rebond)
// coord_raq_D      : position du centre de la raquette de droite
// coord_raq_G      : position du centre de la raquette de gauche
// direction_IA     : déplacement réel de l'ordinateur (nouvelleY - ancienneY)
// direction_joueur : déplacement réel du joueur (nouvelleY - ancienneY)
//
// Le déplacement de la raquette au moment du rebond
// modifie un peu la trajectoire de la balle
void mise_en_mouvement(
    std::vector<int>& coord_balle,
    std::vector<int>& cpl_vit,
    const std::vector<int>& coord_raq_D,
    const std::vector<int>& coord_raq_G,
    float direction_IA,
    float direction_joueur
);

#endif