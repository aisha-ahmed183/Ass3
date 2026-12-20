#include "5x5_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== 5x5Board ====================

Board5x5::Board5x5()
    : bgf::Board<char>(5, 5, BLANK) {
}

int Board5x5::count(char symbol) const
{
    int count=0;
    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};
    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < columns; ++j)
        {
            for (int k = 0; k < 4; ++k){
                int ei = i + 2*dx[k];
                int ej = j + 2*dy[k];
                if (!in_bounds(ei,ej))continue;
                if (board[i][j] == symbol&&board[i+dx[k]][j+dy[k]]==symbol&&
                    board[ei][ej]==symbol)
                    ++count;
            }
        }
    }
    return count;
}

bool Board5x5::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool Board5x5::is_win(const bgf::Player<char>& player) const{
    if (n_moves <24) return false;
    char player1 = player.get_symbol();
    char player2 = (player1=='X')?'O':'X';
    return count(player1) > count(player2);
}

bool Board5x5::is_lose(const bgf::Player<char>& player) const
{
    if (n_moves <24) return false;
    char player1 = player.get_symbol();
    char player2 = (player1=='X')?'O':'X';
    return count(player1) < count(player2);
}

bool Board5x5::is_draw(const bgf::Player<char>& player) const {
    if (n_moves <24) return false;
    return count('X')==count('O');
}

std::vector<bgf::Move<char>> Board5x5::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves>=24) return moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== 5x5ConsoleUI ====================

ConsoleUI5x5::ConsoleUI5x5()
    : bgf::ConsoleUI<char>(3) {
}
bgf::PlayerType ConsoleUI5x5::prompt_player_type_no_ai(const std::string& label) {
    std::cout << "Choose " << label << " type:\n"
              << "1. Human\n"
              << "2. Random Computer\n> ";
    int choice = 1;
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }
    return (choice == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ConsoleUI5x5::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type_no_ai(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X",'X' ),
        create_player("Player O",'O')
    };
}

std::optional<bgf::Move<char>> ConsoleUI5x5::get_human_move(const bgf::Player<char>& player) {
    int x, y ;
    std::cout << "\n" << player.get_name()
        << ", enter x and y (0 to 4) : ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter x , y between 0 and 4 ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
