#include "Ultimate_TicTacToe.h"
#include <iostream>
#include <limits>

namespace {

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

UltimateTicTacToeBoard::UltimateTicTacToeBoard()
	: bgf::Board<char>(9, 9, BLANK) {
}

char UltimateTicTacToeBoard::mini_board_winner(int board_row, int board_column) const {
	std::vector<std::vector<char>> mini_board(3, std::vector<char>(3, BLANK));
	for (int row = 0; row < 3; ++row) {
		for (int column = 0; column < 3; ++column) {
			mini_board[row][column] = board[board_row * 3 + row][board_column * 3 + column];
		}
	}

	if (has_three_in_a_row(mini_board, 'X')) {
		return 'X';
	}
	if (has_three_in_a_row(mini_board, 'O')) {
		return 'O';
	}
	return BLANK;
}

bool UltimateTicTacToeBoard::mini_board_is_open(int board_row, int board_column) const {
	if (mini_board_winner(board_row, board_column) != BLANK) {
		return false;
	}

	for (int row = 0; row < 3; ++row) {
		for (int column = 0; column < 3; ++column) {
			if (board[board_row * 3 + row][board_column * 3 + column] == BLANK) {
				return true;
			}
		}
	}
	return false;
}

bool UltimateTicTacToeBoard::has_won_mini_board_line(char symbol) const {
	std::vector<std::vector<char>> winners(3, std::vector<char>(3, BLANK));
	for (int row = 0; row < 3; ++row) {
		for (int column = 0; column < 3; ++column) {
			winners[row][column] = mini_board_winner(row, column);
		}
	}
	return has_three_in_a_row(winners, symbol);
}

bool UltimateTicTacToeBoard::update_board(const bgf::Move<char>& move) {
	const int row = move.get_x();
	const int column = move.get_y();
	const char symbol = move.get_symbol();
	if (!in_bounds(row, column) || board[row][column] != BLANK ||
		(symbol != 'X' && symbol != 'O')) {
		return false;
	}

	const int board_row = row / 3;
	const int board_column = column / 3;
	if (forced_board && mini_board_is_open(forced_board->first, forced_board->second) &&
		*forced_board != std::make_pair(board_row, board_column)) {
		return false;
	}

	board[row][column] = symbol;
	++n_moves;
	forced_board = std::make_pair(row % 3, column % 3);
	return true;
}

bool UltimateTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
	return has_won_mini_board_line(player.get_symbol());
}

bool UltimateTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
	const char next_symbol = player.get_symbol() == 'X' ? 'O' : 'X';
	return get_valid_moves(next_symbol).empty();
}

std::vector<bgf::Move<char>> UltimateTicTacToeBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	if (symbol != 'X' && symbol != 'O') {
		return moves;
	}

	const bool forced_board_is_open = forced_board &&
		mini_board_is_open(forced_board->first, forced_board->second);
	for (int row = 0; row < rows; ++row) {
		for (int column = 0; column < columns; ++column) {
			const int board_row = row / 3;
			const int board_column = column / 3;
			if (board[row][column] == BLANK && mini_board_is_open(board_row, board_column) &&
				(!forced_board_is_open ||
					*forced_board == std::make_pair(board_row, board_column))) {
				moves.emplace_back(row, column, symbol);
			}
		}
	}
	return moves;
}

UltimateTicTacToeConsoleUI::UltimateTicTacToeConsoleUI()
	: bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> UltimateTicTacToeConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> UltimateTicTacToeConsoleUI::get_human_move(
	const bgf::Player<char>& player) {
	int row;
	int column;
	std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
			  << "), enter global row and column (0 to 8): ";
	while (!(std::cin >> row >> column) || row < 0 || row > 8 || column < 0 || column > 8) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Enter row and column between 0 and 8: ";
	}
	return bgf::Move<char>(row, column, player.get_symbol());
}
