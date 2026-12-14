#include <iostream>
#include <vector>
#include <opencv2/highgui.hpp>

#include "parameters.hpp"
#include "JoueurHumain.hpp"
#include "ComputerPlayer.hpp"
#include "Score.hpp"
#include "Clavier.hpp"
#include "screenLea.hpp"
#include "comportement_balle.hpp"
#include <cstdlib>

int main()
{
#ifdef __linux__
    setenv("QT_QPA_PLATFORM", "xcb", 0);
#endif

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
    float vitesseIA = 4;

    int images = 0;
    int niveau = 0;

    // Affichage de l'écran de départ
    affichageDebutPartie();

    //
    bool enPause = false;


    // Boucle principale : le jeu continue jusqu'à 10 points
    while (!partieTerminee(scoreH, scoreC))
    {
        // Lire les touches du clavier
        int touche = cv::waitKeyEx(15);

        // Quitter avec Echap
        if (touche == 27)
        {
            break;
        } // appuyer sur P pour activer ou desactiver la pause 
        if (touche == 'p' || touche == 'P') {
        enPause = !enPause;
     }
     // is game is paused , display image pause and ignore les deplacements 
        if (enPause) {
        affichagePause();
        continue;
     }

        // Accepter les majuscules et les minuscules
        if (touche == 'Z' || touche == 65362 || touche == 2490368)
        {
            touche = 'z';
        }
        else if (touche == 'S' || touche == 65364 || touche == 2621440)
        {
            touche = 's';
        }

        int mouvementJoueur = 0;

        if (toucheEnfoncee("z") || toucheEnfoncee("Up"))
        {
            mouvementJoueur = 'z';
        }
        else if (toucheEnfoncee("s") || toucheEnfoncee("Down"))
        {
            mouvementJoueur = 's';
        }
        else if (touche == 'z' || touche == 's')
        {
            mouvementJoueur = touche;
        }


        images++;
        if (images % 200 == 0)
        {
            niveau++;
            vitesseIA++;
            vitesseJoueur += 2;
            accelerer(vitesseBalle);
        }

        // Sauvegarder les anciennes positions des raquettes
        int ancienneYJoueur = raquetteDroite[1];
        int ancienneYIA = raquetteGauche[1];

        // Déplacement de la raquette humaine
        raquetteDroite[1] = deplacerRaquette(
            mouvementJoueur,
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
            for (int i = 0; i < niveau; i++)
            {
                accelerer(vitesseBalle);
            }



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
            for (int i = 0; i < niveau; i++)
            {
                accelerer(vitesseBalle);
            }

            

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