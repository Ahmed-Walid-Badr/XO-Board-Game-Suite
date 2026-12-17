#ifndef INFINITY_BOARD_H
#define INFINITY_BOARD_H

#include "BoardGame_Framework.h"
#include <deque>
#include <memory>
#include <utility>
#include <vector>

class InfinityBoard : public bgf::Board<char> {
private:
    std::deque<std::pair<int, int>> move_history;

    bool check_three_in_row(char sym) const;
    void remove_oldest_move();

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

#endif