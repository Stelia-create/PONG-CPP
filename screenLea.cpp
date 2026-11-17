#include <opencv2/imgproc.hpp>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include "parameters.hpp"

int main(){


cv::Mat terrain(L,W,CV_8UC3,cv::Scalar(203,190,255)); //pink
for (int i=0;i<701;i++){
cv::line(terrain,cv::Point(500,i),cv::Point(500,i+17),cv::Scalar(60,20,120),1 ,cv::FILLED , 0 ); }

//raquette

//on definit la position en fonction des dimensions du terrain 
cv::rectangle(terrain,cv::Point((10*W)/100,(L-l)/2),cv::Point(((10*W)/100)+w,(L+l)/2),cv::Scalar(255,255,255),cv::FILLED);
cv::rectangle(terrain,cv::Point( ( W-( 10*W )/100 )-w ,(L-l)/2),cv::Point( 1-(10*W)/100 , (L+l)/2 ),cv::Scalar(255,255,255) ,cv::FILLED);


cv::circle(terrain,cv::Point(W/2,L/2),rayon,cv::Scalar(60,20,120),cv::FILLED);

//affichage score et noms

//affichage de l'image 
cv::imshow("Pong",terrain);// affiche le window et le terrain 
cv::waitKey(0);//


}


