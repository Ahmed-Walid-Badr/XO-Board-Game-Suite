#ifndef FIVE_BY_FIVE_BOARD_H
#define FIVE_BY_FIVE_BOARD_H

#include "BoardGame_Framework.h"
#include <memory>
#include <vector>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    int count_three_in_row(char sym) const;

public:
    FiveByFiveBoard();

    bool update_board(const bgf::Move<char>& move) ;
    bool undo_move(const bgf::Move<char>& move) ;
    bool is_win(const bgf::Player<char>& player)  ;
    bool is_lose(const bgf::Player<char>& player)  ;
    bool is_draw(const bgf::Player<char>& player)  ;
    std::unique_ptr<bgf::Board<char>> clone()  ;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol)  ;
};

#endif