#include "parameters.hpp"
#include "comportement_balle.hpp"
#include <cmath>
#include <random>
#include <vector>

using namespace std;

const int bord = 15;

// Initialisation des coordonnées du centre de la balle au milieu du terrain
vector<int> position_B() {
    int BalleX = W / 2;
    int BalleY = L / 2;
    vector<int> coordonnees_balle = {BalleX, BalleY};
    return coordonnees_balle;
}

// Initialisation de la vitesse et de la direction aléatoire de la balle
vector<int> param_vit() {
    vector<int> val_possible_v_x = {-6, -5, -4, 4, 5, 6};
    vector<int> val_possible_v_y = {-5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5};

    // Initialiser le générateur de nombres aléatoires
    random_device rd;
    mt19937 gen(rd());

    // Indice aléatoire pour chaque composante de vitesse
    uniform_int_distribution<size_t> distrib_v_x(0, val_possible_v_x.size() - 1);
    uniform_int_distribution<size_t> distrib_v_y(0, val_possible_v_y.size() - 1);

    // Choix des vitesses selon les axes X et Y
    int v_x = val_possible_v_x[distrib_v_x(gen)];
    int v_y = val_possible_v_y[distrib_v_y(gen)];
    vector<int> couple_de_vitesse = {v_x, v_y};

    return couple_de_vitesse;
}

// Augmente la vitesse de la balle de 1 sur chaque composante
void accelerer(vector<int>& vitesse) {
    vitesse[0] += vitesse[0] > 0 ? 1 : -1;
    if (vitesse[1] != 0) {
        vitesse[1] += vitesse[1] > 0 ? 1 : -1;
    }
}

// Effectue une seule mise à jour de la position et de la vitesse de la balle.
// Conventions communes :
// - Origine (0, 0) en haut à gauche, X vers la droite, Y vers le bas
// - Coordonnées des centres des objets
// - coord_raq_G : ordinateur (à gauche), direction_IA : déplacement réel de l'IA (nouvelleY - ancienneY)
// - coord_raq_D : joueur humain (à droite), direction_joueur : déplacement réel du joueur (nouvelleY - ancienneY)
void mise_en_mouvement(
    vector<int>& coord_balle,
    vector<int>& cpl_vit,
    const vector<int>& coord_raq_D,
    const vector<int>& coord_raq_G,
    float direction_IA,
    float direction_joueur
) {
    if (coord_balle.size() < 2 || cpl_vit.size() < 2 ||
        coord_raq_D.size() < 2 || coord_raq_G.size() < 2) {
        return;
    }

    // Demi-dimensions exactes des raquettes (en double pour éviter la division entière sur w = 25)
    const double demi_largeur_raq = w / 2.0;
    const double demi_hauteur_raq = l / 2.0;

    // Sauvegarde de l'ancienne position horizontale pour vérifier le sens d'approche
    int ancien_x = coord_balle[0];

    // Mise à jour des coordonnées du centre de la balle (un seul pas)
    coord_balle[0] += cpl_vit[0];
    coord_balle[1] += cpl_vit[1];

    double haut_balle = coord_balle[1] - rayon;
    double bas_balle = coord_balle[1] + rayon;
    double gauche_balle = coord_balle[0] - rayon;
    double droite_balle = coord_balle[0] + rayon;

    // --- Collision avec la raquette droite (joueur humain) ---
    double gauche_raq_D = coord_raq_D[0] - demi_largeur_raq;
    double droite_raq_D = coord_raq_D[0] + demi_largeur_raq;
    double haut_raq_D = coord_raq_D[1] - demi_hauteur_raq;
    double bas_raq_D = coord_raq_D[1] + demi_hauteur_raq;

    if (cpl_vit[0] > 0 &&
        ancien_x + rayon <= gauche_raq_D &&
        droite_balle >= gauche_raq_D &&
        bas_balle >= haut_raq_D &&
        haut_balle <= bas_raq_D) {
        // Rebond sur la face avant de la raquette droite (réflexion pure si la raquette est immobile)
        coord_balle[0] = static_cast<int>(floor(gauche_raq_D - rayon));
        cpl_vit[0] = -cpl_vit[0];

        // Modification de la trajectoire selon le mouvement réel de la raquette du joueur humain
        if (direction_joueur > 0) {
            cpl_vit[1] += 1;
        } else if (direction_joueur < 0) {
            cpl_vit[1] -= 1;
        }
    } else if (droite_balle >= gauche_raq_D &&
               gauche_balle <= droite_raq_D &&
               bas_balle >= haut_raq_D &&
               haut_balle <= bas_raq_D) {
        // Rebond sur le bord supérieur ou inférieur de la raquette droite
        if (coord_balle[1] < coord_raq_D[1] && haut_raq_D - rayon - 1 >= rayon + bord) {
            coord_balle[1] = static_cast<int>(floor(haut_raq_D - rayon)) - 1;
            if (cpl_vit[1] > 0) {
                cpl_vit[1] = -cpl_vit[1];
            }
        } else if (coord_balle[1] >= coord_raq_D[1] && bas_raq_D + rayon + 1 <= L - bord - rayon) {
            coord_balle[1] = static_cast<int>(ceil(bas_raq_D + rayon)) + 1;
            if (cpl_vit[1] < 0) {
                cpl_vit[1] = -cpl_vit[1];
            }
        } else {
            coord_balle[0] = static_cast<int>(floor(gauche_raq_D - rayon));
            cpl_vit[0] = -abs(cpl_vit[0]);
        }
    }

    // --- Collision avec la raquette gauche (ordinateur) ---
    double gauche_raq_G = coord_raq_G[0] - demi_largeur_raq;
    double droite_raq_G = coord_raq_G[0] + demi_largeur_raq;
    double haut_raq_G = coord_raq_G[1] - demi_hauteur_raq;
    double bas_raq_G = coord_raq_G[1] + demi_hauteur_raq;

    if (cpl_vit[0] < 0 &&
        ancien_x - rayon >= droite_raq_G &&
        gauche_balle <= droite_raq_G &&
        bas_balle >= haut_raq_G &&
        haut_balle <= bas_raq_G) {
        // Rebond sur la face avant de la raquette gauche (réflexion pure si la raquette est immobile)
        coord_balle[0] = static_cast<int>(ceil(droite_raq_G + rayon));
        cpl_vit[0] = -cpl_vit[0];

        // Modification de la trajectoire selon le mouvement réel de la raquette de l'ordinateur
        if (direction_IA > 0) {
            cpl_vit[1] += 1;
        } else if (direction_IA < 0) {
            cpl_vit[1] -= 1;
        }
    } else if (droite_balle >= gauche_raq_G &&
               gauche_balle <= droite_raq_G &&
               bas_balle >= haut_raq_G &&
               haut_balle <= bas_raq_G) {
        // Rebond sur le bord supérieur ou inférieur de la raquette gauche
        if (coord_balle[1] < coord_raq_G[1] && haut_raq_G - rayon - 1 >= rayon + bord) {
            coord_balle[1] = static_cast<int>(floor(haut_raq_G - rayon)) - 1;
            if (cpl_vit[1] > 0) {
                cpl_vit[1] = -cpl_vit[1];
            }
        } else if (coord_balle[1] >= coord_raq_G[1] && bas_raq_G + rayon + 1 <= L - bord - rayon) {
            coord_balle[1] = static_cast<int>(ceil(bas_raq_G + rayon)) + 1;
            if (cpl_vit[1] < 0) {
                cpl_vit[1] = -cpl_vit[1];
            }
        } else {
            coord_balle[0] = static_cast<int>(ceil(droite_raq_G + rayon));
            cpl_vit[0] = abs(cpl_vit[0]);
        }
    }

    // --- Rebonds sur les murs supérieur et inférieur ---
    if (coord_balle[1] - rayon <= bord) {
        coord_balle[1] = rayon + bord;
        if (cpl_vit[1] < 0) {
            cpl_vit[1] = -cpl_vit[1];
        }
    } else if (coord_balle[1] + rayon >= L - bord) {
        coord_balle[1] = L - bord - rayon;
        if (cpl_vit[1] > 0) {
            cpl_vit[1] = -cpl_vit[1];
        }
    }
}
