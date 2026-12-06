#ifndef COMPUTERPLAYER_HPP
#define COMPUTERPLAYER_HPP

// Convention commune :
// Les positions verticales sont celles des centres des objets
// Elles sont exprimées en pixels
// L'axe Y augmente vers le bas du terrain

// Choisit la direction de la raquette de l'ordinateur
//
// balleY    : position verticale du centre de la balle
// raquetteY : position verticale du centre de la raquette
//
// Retour :
// -1 : monter
//  0 : rester immobile si l'écart est inférieur ou égal à 5 pixel
//  1 : descendre

int choisirDirection(float balleY, float raquetteY);

// Calcule la nouvelle position de la raquette de l'ordinateur

// balleY    : position verticale du centre de la balle
// raquetteY : position actuelle du centre de la raquette
// vitesse   : déplacement maximal autorisé en pixels PAR APPEL (Ce n'est pas une vitesse en pixels par seconde)

// Conditions d'utilisation :
// 1/ vitesse doit être positive ou nulle
// 2/ La raquetteY doit initialement être dans les limites du terrain

// La fonction évite de dépasser la position visée et respecte les limites calculées avec L et l dans include/parameters.hpp

// Retour : nouvelle position verticale du centre de la raquette
// Le programme appelant doit enregistrer cette valeur
// Le déplacement réel vaut : nouvelle position - ancienne position
float deplacerRaquette(float balleY,float raquetteY,float vitesse);

#endif