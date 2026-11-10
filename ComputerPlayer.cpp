//
// Created by stell on 10/11/2026.
//
#include "ComputerPlayer.hpp"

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
