cmake_minimum_required(VERSION 3.20)
project(untitled1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
# Rechercher OpenCV²²
find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui)
# Fichiers du jeu PONG
add_executable(untitled1
        main.cpp
        ComputerPlayer.cpp
        JoueurHumain.cpp
        Score.cpp
        screenLea.cpp
        comportement_balle.cpp
        clavier.cpp)
# Accès aux fichiers d'en-tête
target_include_directories(untitled1 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include" ${OpenCV_INCLUDE_DIRS})
# Lier OpenCV au programme
target_link_libraries(untitled1 PRIVATE ${OpenCV_LIBS})