#pragma once
#include "BoardGame_Framework.h"

class ObstaclesBoard : public bgf::Board<char> {
    friend class ObstaclesAIPlayer;
    static constexpr char BLANK = ' ';
    std::vector<std::vector<std::pair<int, int>>> obstacle_history;
    std::vector<std::pair<int, int>> last_change;
    bool has_four(char symbol) const;
    void add_random_obstacles();
    bool is_simulating = false;
public:
    ObstaclesBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
