#include "Infinity_TicTacToe.h"
#include <iostream>
#include <limits>

namespace {

std::size_t player_index(char symbol) {
	return symbol == 'X' ? 0U : 1U;
}

bool has_three_in_a_row(const std::vector<std::vector<char>>& board, char symbol) {
	for (int i = 0; i < 3; ++i) {
		if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
			(board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
			return true;
		}
	}

	return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
		   (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}

}

InfinityTicTacToeBoard::InfinityTicTacToeBoard()
	: bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityTicTacToeBoard::update_board(const bgf::Move<char>& move) {
	const int row = move.get_x();
	const int column = move.get_y();
	const char symbol = move.get_symbol();
	if (!in_bounds(row, column) || board[row][column] != BLANK ||
		(symbol != 'X' && symbol != 'O')) {
		return false;
	}

	auto& marks = recent_moves[player_index(symbol)];
	if (marks.size() == 3) {
		const auto [old_row, old_column] = marks.front();
		board[old_row][old_column] = BLANK;
		marks.pop_front();
	}

	board[row][column] = symbol;
	marks.emplace_back(row, column);
	++n_moves;
	return true;
}

bool InfinityTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
	return has_three_in_a_row(board, player.get_symbol());
}

bool InfinityTicTacToeBoard::is_draw(const bgf::Player<char>&) const {
	return false;
}

std::vector<bgf::Move<char>> InfinityTicTacToeBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	if (symbol != 'X' && symbol != 'O') {
		return moves;
	}

	for (int row = 0; row < rows; ++row) {
		for (int column = 0; column < columns; ++column) {
			if (board[row][column] == BLANK) {
				moves.emplace_back(row, column, symbol);
			}
		}
	}
	return moves;
}

InfinityTicTacToeConsoleUI::InfinityTicTacToeConsoleUI()
	: bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityTicTacToeConsoleUI::setup_players() {
	auto create_player = [this](const std::string& label, char symbol) {
		const std::string name = prompt_player_name(label);
		const bgf::PlayerType type = prompt_player_type(label);
		if (type == bgf::PlayerType::RANDOM) {
			return std::shared_ptr<bgf::Player<char>>(
				std::make_shared<bgf::RandomPlayer<char>>(name, symbol));
		}
		return std::shared_ptr<bgf::Player<char>>(
			std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN));
	};

	return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

std::optional<bgf::Move<char>> InfinityTicTacToeConsoleUI::get_human_move(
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
