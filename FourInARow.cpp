#include "FourInARow.h"
#include <iostream>
#include <limits>

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    const int column = move.get_y();
    const char symbol = move.get_symbol();
    if (column < 0 || column >= columns || (symbol != 'X' && symbol != 'O')) {
        return false;
    }

    for (int row = rows - 1; row >= 0; --row) {
        if (board[row][column] == BLANK) {
            board[row][column] = symbol;
            ++n_moves;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    const char symbol = player.get_symbol();
    static constexpr int directions[][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] != symbol) {
                continue;
            }
            for (const auto& direction : directions) {
                const int end_row = row + 3 * direction[0];
                const int end_column = column + 3 * direction[1];
                if (in_bounds(end_row, end_column) &&
                    board[row + direction[0]][column + direction[1]] == symbol &&
                    board[row + 2 * direction[0]][column + 2 * direction[1]] == symbol &&
                    board[end_row][end_column] == symbol) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_lose(const bgf::Player<char>&) const {
    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == rows * columns;
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(columns);
    for (int column = 0; column < columns; ++column) {
        if (board[0][column] == BLANK) {
            moves.emplace_back(0, column, symbol);
        }
    }
    return moves;
}

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(6) {
}

bgf::PlayerType FourInARowConsoleUI::prompt_player_type_no_ai(const std::string& label) {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    int column;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), choose a column (0 to 6): ";
    while (!(std::cin >> column) || column < 0 || column > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter a column from 0 to 6: ";
    }
    return bgf::Move<char>(0, column, player.get_symbol());
}
