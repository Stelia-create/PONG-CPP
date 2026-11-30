#include <iostream>
#include <vector>
#include <opencv2/highgui.hpp>

#include "parameters.hpp"
#include "JoueurHumain.h"
#include "ComputerPlayer.hpp"
#include "Score.h"

// Fonctions définies dans screenLea.cpp
void affichageDebutPartie();

void affichageTerrain(
    const std::vector<int>& coord_balle,
    const std::vector<int>& coord_raq_D,
    const std::vector<int>& coord_raq_G,
    int scoreC,
    int scoreH
);

void afficherFinPartie(int scoreH, int scoreC);


int main()
{
    // Initialisation des scores
    int scoreH = 0;
    int scoreC = 0;

    // Position initiale de la balle
    std::vector<int> balle = {W / 2, L / 2};

    // Position initiale de la raquette du joueur humain (droite)
    std::vector<int> raquetteDroite = {W - w / 2, L / 2};

    // Position initiale de la raquette de l'ordinateur (gauche)
    std::vector<int> raquetteGauche = {w / 2, L / 2};

    // Vitesse initiale de la balle
    int vx = 5;
    int vy = 3;

    // Vitesse de déplacement de l'ordinateur
    float vitesseIA = 4;

    // Affichage de l'écran de départ
    affichageDebutPartie();


    // Boucle principale : le jeu continue jusqu'à 10 points
    while (!partieTerminee(scoreH, scoreC))
    {
        // Lire les touches du clavier
        int touche = cv::waitKey(15);

        // Quitter avec Echap
        if (touche == 27)
        {
            break;
        }

        // Accepter les majuscules et les minuscules
        if (touche == 'Z')
        {
            touche = 'z';
        }
        else if (touche == 'S')
        {
            touche = 's';
        }


        // Déplacement de la raquette humaine
        raquetteDroite[1] = deplacerRaquette(
            touche,
            raquetteDroite[1]
        );

        // Déplacement de la raquette de l'ordinateur
        raquetteGauche[1] = deplacerRaquette(
            balle[1],
            raquetteGauche[1],
            vitesseIA
        );


        // Sauvegarder l'ancienne position horizontale de la balle
        int ancienneX = balle[0];

        // Déplacer la balle
        balle[0] += vx;
        balle[1] += vy;


        // Rebond sur le mur supérieur
        if (balle[1] - rayon <= 0)
        {
            balle[1] = rayon;
            vy = -vy;
        }

        // Rebond sur le mur inférieur
        if (balle[1] + rayon >= L)
        {
            balle[1] = L - rayon;
            vy = -vy;
        }


        // Collision avec la raquette gauche (ordinateur)
        if (vx < 0 &&
            ancienneX - rayon >= raquetteGauche[0] &&
            balle[0] - rayon <= raquetteGauche[0] + w / 2 &&
            balle[1] + rayon >= raquetteGauche[1] - l / 2 &&
            balle[1] - rayon <= raquetteGauche[1] + l / 2)
        {
            vx = -vx;
        }


        // Collision avec la raquette droite (joueur humain)
        if (vx > 0 &&
            ancienneX + rayon <= raquetteDroite[0] &&
            balle[0] + rayon >= raquetteDroite[0] - w / 2 &&
            balle[1] + rayon >= raquetteDroite[1] - l / 2 &&
            balle[1] - rayon <= raquetteDroite[1] + l / 2)
        {
            vx = -vx;
        }


        // Détecter si la balle est sortie du terrain
        int point = detecterPoint(balle);


        // Point marqué par le joueur humain
        if (point == 1)
        {
            scoreH++;

            // La balle repart vers la gauche
            vx = -5;
            vy = 3;

            // Réinitialiser les positions
            reinitialiserPositions(
                balle,
                raquetteDroite,
                raquetteGauche
            );
        }

        // Point marqué par l'ordinateur
        else if (point == 2)
        {
            scoreC++;

            // La balle repart vers la droite
            vx = 5;
            vy = 3;

            // Réinitialiser les positions
            reinitialiserPositions(
                balle,
                raquetteDroite,
                raquetteGauche
            );
        }


        // Afficher le terrain et les scores
        affichageTerrain(
            balle,
            raquetteDroite,
            raquetteGauche,
            scoreC,
            scoreH
        );
    }


    // Afficher l'écran de fin si un joueur a atteint 10 points
    if (partieTerminee(scoreH, scoreC))
    {
        afficherFinPartie(scoreH, scoreC);
    }

    // Fermer les fenêtres OpenCV
    cv::destroyAllWindows();

    return 0;
}