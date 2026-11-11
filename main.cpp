#include <iostream>
#include "ComputerPlayer.hpp"




int main() {
    std::cout << "Balle au-dessus : "
              << choisirDirection(100, 300) << '\n';

    std::cout << "Balle alignee : "
              << choisirDirection(300, 300) << '\n';

    std::cout << "Balle en dessous : "
              << choisirDirection(500, 300) << '\n';
    std::cout << "Balle tres proche : "
          << choisirDirection(302, 300) << '\n';
    std::cout << "Nouvelle position : "
          << deplacerRaquette(500, 300, 4) << '\n';
    std::cout << "Monter : "
          << deplacerRaquette(100, 300, 4) << '\n';

    std::cout << "Rester immobile : "
              << deplacerRaquette(302, 300, 4) << '\n';
    std::cout << "Descendre : "
          << deplacerRaquette(500, 300, 4) << '\n';

    std::cout << "Monter : "
              << deplacerRaquette(100, 300, 4) << '\n';

    std::cout << "Limite haute : "
              << deplacerRaquette(0, 42, 5) << '\n';

    std::cout << "Limite basse : "
              << deplacerRaquette(590, 558, 5) << '\n';
    std::cout << "Limite haute : "
          << deplacerRaquette(0, 82, 5) << '\n';

    std::cout << "Limite basse : "
              << deplacerRaquette(690, 618, 5) << '\n';
    float balleY = 500;
    float raquetteY = 300;
    float vitesse = 12;
    float vitesseBalleY = -25;

    for (int i = 1; i <= 30; i++) {
//act la pos de la rq
        raquetteY = deplacerRaquette(balleY, raquetteY, vitesse);

        std::cout << "Tour " << i
            << " | Balle : " << balleY
            << " | Raquette : " << raquetteY << '\n';

        // Faire monter la balle pour le prochain tour
        balleY += vitesseBalleY ;

        if (balleY <20) {
            balleY = 20;
            vitesseBalleY = -vitesseBalleY;
        }
        else if (balleY > 680) {
            balleY = 680;
            vitesseBalleY = -vitesseBalleY;
        }
    }
    //test oscillation
    float balleTestY = 300;
    float raquetteTestY = 306;
    float vitesseTest = 12;

    for (int i = 1; i <= 6; i++) {

        raquetteTestY = deplacerRaquette(
            balleTestY, raquetteTestY, vitesseTest
        );

        std::cout << "Test oscillation " << i
                  << " | Raquette : " << raquetteTestY << '\n';
    }
    //cas lim
    std::cout << "Test limite haute : "
          << deplacerRaquette(20, 82, 12) << '\n';

    std::cout << "Test limite basse : "
              << deplacerRaquette(680, 618, 12) << '\n';

    std::cout << "Test depassement vers le bas : "
              << deplacerRaquette(300, 294, 12) << '\n';
    return 0;
}
