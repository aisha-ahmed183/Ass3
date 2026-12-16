#include "Misere_TicTacToe.h"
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

MisereTicTacToeBoard::MisereTicTacToeBoard()
	: bgf::Board<char>(3, 3, BLANK) {
}

bool MisereTicTacToeBoard::update_board(const bgf::Move<char>& move) {
	const int x = move.get_x();
	const int y = move.get_y();
	const char symbol = move.get_symbol();

	if (!in_bounds(x, y) || board[x][y] != BLANK || (symbol != 'X' && symbol != 'O')) {
		return false;
	}

	board[x][y] = symbol;
	++n_moves;
	return true;
}

bool MisereTicTacToeBoard::is_win(const bgf::Player<char>&) const {
	return false;
}

bool MisereTicTacToeBoard::is_lose(const bgf::Player<char>& player) const {
	return has_three_in_a_row(board, player.get_symbol());
}

bool MisereTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
	return n_moves == 9 && !is_lose(player);
}

std::vector<bgf::Move<char>> MisereTicTacToeBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	if (symbol != 'X' && symbol != 'O') {
		return moves;
	}

	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < columns; ++j) {
			if (board[i][j] == BLANK) {
				moves.emplace_back(i, j, symbol);
			}
		}
	}
	return moves;
}

MisereTicTacToeConsoleUI::MisereTicTacToeConsoleUI()
	: bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType MisereTicTacToeConsoleUI::prompt_player_type_no_ai(const std::string& label) {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereTicTacToeConsoleUI::setup_players() {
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

	return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

std::optional<bgf::Move<char>> MisereTicTacToeConsoleUI::get_human_move(
	const bgf::Player<char>& player) {
	int x;
	int y;
	std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
			  << "), enter row and column (0 to 2): ";

	while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Enter row and column between 0 and 2: ";
	}

	return bgf::Move<char>(x, y, player.get_symbol());
}

void MisereTicTacToeConsoleUI::display_board_matrix(
	const std::vector<std::vector<char>>& matrix) const {
	if (matrix.empty() || matrix[0].empty()) {
		return;
	}

	std::cout << "\n    0 1 2\n"
			  << "   -------\n";
	for (int i = 0; i < static_cast<int>(matrix.size()); ++i) {
		std::cout << i << " | ";
		for (int j = 0; j < static_cast<int>(matrix[i].size()); ++j) {
			const char cell = matrix[i][j] == ' ' ? '.' : matrix[i][j];
			std::cout << cell << (j == static_cast<int>(matrix[i].size()) - 1 ? "" : " ");
		}
		std::cout << " |\n";
	}
	std::cout << "   -------\n. = empty\n";
}
