#include "../BoardGame_Framework.h"
#include "../4x4Game.h"
#include "../5x5_Game.h"
#include "../FourInARow.h"
#include "../MemoryTicTacToe.h"
#include "../PyramidGame.h"
#include "../SUS.h"
#include "../Word_Game.h"
#include "Diamond_TicTacToe.h"
#include "Infinity_TicTacToe.h"
#include "Misere_TicTacToe.h"
#include "Num_Game.h"
#include "Obstacles_Game.h"
#include "Ultimate_TicTacToe.h"
#include <iostream>
#include <limits>

namespace {

template <typename Symbol, typename BoardType, typename UIType>
void play_game() {
    auto ui = std::make_shared<UIType>();
    auto board = std::make_shared<BoardType>();
    auto players = ui->setup_players();
    bgf::GameEngine<Symbol> game(board, players, ui);
    game.run();
}

}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
                  << "       FCAI Board Games\n"
                  << "==============================\n"
                  << "1. SUS\n"
                  << "2. Four-in-a-row\n"
                  << "3. 5x5 Tic-Tac-Toe\n"
                  << "4. Word Tic-Tac-Toe\n"
                  << "5. Misère Tic-Tac-Toe\n"
                  << "6. Diamond Tic-Tac-Toe\n"
                  << "7. 4x4 Tic-Tac-Toe\n"
                  << "8. Pyramid Tic-Tac-Toe\n"
                  << "9. Numerical Tic-Tac-Toe (Group)\n"
                  << "10. Obstacles Tic-Tac-Toe (Group)\n"
                  << "11. Infinity Tic-Tac-Toe (Group)\n"
                  << "12. Ultimate Tic-Tac-Toe (Group)\n"
                  << "13. Memory Tic-Tac-Toe (Group)\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Try again.\n";
            continue;
        }

        switch (choice) {
        case 0:
            return 0;
        case 1:
            play_game<char, SUSBoard, SUSConsoleUI>();
            break;
        case 2:
            play_game<char, FourInARowBoard, FourInARowConsoleUI>();
            break;
        case 3:
            play_game<char, Board5x5, ConsoleUI5x5>();
            break;
        case 4:
            play_game<char, WordBoard, WordConsoleUI>();
            break;
        case 5:
            play_game<char, MisereTicTacToeBoard, MisereTicTacToeConsoleUI>();
            break;
        case 6:
            play_game<char, DiamondTicTacToeBoard, DiamondTicTacToeConsoleUI>();
            break;
        case 7:
            play_game<char, Board4x4, ConsoleUI4x4>();
            break;
        case 8:
            play_game<char, PyramidBoard, PyramidConsoleUI>();
            break;
        case 9:
            play_game<int, NumBoard, NumConsoleUI>();
            break;
        case 10:
            play_game<int, ObstaclesBoard, ObstaclesConsoleUI>();
            break;
        case 11:
            std::cout << "Each player keeps only their three most recent marks.\n";
            play_game<char, InfinityTicTacToeBoard, InfinityTicTacToeConsoleUI>();
            break;
        case 12:
            std::cout << "Your move sends your opponent to the matching mini-board; "
                         "if it is closed, they may choose any open mini-board.\n";
            play_game<char, UltimateTicTacToeBoard, UltimateTicTacToeConsoleUI>();
            break;
        case 13:
            play_game<char, MemoryTicTacToeBoard, MemoryTicTacToeConsoleUI>();
            break;
        default:
            std::cout << "Invalid choice. Enter a number from 0 to 13.\n";
            break;
        }
    }
    return 0;
}
