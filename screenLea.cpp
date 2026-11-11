#include <opencv2/imgproc.hpp>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <iostream>
#include "parameters.hpp"
int main(){


cv::Mat terrain(L,W,CV_8UC3,cv::Scalar(203,190,255)); //pink


//on definit la position en fonction des dimensions du terrain 
cv::rectangle(terrain,cv::Point((10*W)/100,(L-l)/2),cv::Point(((10*W)/100)+w,(L+l)/2),cv::Scalar(255,255,255),cv::FILLED);
cv::rectangle(terrain,cv::Point( ( W-( 10*W )/100 )-w ,(L-l)/2),cv::Point( 1-(10*W)/100 , (L+l)/2 ),cv::Scalar(255,255,255) ,cv::FILLED);


cv::circle(terrain,cv::Point(W/2,L/2),rayon,cv::Scalar(60,20,120),cv::FILLED);

//affichage score et noms

}


