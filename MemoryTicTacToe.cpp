#include "MemoryTicTacToe.h"
#include <iostream>
#include <limits>
MemoryTicTacToeBoard::MemoryTicTacToeBoard(): bgf::Board<char>(3, 3,BLANK){
}

bool MemoryTicTacToeBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if(!in_bounds(x,y) || board[x][y] != BLANK){
        return false;
    }
    if(symbol != 'X' && symbol != 'O'){
        return false;
    }
    board[x][y] = symbol;
    ++n_moves;
    return true;
}

bool MemoryTicTacToeBoard::is_win(const bgf::Player<char>& player) const{
    char symbol = player.get_symbol();
    for(int i = 0; i < 3; i++){
        if((board[i][0] == symbol && board[i][1] == symbol && board[i][2]) || (board[0][i] && board[1][i] && board[2][i])){
            return true;
        }
    }
    if(board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol){
        return true;
    }
    if(board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol){
        return true;
    }
    return false;
}

bool MemoryTicTacToeBoard::is_draw(const bgf::Player<char>& player) const{
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> MemoryTicTacToeBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < columns; j++){
            if(board[i][j] == BLANK){
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

std::vector<bgf::vector<char>> MemoryTicTacToeBoard::get_display_matrix() const{
    std::vector<std::vector<char>> display = board;
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < columns; j++){
            if(board[i][j] !== BLANK){
                display[i][j] = BLANK;
            }
        }
    }
    return display;
}

MemoryTicTacToeConsoleUI::MemoryTicTacToeConsoleUI():bgf::ConsoleUI<char>(3) {
}
bgf::PlayerType MemoryTicTacToeConsoleUI::prompt_player_type_no_ai(const std::string& label) {
    std::cout << "Choose " << label << " type:\n"
              << "1. Human\n"
              << "2. Random Computer\n> ";
    int choice = 1;
    while (!(std::cin >> choice)  choice < 1  choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }
    return (choice == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryTicTacToeConsoleUI::setup_players() {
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
        create_player("Player 1 (X)", 'X'),
        create_player("Player 2 (O)", 'O')
    };
}

std::optional<bgf::Move<char>> MemoryTicTacToeConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter x and y (0 to 2): ";
    while (!(std::cin >> x >> y) ||  x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}