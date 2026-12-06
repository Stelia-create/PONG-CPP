//
// Created by stell on 10/11/2026.
//
#include "ComputerPlayer.hpp"
#include "include/parameters.hpp"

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
    const float limiteHaute = l / 2.0f;
    const float limiteBasse = L - limiteHaute;

    int direction = choisirDirection(balleY, raquetteY);
    raquetteY += direction * vitesse;
    // Si la raquette a dépassé la balle en montant
    if (direction == -1 && raquetteY < balleY) {
        raquetteY = balleY;
    }
    // Si la raquette a dépassé la balle en descendant
    else if (direction == 1 && raquetteY > balleY) {
        raquetteY = balleY;
    }
    if (raquetteY < limiteHaute) {
        raquetteY = limiteHaute;
    } else if (raquetteY > limiteBasse) {
        raquetteY = limiteBasse;
    }
    return raquetteY;
}
