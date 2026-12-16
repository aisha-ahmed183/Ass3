#include "MemoryTicTacToe.h"
#include <iostream>
#include <limits>

MemoryTicTacToeBoard::MemoryTicTacToeBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool MemoryTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();
    if (!in_bounds(row, column) || board[row][column] != BLANK ||
        (symbol != 'X' && symbol != 'O')) {
        return false;
    }

    board[row][column] = symbol;
    ++n_moves;
    return true;
}

bool MemoryTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
    const char symbol = player.get_symbol();
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
            return true;
        }
    }
    return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
           (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}

bool MemoryTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> MemoryTicTacToeBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] == BLANK) {
                moves.emplace_back(row, column, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> MemoryTicTacToeBoard::get_display_matrix() const {
    auto display = board;
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] != BLANK) {
                display[row][column] = BLANK;
            }
        }
    }
    return display;
}

MemoryTicTacToeConsoleUI::MemoryTicTacToeConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType MemoryTicTacToeConsoleUI::prompt_player_type_no_ai(const std::string& label) {
    std::cout << "Choose " << label << " type:\n"
              << "1. Human\n"
              << "2. Random Computer\n> ";
    int choice = 1;
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }
    return choice == 2 ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryTicTacToeConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) {
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type_no_ai(label);
        if (type == bgf::PlayerType::RANDOM) {
            return std::shared_ptr<bgf::Player<char>>(
                std::make_shared<bgf::RandomPlayer<char>>(name, symbol));
        }
        return std::shared_ptr<bgf::Player<char>>(
            std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN));
    };

    return { create_player("Player 1 (X)", 'X'), create_player("Player 2 (O)", 'O') };
}

std::optional<bgf::Move<char>> MemoryTicTacToeConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    int row;
    int column;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";
    while (!(std::cin >> row >> column) || row < 0 || row > 2 || column < 0 || column > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and column between 0 and 2: ";
    }
    return bgf::Move<char>(row, column, player.get_symbol());
}
