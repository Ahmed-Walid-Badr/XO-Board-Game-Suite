#pragma once
#include "BoardGame_Framework.h"

class MemoryBoard : public bgf::Board<char> {
    friend class MemoryAIPlayer;
    static constexpr char BLANK = ' ';
    static constexpr char HIDDEN = '?';
    std::array<std::array<char, 3>, 3> real{};
    bool has_three(char symbol) const;
    void refresh_display();
public:
    MemoryBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};