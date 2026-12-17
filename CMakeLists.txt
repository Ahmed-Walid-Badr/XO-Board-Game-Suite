cmake_minimum_required(VERSION 4.1)
project(XO_Board_Game_Suite)

set(CMAKE_CXX_STANDARD 17)

include_directories(.)

add_executable(XO_Board_Game_Suite
        main.cpp
        BoardGame_Framework.h
        FourByFour_XO.cpp
        FourByFour_XO.h
        Pyramid_XO.cpp
        Pyramid_XO.h
        StandardConsoleUI.cpp
        StandardConsoleUI.h
        MinMaxPlayer.h
        Four_XO.cpp
        Four_XO.h
        Obstacle_XO.cpp
        Obstacle_XO.h
        SUS_XO.cpp
        SUS_XO.h
        MisereXO.cpp
        MisereXO.h
        Memory_XO.h
        Memory_XO.cpp
        DiamondXO.h
        DiamondXO.cpp
        XO_Game.h
        XO_Game.cpp)
