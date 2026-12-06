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

// Fonctions du module de physique de Clément
std::vector<int> position_B();

std::vector<int> param_vit();

void mise_en_mouvement(
    std::vector<int>& coord_balle,
    std::vector<int>& cpl_vit,
    const std::vector<int>& coord_raq_D,
    const std::vector<int>& coord_raq_G,
    float direction_IA,
    float direction_joueur
);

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


    // Vitesse de la balle générée par le module de Clément
    std::vector<int> vitesseBalle = param_vit();

    // Vitesse de déplacement de l'ordinateur
    float vitesseIA = 6;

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


        // Sauvegarder les anciennes positions des raquettes
        int ancienneYJoueur = raquetteDroite[1];
        int ancienneYIA = raquetteGauche[1];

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

        // Calculer les déplacements réels des raquettes
        float deplacementJoueur = raquetteDroite[1] - ancienneYJoueur;
        float deplacementIA = raquetteGauche[1] - ancienneYIA;


        // Mise à jour de la balle avec le module de Clément
        mise_en_mouvement(balle,vitesseBalle,raquetteDroite,raquetteGauche,deplacementIA,deplacementJoueur);


        // Détecter si la balle est sortie du terrain
        int point = detecterPoint(balle);


        // Point marqué par le joueur humain
        if (point == 1)
        {
            scoreH++;

            // Nouvelle vitesse aléatoire
            vitesseBalle = param_vit();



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

            // Nouvelle vitesse aléatoire
            vitesseBalle = param_vit();

            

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
        // Attendre Espace après chaque point
        if (point != 0 && !partieTerminee(scoreH, scoreC)) {
            affichageDebutPartie();
        }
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
