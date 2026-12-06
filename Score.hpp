#ifndef SCORE_HPP
#define SCORE_HPP

#include <vector>

// Détecte si la balle est sortie du terrain
int detecterPoint(const std::vector<int>& coord_balle);

// Vérifie si un joueur a gagné
bool partieTerminee(int scoreH, int scoreC);

// Réinitialise les positions après un point
void reinitialiserPositions(
    std::vector<int>& coord_balle,
    std::vector<int>& coord_raq_D,
    std::vector<int>& coord_raq_G
);

#endif