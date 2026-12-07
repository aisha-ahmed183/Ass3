#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Num_Game.h"
#include "Obstacles_Game.h"
#include <iostream>


void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Num() {
    auto ui = std::make_shared<NumConsoleUI>();
    auto board = std::make_shared<NumBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_Obs() {
    auto ui = std::make_shared<ObstaclesConsoleUI>();
    auto board = std::make_shared<ObstaclesBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Numerical Game\n"
            << "3. Obstacles Game\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
                case 2:
                 play_Num();
                break;
            case 3:
             play_Obs();
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}