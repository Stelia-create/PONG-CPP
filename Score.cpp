#include "Score.hpp"
#include "parameters.hpp"

// Détecte si la balle est sortie du terrain
int detecterPoint(const std::vector<int>& coord_balle)
{
    // La balle est sortie à gauche
    if (coord_balle[0] + rayon < 0)
    {
        return 1; // Point pour le joueur humain
    }

    // La balle est sortie à droite
    if (coord_balle[0] - rayon > W)
    {
        return 2; // Point pour l'ordinateur
    }

    // La balle est toujours dans le terrain
    return 0;
}

// Vérifie si la partie est terminée
bool partieTerminee(int scoreH, int scoreC)
{
    return (scoreH >= 10 || scoreC >= 10);
}
// Replace la balle et les raquettes au centre
void reinitialiserPositions(
    std::vector<int>& coord_balle,
    std::vector<int>& coord_raq_D,
    std::vector<int>& coord_raq_G
)
{
    coord_balle[0] = W / 2;
    coord_balle[1] = L / 2;

    coord_raq_D[0] = W - w / 2;
    coord_raq_D[1] = L / 2;

    coord_raq_G[0] = w / 2;
    coord_raq_G[1] = L / 2;
}