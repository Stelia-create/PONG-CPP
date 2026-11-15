#include<iostream>
#include"parameters.hpp"
#include<random>
#include<vector>
#include<chrono>
#include<thread>
#include<cmath>
using namespace std;

//initialisation des coordonnées de la balle 
vector<int> position_B(){
    int BalleX = W/2 ;
    int BalleY = L/2 ;
    vector<int> coordonnees_balle = {BalleX,BalleY};
    return coordonnees_balle;
}

//initalisation de la vitesse et de l'angle de la balle
vector<int> param_vit(){
    vector<int> val_possible_v_x = {-5,-4,-3,-2,-1,1,2,3,4,5};
    vector<int> val_possible_v_y = {-5,-4,-3,-2,-1,0,1,2,3,4,5};

    //initialiser le générateur de nombre aléatoire
    random_device rd;
    mt19937 gen(rd());

    //indice aléattoire pour chaque vitesse
    uniform_int_distribution<> distrib_v_x(0, val_possible_v_x.size()-1);
    uniform_int_distribution<> distrib_v_y(0, val_possible_v_y.size()-1);

    //choix des vitesses selon les axes
    int v_x = val_possible_v_x[distrib_v_x(gen)];
    int v_y = val_possible_v_y[distrib_v_y(gen)];
    vector<int> couple_de_vitesse = {v_x, v_y};
    
    return couple_de_vitesse;
}

vector<int> couple_de_vitesse = param_vit();
vector<int> coordonnees_balle = position_B();
float direction_IA = nouvellePosition - anciennePosition;
float direction_joueur = nouvellePositionJ - anciennePositionJ;

//gére les mouvements de la balles tant qu'elle est en jeu
void mise_en_mouvement(vector<int>& coord_balle, vector<int>& cpl_vit,vector<int>& coord_raq_D,vector<int>& coord_raq_G, float& direction_IA, float& direction_joueur){
    //la boucle while s'exécute tant que la balle n'est pas passé derrière l'une des raquettes
    while(coord_balle[0]+(rayon+1) < W-sqrt(cpl_vit[0]*cpl_vit[0]) && coord_balle[0]-(rayon+1) > sqrt(cpl_vit[0]*cpl_vit[0])){
        //On met à jour les coordonnées du centre de la balle
        coord_balle[0] += cpl_vit[0];
        coord_balle[1] += cpl_vit[1];
        int bas_balle = coord_balle[1]+(rayon +1);
        int haut_balle = coord_balle[1]-(rayon +1);
        int gauche_balle = coord_balle[0]-(rayon +1);
        int droite_balle = coord_balle[0]+(rayon +1);

        //On gére le cas où la balle touche un mur
        if(haut_balle <= abs(cpl_vit[1]) || bas_balle >= L - abs(cpl_vit[1])){
            cpl_vit[1] = -cpl_vit[1];
        }
        //On gère les intéractions avec les bords de la raquette droite
        if((coord_balle[0]>= coord_raq_D[0] - w/2 && coord_balle[0]<= coord_raq_D[0] + w/2)&&((bas_balle<=coord_raq_D[1]-l/2+(abs(cpl_vit[1])*0.5+1) && bas_balle >=coord_raq_D[1]-l/2-(abs(cpl_vit[1])*0.5+1))|| haut_balle <= coord_raq_D[1]+l/2+(abs(cpl_vit[1])*0.5+1) && haut_balle >=coord_raq_D[1]+l/2-(abs(cpl_vit[1])*0.5+1)))){
            cpl_vit[1] = -cpl_vit[1];
        }
        //On gère les intéractions avec les bords de la raquette gauche
        if((coord_balle[0]>= coord_raq_G[0] - w/2 && coord_balle[0]<= coord_raq_G[0] + w/2)&&((bas_balle<=coord_raq_G[1]-l/2+(abs(cpl_vit[1])*0.5+1) && bas_balle >=coord_raq_G[1]-l/2-(abs(cpl_vit[1])*0.5+1))|| haut_balle <= coord_raq_G[1]+l/2+(abs(cpl_vit[1])*0.5+1) && haut_balle >=coord_raq_G[1]+l/2-(abs(cpl_vit[1])*0.5+1)))){
            cpl_vit[1] = -cpl_vit[1];
        }
        //On gère l'interaction avec la raquette droite
        if((droite_balle >= coord_raq_D[0]-w/2-(1/2)*abs(cpl_vit[0]) && droite_balle <= coord_raq_D[0]-w/2+0.5*abs(cpl_vit[0]))&&(coord_balle[1] >= coord_raq_D[1]-l/2 && coord_balle[1] <= coord_raq_D[1]+l/2)){
            cpl_vit[0] = -cpl_vit[0];
            if(direction_IA > 0 && cpl_vit[1] >=0 ){
                cpl_vit[1] += 1;
            }else(direction_IA > 0 && cpl_vit[1] < 0){
                cpl_vit[1] += 1;
            }else(direction_IA < 0 && cpl_vit[1] < 0){
                cpl_vit[1] -= 1;
            }else(direction_IA < 0 && cpl_vit[1] < 0){
                cpl_vit[1] -= 1;
            }
        }
        //On gère l'interaction avec la raquette gauche
        if((gauche_balle >= coord_raq_G[0]+w/2-(1/2)*abs(cpl_vit[0]) && gauche_balle <= coord_raq_G[0]+w/2+0.5*abs(cpl_vit[0]))&&(coord_balle[1] >= coord_raq_G[1]-l/2 && coord_balle[1] <= coord_raq_G[1]+l/2)){
            cpl_vit[0] = -cpl_vit[0];
            if(direction_joueur > 0 && cpl_vit[1] >=0 ){
                cpl_vit[1] += 1;
            }else(direction_joueur > 0 && cpl_vit[1] < 0){
                cpl_vit[1] += 1;
            }else(direction_joueur < 0 && cpl_vit[1] < 0){
                cpl_vit[1] -= 1;
            }else(direction_joueur < 0 && cpl_vit[1] < 0){
                cpl_vit[1] -= 1;
            }
        }

        //On met en pause la boucle pour que la vitesse de la balle reste constante peu importe le mouvement
        this_thread::sleep_for(chrono::milliseconds(2*sqrt(cpl_vit[0]*cpl_vit[0]+cpl_vit[1]*cpl_vit[1])/W));
    }
}
