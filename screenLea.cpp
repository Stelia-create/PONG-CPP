#include <opencv2/imgproc.hpp>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include<vector> // les positions des raquettes et la balle sont des vecteurs 
#include "parameters.hpp"
#include "screenLea.hpp"
#include<string> //a fin de pouvoir utiliser to_string 



void affichageDebutPartie(){
    cv::Mat debut(L,W,CV_8UC3,cv::Scalar(203,190,255));//pink background
    cv::putText(debut,"PONG",cv::Point(W/3,L/3),cv::FONT_HERSHEY_SCRIPT_SIMPLEX,4,cv::Scalar(60,20,120),3,cv::LINE_AA,false);
    
//decoration
    cv::rectangle(debut,cv::Point(280,300),cv::Point(720,380),cv::Scalar(60,20,120),cv::FILLED,cv::LINE_AA,0);
    cv::putText(debut,"press SPACE to play!",cv::Point(W/3,L/2),cv::FONT_HERSHEY_SCRIPT_SIMPLEX,1,cv::Scalar(203,190,255),2,cv::LINE_AA,false);
    cv::arrowedLine(debut,cv::Point(150,340),cv::Point(260,340),cv::Scalar(60,20,120),3);
    cv::arrowedLine(debut,cv::Point(850,340),cv::Point(740,340),cv::Scalar(60,20,120),3);
cv::imshow("Pong",debut);
    // Attendre que le joueur appuie sur Espace
    while (cv::waitKey(0) != 32) {
        // On attend la touche Espace
    }
}
void affichageTerrain(const std::vector<int> &coord_balle,const std::vector<int>& coord_raq_D,const std::vector<int>& coord_raq_G,int scoreC,int scoreH){
   cv::Mat terrain(L,W,CV_8UC3,cv::Scalar(203,190,255));//pink terrain
   //pour créer la ligne discontinue au milieu du terrain
  for (int i=0;i<L;i+=30){
  cv::line(terrain,cv::Point(W/2,i),cv::Point(W/2,i+17),cv::Scalar(60,20,120),1 ,cv::LINE_AA , 0 );
 }  
 //les bords
cv::line(terrain,cv::Point(0,0),cv::Point(W,0),cv::Scalar(255,255,255),30,cv::LINE_AA,0);//le bord du haut
cv::line(terrain,cv::Point(0,L),cv::Point(W,L),cv::Scalar(255,255,255),30,cv::LINE_AA,0);//le bord du bas

// les raquettes ( leur positions ne sont pas fixes )

cv::rectangle(terrain,cv::Point(coord_raq_G[0]-(w/2),coord_raq_G[1]-(l/2)),cv::Point(coord_raq_G[0]+ (w/2) , coord_raq_G[1]+ (l/2)),cv::Scalar(255,255,255),cv::FILLED);
cv::rectangle(terrain,cv::Point(coord_raq_D[0]-(w/2),coord_raq_D[1]-(l/2)),cv::Point(coord_raq_D[0]+(w/2),coord_raq_D[1]+(l/2)),cv::Scalar(255,255,255) ,cv::FILLED);

// la balle(position variante)
cv::circle(terrain,cv::Point(coord_balle[0], coord_balle[1]),rayon,cv::Scalar(60,20,120),cv::FILLED);//position adaptée au code de clement 

//affichage score et noms
cv::putText(terrain,"COMPUTER",cv::Point(150,40),cv::FONT_HERSHEY_SCRIPT_SIMPLEX,1,cv::Scalar(60,20,120),3,cv::LINE_AA,false );
cv::putText(terrain,"Player2",cv::Point(800,40),cv::FONT_HERSHEY_SCRIPT_SIMPLEX,1,cv::Scalar(60,20,120),3,cv::LINE_AA,false );

cv::putText(terrain,std::to_string(scoreC),cv::Point(W/4,100),cv::FONT_HERSHEY_SIMPLEX,2,cv::Scalar(60,20,120),3,cv::LINE_AA);
cv::putText(terrain,std::to_string(scoreH),cv::Point(3*(W/4),100),cv::FONT_HERSHEY_SIMPLEX,2,cv::Scalar(60,20,120),3,cv::LINE_AA);
//affichage de l'image 
cv::imshow("Pong", terrain);// affiche le window et le terrain

}

//affichage de l'image PAUSE 
void affichagePause(){
    cv::Mat pause(L,W,CV_8UC3,cv::Scalar(60,20,120));
     cv::putText(pause,"PAUSE",cv::Point(W/3,L/2),cv::FONT_HERSHEY_SIMPLEX,3,cv::Scalar(203,190,255),3,cv::LINE_AA);
     cv::putText(pause,"Press SPACE to resume",cv::Point(W/4,3*L/4),cv::FONT_HERSHEY_SIMPLEX,1,cv::Scalar(203,190,255),2,cv::LINE_AA);

     cv::imshow("Pong",pause);
     cv::waitKey();
}
void afficherFinPartie(int scoreH,int scoreC){
    cv::Mat fin(L,W,CV_8UC3,cv::Scalar(203,190,255));
    if ( scoreH > scoreC ){
        cv::putText(fin,"YOU WIN :)",cv::Point(W/3,L/2), cv::FONT_HERSHEY_SCRIPT_SIMPLEX,3,cv::Scalar(60,20,120),3,cv::LINE_AA,false);
    }
    else{
        cv::putText(fin,"YOU LOSE :(",cv::Point(W/2,L/2), cv::FONT_HERSHEY_SCRIPT_SIMPLEX,3,cv::Scalar(60,20,120),3,cv::LINE_AA,false);
    }
cv::imshow("Pong",fin);
cv::waitKey();

} 
