cmake_minimum_required(VERSION 3.20)
project(XO_Board_Game_Suite)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(XO_Board_Game_Suite
        main.cpp
        FiveByFiveBoard.cpp
        InfinityBoard.cpp
        UltimateBoard.cpp
        WordBoard.cpp
        UltimateBoard.cpp
        main.cpp
        InfinityBoard.h
        StandardConsoleUI.h
        StandardConsoleUI.cpp
        WordBoard.h
        WordConsoleUI.h
        WordConsoleUI.cpp
)
