cmake_minimum_required(VERSION 4.1)
project(ass3oop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ass3oop
        main.cpp
        ../SUS.cpp
        ../SUS.h
        ../FourInARow.cpp
        ../FourInARow.h
        ../5x5_Game.cpp
        ../5x5_Game.h
        ../Word_Game.cpp
        ../Word_Game.h
        Misere_TicTacToe.cpp
        Misere_TicTacToe.h
        Diamond_TicTacToe.cpp
        Diamond_TicTacToe.h
        ../4x4Game.cpp
        ../4x4Game.h
        ../PyramidGame.cpp
        ../PyramidGame.h
        Num_Game.cpp
        Num_Game.h
        Obstacles_Game.cpp
        Obstacles_Game.h
        Infinity_TicTacToe.cpp
        Infinity_TicTacToe.h
        Ultimate_TicTacToe.cpp
        Ultimate_TicTacToe.h
        ../MemoryTicTacToe.cpp
        ../MemoryTicTacToe.h
)
