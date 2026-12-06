cmake_minimum_required(VERSION 3.20)
project(Pong LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
# Rechercher OpenCV
find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui)
# Fichiers du jeu PONG
add_executable(Pong
        main.cpp
        ComputerPlayer.cpp
        JoueurHumain.cpp
        Score.cpp
        Clavier.cpp
        screenLea.cpp
        comportement_balle.cpp)
# Accès aux fichiers d'en-tête
target_include_directories(Pong PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include" ${OpenCV_INCLUDE_DIRS})
# Lier OpenCV au programme
target_link_libraries(Pong PRIVATE ${OpenCV_LIBS})
if(UNIX AND NOT APPLE)
    target_link_libraries(Pong PRIVATE X11)
endif()
