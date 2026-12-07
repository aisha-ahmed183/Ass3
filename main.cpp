#include "Num_Game.h"
#include "Obstacles_Game.h"
#include <iostream>
#include <limits>
#include <memory>

int main() {
	int choice;
	std::cout << "Choose a game:\n"
		<< "1. Number Tic-Tac-Toe\n"
		<< "2. Obstacles Tic-Tac-Toe\n"
		<< "Enter your choice: ";

	while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid choice. Enter 1 or 2: ";
	}

	if (choice == 1) {
		std::cout << "\nStarting Number Tic-Tac-Toe\n";
		auto board = std::make_shared<NumBoard>();
		auto ui = std::make_shared<NumConsoleUI>();
		auto players = ui->setup_players();
		bgf::GameEngine<int> game(board, players, ui);
		game.run();
	} else {
		std::cout << "\nStarting Obstacles Tic-Tac-Toe\n";
		auto board = std::make_shared<ObstaclesBoard>();
		auto ui = std::make_shared<ObstaclesConsoleUI>();
		auto players = ui->setup_players();
		bgf::GameEngine<int> game(board, players, ui);
		game.run();
	}

	return 0;
}
