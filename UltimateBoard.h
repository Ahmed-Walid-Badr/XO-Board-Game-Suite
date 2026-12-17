#ifndef ULTIMATE_BOARD_H
#define ULTIMATE_BOARD_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <vector>
using namespace std;
using namespace bgf;

class UltimateBoard : public bgf::Board<char> {
private:
    std::array<std::array<char, 3>, 3> macro_board;

    bool check_subgrid_win(int sub_r, int sub_c, char sym) const;
    bool check_subgrid_full(int sub_r, int sub_c) const;
    bool check_macro_win(char sym) const;
    void refresh_macro_state();

public:
    UltimateBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

#endif