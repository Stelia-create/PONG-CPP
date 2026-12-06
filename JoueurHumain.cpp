#include "JoueurHumain.hpp"
#include "parameters.hpp"

int vitesseJoueur = 10;

int deplacerRaquette(int touche, int y)
{
    // Monter avec Z
    if (touche == 'z')
    {
        y = y - vitesseJoueur;
    }

    // Descendre avec S
    else if (touche == 's')
    {
        y = y + vitesseJoueur;
    }

    // Limite supérieure
    if (y < l/2)
    {
        y = l/2;
    }

    // Limite inférieure
    if (y > L - l/2)
    {
        y = L - l/2;
    }

    return y;
}