#include <iostream>

//fonction qui décide si la raquette doit monter, descendre ou rester immobile
int choisirDirection(float balleY, float raquetteY) {
    if ( balleY <  raquetteY-5) {
        return -1 ;
    }else if (balleY >  raquetteY+5) {
        return 1 ;
    }else {
        return 0;
    }
}

float deplacerRaquette(float balleY, float raquetteY, float vitesse) {

    int direction = choisirDirection(balleY, raquetteY);
    raquetteY += direction * vitesse;
    if (raquetteY < 40) {
        raquetteY = 40;
    } else if (raquetteY > 560) {
        raquetteY = 560;
    }
    return raquetteY;
}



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

    float balleY = 500;
    float raquetteY = 300;
    float vitesse = 4;

    for (int i = 1; i <= 5; i++) {
//act la pos de la rq
        raquetteY = deplacerRaquette(balleY, raquetteY, vitesse);

        std::cout << "Tour " << i
            << " | Balle : " << balleY
            << " | Raquette : " << raquetteY << '\n';

        // Faire monter la balle pour le prochain tour
        balleY -= 60;
    }
    return 0;
}
