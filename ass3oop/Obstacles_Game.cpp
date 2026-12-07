#include "Obstacles_Game.h"
#include <iostream>
#include <limits>

// ==================== Board ====================

ObstaclesBoard::ObstaclesBoard()
	: bgf::Board<int>(3, 3, BLANK) {
	place_obstacles();
}

void ObstaclesBoard::place_obstacles() {
	board[0][0] = OBSTACLE;
	board[2][2] = OBSTACLE;
}

bool ObstaclesBoard::update_board(const bgf::Move<int>& move) {
	const int x = move.get_x();
	const int y = move.get_y();
	const int symbol = move.get_symbol();

	if (!in_bounds(x, y) || board[x][y] != BLANK || (symbol != 1 && symbol != 2)) {
		return false;
	}

	board[x][y] = symbol;
	++n_moves;
	return true;
}

bool ObstaclesBoard::is_win(const bgf::Player<int>& player) const {
	const int symbol = player.get_symbol();

	for (int i = 0; i < 3; ++i) {
		if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
			(board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
			return true;
		}
	}

	return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
		   (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}

bool ObstaclesBoard::is_draw(const bgf::Player<int>& player) const {
	return n_moves == 7 && !is_win(player);
}

std::vector<bgf::Move<int>> ObstaclesBoard::get_valid_moves(int symbol) const {
	std::vector<bgf::Move<int>> moves;
	if (symbol != 1 && symbol != 2) {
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

// UI

ObstaclesConsoleUI::ObstaclesConsoleUI()
	: bgf::ConsoleUI<int>(3) {
}
bgf::PlayerType ObstaclesConsoleUI::prompt_player_type_no_ai(const std::string& label) {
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
std::array<std::shared_ptr<bgf::Player<int>>, 2> ObstaclesConsoleUI::setup_players() {
	auto create_player = [this](const std::string& label, int symbol) {
		const std::string name = prompt_player_name(label);
		const bgf::PlayerType type = prompt_player_type_no_ai(label);

		if (type == bgf::PlayerType::RANDOM) {
			return std::shared_ptr<bgf::Player<int>>(
				std::make_shared<bgf::RandomPlayer<int>>(name, symbol));
		}
		return std::shared_ptr<bgf::Player<int>>(
			std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN));
	};

	return { create_player("Player X", 1), create_player("Player O", 2) };
}

std::optional<bgf::Move<int>> ObstaclesConsoleUI::get_human_move(const bgf::Player<int>& player) {
	int x;
	int y;
	std::cout << "\n" << player.get_name() << ", enter row and column (0 to 2): ";

	while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input. Enter row and column between 0 and 2: ";
	}

	return bgf::Move<int>(x, y, player.get_symbol());
}

void ObstaclesConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
	if (matrix.empty() || matrix[0].empty()) {
		return;
	}

	std::cout << "\n    0 1 2\n"
			  << "   -------\n";
	for (int i = 0; i < static_cast<int>(matrix.size()); ++i) {
		std::cout << i << " | ";
		for (int j = 0; j < static_cast<int>(matrix[i].size()); ++j) {
			char cell = '.';
			if (matrix[i][j] == -1) {
				cell = '#';
			} else if (matrix[i][j] == 1) {
				cell = 'X';
			} else if (matrix[i][j] == 2) {
				cell = 'O';
			}
			std::cout << cell << (j == static_cast<int>(matrix[i].size()) - 1 ? "" : " ");
		}
		std::cout << " |\n";
	}
	std::cout << "   -------\n# = obstacle, . = empty\n";
}
