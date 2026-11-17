#include <opencv2/imgproc.hpp>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include "parameters.hpp"

int main(){


cv::Mat terrain(L,W,CV_8UC3,cv::Scalar(203,190,255)); //pink

//pour créer la ligne discontinue au milieu du terrain
for (int i=0;i<701;i++){
cv::line(terrain,cv::Point(W/2,i),cv::Point(W/2,i+17),cv::Scalar(60,20,120),1 ,cv::FILLED , 0 );
cv::line(terrain,cv::Point(W/2,i+7),cv::Point(W/2,i+24),cv::Scalar(60,20,120),1,cv::FILLED,0); }  

//les bords
cv::line(terrain,cv::Point(0,0),cv::Point(0,W),cv::Scalar(255,255,255),30,cv::FILLED,0);//le bord du haut
cv::line(terrain,cv::Point(L,0),cv::Point(L,W),cv::Scalar(255,255,255),30,cv::FILLED,0);//le bord du bas 

//on definit la position en fonction des dimensions du terrain 
cv::rectangle(terrain,cv::Point((10*W)/100,(L-l)/2),cv::Point(((10*W)/100)+w,(L+l)/2),cv::Scalar(255,255,255),cv::FILLED);
cv::rectangle(terrain,cv::Point( ( W-( 10*W )/100 )-w ,(L-l)/2),cv::Point( 1-(10*W)/100 , (L+l)/2 ),cv::Scalar(255,255,255) ,cv::FILLED);


cv::circle(terrain,cv::Point(W/2,L/2),rayon,cv::Scalar(60,20,120),cv::FILLED);

//affichage score et noms
cv::putText(terrain,"COMPUTER",cv::Point(150,40),cv::FONT_HERSHEY_SCRIPT_SIMPLEX,3,cv::Scalar(60,20,120),3,cv::LINE_8,false );
cv::putText(terrain,"Player2",cv::Point(800,40),cv::FONT_HERSHEY_SCRIPT_SIMPLEX,3,cv::Scalar(60,20,120),3,cv::LINE_8,false );


//affichage de l'image 
imshow("Pong", terrain);// affiche le window et le terrain 
cv::waitKey();


}


