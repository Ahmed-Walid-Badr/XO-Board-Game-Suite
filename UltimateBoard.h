#ifndef ULTIMATE_BOARD_H
#define ULTIMATE_BOARD_H

#include "BoardGame_Framework.h"
#include <vector>
using namespace std;
using namespace bgf;

struct SubBoard {
    std::vector<std::vector<char>> cells;
    char winner;
    bool closed;

    SubBoard() : cells(3, std::vector<char>(3, ' ')), winner(' '), closed(false) {}
};

class UltimateBoard : public bgf::Board<char> {
private:
    std::vector<std::vector<SubBoard>> boards;
    int active_board_r;
    int active_board_c;

    bool check_subboard_win(const SubBoard& sb, char sym) const;
    bool is_subboard_full(const SubBoard& sb) const;
    bool check_main_board_win(char sym) const;
    bool are_all_boards_closed() const;
    void update_active_board_after_move(int next_r, int next_c);

public:
    UltimateBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_active_board_row() const;
    int get_active_board_col() const;
};

#endif