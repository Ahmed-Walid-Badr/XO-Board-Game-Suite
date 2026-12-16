#ifndef INFINITY_BOARD_H
#define INFINITY_BOARD_H

#include "BoardGame_Framework.h"
#include <vector>
#include <deque>
#include <utility>

class InfinityBoard : public bgf::Board<char> {
private:
    std::vector<std::vector<char>> grid;
    std::deque<std::pair<int, int>> move_history;
    int move_count;

    bool check_win_for_symbol(char sym) const;

public:
    InfinityBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};

#endif // INFINITY_BOARD_H