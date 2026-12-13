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
        MinMaxPlayer.h)
