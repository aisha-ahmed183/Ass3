#include "SUS.h"
#include <iostream>
#include <limits>
SUSBoard::SUSBoard(): bgf::Board<char>(3, 3, Blank), scoreS(0), scoreU(0){ 

}
int SUSBoard::count_sus_sequences(int x, int y) const {
    int count = 0;
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};
    for(int d = 0; d < 4; d++){
        for(int k = 0; k < 3; k++){
            int startX = x - k * dx[d];
            int startY = y - k * dy[d];
            int x1 = startX;
            int y1 = startY;
            int x2 = startX + dx[d];
            int y2 = startY + dy[d];
            int x3 = startX + 2 * dx[d];
            int y3 = startY + 2 * dy[d];
            if (in_bounds(x1, y1) && in_bounds(x2, y2) && in_bounds(x3, y3)){
                if (board[x1][y1] == 'S' && board[x2][y2] == 'U' && board[x3][y3] == 'S'){
                    count++;
                }
            }
        }
    }
    return count;
}
bool SUSBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    if(!in_bounds(x,y) || board[x][y] != BLANK){
        return false;
    }
    if(sym != 'S' && sym != 'U'){
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    int new_sequences = count_sus_sequences(x, y);
    if(sym == 'S'){
        scoreS += new_sequences;
    }
    else{
        scoreU += new_sequences;
    }
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const{
    if(n_moves < 9){
        return false;
    }
    char opponent = (player.get_symbol() == 'S')? 'U' : 'S';
    return get_score(player.get_symbol()) > get_score(opponent);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const{
    if(n-moves < 9){
        return false;
    }
    char opponent = (player.get_symbol() == 'S')? 'U' : 'S';
    return get_score(player.get_symbol()) < get_score(opponent);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const{
    return n_moves == 9 && scoreS == scoreU;
}

int SUSBoard::get_score(char symbol) const{
    if(symbol == 'S'){
        return scoreS;
    }
    if(symbol == 'U'){
        return scoreU;
    }
    return 0;
}
std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);
    for(int i = 0; i < rows; ++i){
        for(int j = 0; j < columns; ++j){
            if(board[i][j] == BLANK){
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1 (S)", 'S'),
        create_player("Player 2 (U)", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

