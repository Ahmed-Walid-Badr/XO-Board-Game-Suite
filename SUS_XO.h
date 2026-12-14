#pragma once
#include "BoardGame_Framework.h"

class SUSBoard : public bgf::Board<char> {
    static constexpr char BLANK = ' ';
    int scoreS = 0;
    int scoreU = 0;
    int count_sus_through(int r, int c) const;
public:
    SUSBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    int get_score(char symbol) const;
};