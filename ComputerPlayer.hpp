#ifndef UNTITLED1_COMPUTERPLAYER_H
#define UNTITLED1_COMPUTERPLAYER_H

// Décide si la raquette doit monter, descendre ou rester immobile
int choisirDirection(float balleY, float raquetteY);

// Calcule la nouvelle position de la raquette
float deplacerRaquette(float balleY, float raquetteY, float vitesse);

#endif
