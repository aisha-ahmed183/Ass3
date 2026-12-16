#include "Num_Game.h"
#include <iostream>
#include <iomanip>
#include <limits>

// ==================== NumBoard ====================

NumBoard::NumBoard()
    : bgf::Board<int>(3, 3, BLANK), used(9, false) {

}

bool NumBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || sym < 1 || sym > 9 || used[sym - 1]) {
        return false;
    }
    if (n_moves %2 ==0 && sym %2 ==0) return false;
    if (n_moves %2 ==1 && sym %2 !=0) return false;
    board[x][y] = sym;
    ++n_moves;
    used[sym-1] = true;
    return true;
}


bool NumBoard::is_win(const bgf::Player<int>& player) const {

    for (int i = 0; i < 3; ++i) {

        if ((board[i][0] != BLANK &&
             board[i][1] != BLANK &&
             board[i][2] != BLANK &&
             board[i][0] + board[i][1] + board[i][2] == 15) ||
            (board[0][i] != BLANK &&
             board[1][i] != BLANK &&
             board[2][i] != BLANK &&
             board[0][i] + board[1][i] + board[2][i] == 15)) {

            return true;
        }
    }

    return
        (board[0][0] != BLANK &&
         board[1][1] != BLANK &&
         board[2][2] != BLANK &&
         board[0][0] + board[1][1] + board[2][2] == 15) ||

        (board[0][2] != BLANK &&
         board[1][1] != BLANK &&
         board[2][0] != BLANK &&
         board[0][2] + board[1][1] + board[2][0] == 15);
}

bool NumBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumBoard::get_valid_moves(int) const {
    std::vector<bgf::Move<int>> moves;
    int start = (n_moves % 2 == 0) ? 1 : 2;
    for (int num=start; num <=9; num+=2) {
        if (used[num-1]) continue;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    moves.emplace_back(i, j, num);
                }
            }
        }
    }
    return moves;
}

// ==================== NumConsoleUI ====================

NumConsoleUI::NumConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

bgf::PlayerType NumConsoleUI::prompt_player_type_no_ai(const std::string& label) {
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

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type_no_ai(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player Odd",1 ),
        create_player("Player Even",2)
    };
}

std::optional<bgf::Move<int>> NumConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y , num;
    std::cout << "\n" << player.get_name()
        << ", enter x and y (0 to 2) , number(1:9): ";

    while (!(std::cin >> x >> y>>num) || x < 0 || x > 2 || y < 0 || y > 2||num<1 ||num>9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter x , y between 0 and 2 and number between 0 and 9: ";
    }

    return bgf::Move<int>(x, y, num );
}

void NumConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
            if (matrix.empty() || matrix[0].empty()) return;

            int rows = static_cast<int>(matrix.size());
            int cols = static_cast<int>(matrix[0].size());

            std::cout << "\n    ";
            for (int j = 0; j < cols; ++j)
                std::cout << std::setw(cell_width + 1) << j;
            std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

            for (int i = 0; i < rows; ++i) {
                std::cout << std::setw(2) << i << " |";
                for (int j = 0; j < cols; ++j)
                    std::cout << std::setw(cell_width) << matrix[i][j] << " |";
                std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
            }
            std::cout << std::endl;
        }
