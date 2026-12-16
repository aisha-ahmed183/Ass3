#include "Word_Game.h"
#include <algorithm>
#include <iostream>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>

// ==================== WordBoard ====================

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK)
{
    const auto dictionary_path = std::filesystem::path(__FILE__).parent_path() / "dic.txt";
    std::ifstream file(dictionary_path);
    if (!file) {
        throw std::runtime_error("Unable to open dictionary: " + dictionary_path.string());
    }
    std::string word;
    while (file >> word){
        words.insert(word);
    }
}

bool WordBoard::is_valid_word(const std::string& word) const
{
    std::string reverse(word.rbegin(), word.rend());
    return words.count(word)>0||words.count(reverse)>0;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x,y)) return false;
    if (board[x][y] != BLANK) return false;
    if (!std::isalpha(letter)) return false;
    board[x][y]=static_cast<char>(std::toupper(letter));
    ++n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    for (int i = 0; i < 3; ++i) {
        std::string row{board[i][0] , board[i][1], board[i][2]};
        std::string col{board[0][i] , board[1][i] ,board[2][i]};
            if (is_valid_word(row) || is_valid_word(col)) return true;
        }
    std::string d1{board[0][0] ,board[1][1] ,board[2][2] };
    std::string d2{board[0][2] ,board[1][1] , board[2][0] };
    return is_valid_word(d1) || is_valid_word(d2);
    }



bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char ) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char c='A';c<='Z';++c)
                moves.emplace_back(i, j, c);
            }
        }
    }
    return moves;
}

// ==================== XOConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
bgf::PlayerType WordConsoleUI::prompt_player_type_no_ai(const std::string& label) {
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
std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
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
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << " enter x and y (0 to 2) and a letter: ";

    while (!(std::cin >> x >> y>>letter) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }
    return bgf::Move<char>(x, y, letter);
}
