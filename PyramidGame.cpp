#include "PyramidGame.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== PyramidBoard ====================

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK) {

        board[0][0] = '*';
        board[0][1] = '*';
        board[0][3] = '*';
        board[0][4] = '*';
        board[1][4] = '*';
        board[1][0] = '*';
        

}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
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


bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    
        if ((board[1][1] == s && board[1][2] == s && board[1][3] == s)
        ||
            (board[2][0] == s && board[2][1] == s && board[2][2] == s)
         ||
            (board[2][1] == s && board[2][2] == s && board[2][3] == s)
         ||
            (board[2][2] == s && board[2][3] == s && board[2][4] == s)
         ||
            (board[0][2] == s && board[1][2] == s && board[2][2] == s)) {
            return true;
        }

    return (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
        (board[0][2] == s && board[1][3] == s && board[2][4] == s);
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}


std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== PyramidConsoleUI ====================

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(4) {
}

bgf::PlayerType PyramidConsoleUI::prompt_player_type_no_ai(const std::string& label) {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (inside the pyramid shape!): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4 || (x == 0 && y != 2) || (x == 1 && (y < 1 || y > 3))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers inside the pyramid shape: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

void PyramidConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
            if (matrix.empty() || matrix[0].empty()) return;

            int rows = static_cast<int>(matrix.size());
            int cols = static_cast<int>(matrix[0].size());

            std::cout << "\n    ";
            for (int j = 0; j < cols; ++j)
                std::cout << std::setw(cell_width + 1) << j;
            std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";


            for (int i = 0; i < rows; ++i) { 
                if (i == 0)
                    std::cout << " 0             |";
                else if (i == 1)
                    std::cout << " 1       |";
                else
                std::cout << std::setw(2) << i << " |";
                for (int j = 0; j < cols; ++j){
                    if((i == 1 && (j == 0 || j == 4)) || (i == 0 && (j != 2))) continue;
                    else std::cout << std::setw(cell_width) << matrix[i][j] << " |";
                }

                std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
            }
            std::cout << std::endl;
        }

