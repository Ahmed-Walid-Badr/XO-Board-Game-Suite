#ifndef PYRAMID_XO_H
#define PYRAMID_XO_H
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class PyramidBoard : public Board<char>
{
    public:
    PyramidBoard();
    bool update_board(const Move<char>& move);
    bool is_win(const Player<char>& player) const;
    bool is_draw(const Player<char>& player) const;
    bool undo_move(const Move<char>& move);
    unique_ptr<Board<char>> clone() const;
    vector<Move<char>> get_valid_moves(char symbol) const;
};

#endif