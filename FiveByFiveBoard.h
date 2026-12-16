#ifndef FIVE_BY_FIVE_BOARD_H
#define FIVE_BY_FIVE_BOARD_H

#include "BoardGame_Framework.h"
#include <vector>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    std::vector<std::vector<char>> grid;
    int moves;

    int count_three(char sym) const;

public:
    FiveByFiveBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};

#endif