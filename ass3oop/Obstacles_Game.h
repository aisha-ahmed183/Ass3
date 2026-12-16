#pragma once

#include "../BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class ObstaclesBoard : public bgf::Board<int> {
private:
	static constexpr int BLANK = 0;
	static constexpr int OBSTACLE = -1;

	void place_obstacles();

public:
	ObstaclesBoard();

	bool update_board(const bgf::Move<int>& move) override;
	bool is_win(const bgf::Player<int>& player) const override;
	bool is_draw(const bgf::Player<int>& player) const override;
	std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class ObstaclesConsoleUI : public bgf::ConsoleUI<int> {
private:
	bgf::PlayerType prompt_player_type_no_ai(const std::string& label);
public:
	ObstaclesConsoleUI();

	std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
	std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
	void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override;
};
