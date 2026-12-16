#include "4x4Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== Board4x4 ====================

Board4x4::Board4x4()
    : bgf::Board<char>(4, 4, BLANK) {
        board[0][0] = 'O';
        board[0][2] = 'O';
        board[0][1] = 'X';
        board[0][3] = 'X';
        board[3][0] = 'X';
        board[3][2] = 'X';
        board[3][1] = 'O';
        board[3][3] = 'O';

}

bool Board4x4::update_board(const bgf::Move<char>& move) {
    int x1 = move.get_x();
    int y1 = move.get_y();
    if(!move.has_origin()) return false;
    int x0 = *move.get_from_x();
    int y0 = *move.get_from_y();
    char sym = move.get_symbol();
    if (!in_bounds(x0, y0) || !in_bounds(x1, y1) || board[x1][y1] != BLANK || (std::abs(x1 - x0) + std::abs(y1 - y0) != 1) || !(board[x0][y0] == sym)) {
        return false;
    }

    board[x1][y1] = sym;
    board[x0][y0] = BLANK;
    ++n_moves;
    return true;
}


bool Board4x4::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 4; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)
        || (board[i][1] == s && board[i][2] == s && board[i][3] == s) ||
            (board[1][i] == s && board[2][i] == s && board[3][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
        (board[1][1] == s && board[2][2] == s && board[3][3] == s) ||
        (board[1][0] == s && board[2][1] == s && board[3][2] == s) ||
        (board[0][1] == s && board[1][2] == s && board[2][3] == s) ||
        (board[0][3] == s && board[1][2] == s && board[2][1] == s) ||
        (board[1][2] == s && board[2][1] == s && board[3][0] == s) ||
        (board[1][3] == s && board[2][2] == s && board[3][1] == s);
}

bool Board4x4::is_draw(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    char opp = (s == 'O')? 'X' : 'O';
    return !is_win(player) && (get_valid_moves(opp).empty());
}

std::vector<bgf::Move<char>> Board4x4::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == symbol) {
                if ((in_bounds(i-1, j) && board[i-1][j] == BLANK))
                {
                    moves.emplace_back(i-1, j, symbol, i, j);
                }
                if ((in_bounds(i, j-1)) && board[i][j-1] == BLANK)
                {
                    moves.emplace_back(i, j-1, symbol, i, j);
                }

                if ((in_bounds(i+1, j)) && board[i+1][j] == BLANK)
                {
                    moves.emplace_back(i+1, j, symbol, i, j);
                }
                
                if ((in_bounds(i, j+1)) && board[i][j+1] == BLANK)
                {
                    moves.emplace_back(i, j+1, symbol, i, j);
                }
                
                
            }
        }
    }
    return moves;
}

// ==================== ConsoleUI4x4 ====================

ConsoleUI4x4::ConsoleUI4x4()
    : bgf::ConsoleUI<char>(4) {
}

bgf::PlayerType ConsoleUI4x4::prompt_player_type_no_ai(const std::string& label) {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> ConsoleUI4x4::setup_players() {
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
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> ConsoleUI4x4::get_human_move(const bgf::Player<char>& player) {
    int x1, y1, x0, y0;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter old_x, old_y, new_x, and new_y (0 to 3): ";

    while (!(std::cin >> x0 >> y0 >> x1 >> y1) || x0 < 0 || x0 > 3 || y0 < 0 || y0 > 3 || x1 < 0 || x1 > 3 || y1 < 0 || y1 > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter four numbers between 0 and 3: ";
    }

    return bgf::Move<char>(x1, y1, player.get_symbol(), x0, y0);
}
