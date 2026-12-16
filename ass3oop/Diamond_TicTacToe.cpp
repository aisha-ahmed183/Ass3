#include "Diamond_TicTacToe.h"
#include <iostream>
#include <limits>

DiamondTicTacToeBoard::DiamondTicTacToeBoard()
	: bgf::Board<char>(5, 5, BLANK) {
}

bool DiamondTicTacToeBoard::is_playable(int row, int column) const {
	return in_bounds(row, column) && std::abs(row - 2) + std::abs(column - 2) <= 2;
}

bool DiamondTicTacToeBoard::update_board(const bgf::Move<char>& move) {
	const int x = move.get_x();
	const int y = move.get_y();
	const char symbol = move.get_symbol();

	if (!is_playable(x, y) || board[x][y] != BLANK || (symbol != 'X' && symbol != 'O')) {
		return false;
	}

	board[x][y] = symbol;
	++n_moves;
	return true;
}

bool DiamondTicTacToeBoard::has_three_in_a_row(char symbol) const {
	static constexpr int directions[][2] = {
		{0, 1}, {1, 0}, {1, 1}, {1, -1}
	};

	for (int row = 0; row < rows; ++row) {
		for (int column = 0; column < columns; ++column) {
			if (!is_playable(row, column) || board[row][column] != symbol) {
				continue;
			}

			for (const auto& direction : directions) {
				const int end_row = row + 2 * direction[0];
				const int end_column = column + 2 * direction[1];
				if (is_playable(end_row, end_column) &&
					board[row + direction[0]][column + direction[1]] == symbol &&
					board[end_row][end_column] == symbol) {
					return true;
				}
			}
		}
	}
	return false;
}

bool DiamondTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
	return has_three_in_a_row(player.get_symbol());
}

bool DiamondTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
	return n_moves == 13 && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondTicTacToeBoard::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;
	if (symbol != 'X' && symbol != 'O') {
		return moves;
	}

	for (int row = 0; row < rows; ++row) {
		for (int column = 0; column < columns; ++column) {
			if (is_playable(row, column) && board[row][column] == BLANK) {
				moves.emplace_back(row, column, symbol);
			}
		}
	}
	return moves;
}

std::vector<std::vector<char>> DiamondTicTacToeBoard::get_display_matrix() const {
	return board;
}

DiamondTicTacToeConsoleUI::DiamondTicTacToeConsoleUI()
	: bgf::ConsoleUI<char>(5) {
}

bgf::PlayerType DiamondTicTacToeConsoleUI::prompt_player_type_no_ai(const std::string& label) {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondTicTacToeConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> DiamondTicTacToeConsoleUI::get_human_move(
	const bgf::Player<char>& player) {
	int x;
	int y;
	std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
			  << "), enter row and column (0 to 4): ";

	while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Enter row and column between 0 and 4: ";
	}

	return bgf::Move<char>(x, y, player.get_symbol());
}

void DiamondTicTacToeConsoleUI::display_board_matrix(
	const std::vector<std::vector<char>>& matrix) const {
	if (matrix.empty() || matrix[0].empty()) {
		return;
	}

	std::cout << "\n    0 1 2 3 4\n"
			  << "   -----------\n";
	for (int row = 0; row < static_cast<int>(matrix.size()); ++row) {
		std::cout << row << " | ";
		for (int column = 0; column < static_cast<int>(matrix[row].size()); ++column) {
			char cell = matrix[row][column];
			if (std::abs(row - 2) + std::abs(column - 2) > 2) {
				cell = '#';
			} else if (cell == ' ') {
				cell = '.';
			}
			std::cout << cell << (column == static_cast<int>(matrix[row].size()) - 1 ? "" : " ");
		}
		std::cout << " |\n";
	}
	std::cout << "   -----------\n# = outside diamond, . = empty\n";
}
