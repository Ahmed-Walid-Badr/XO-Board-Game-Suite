#ifndef FOURBYFOUR_XO_H
#define FOURBYFOUR_XO_H
#include "BoardGame_Framework.h"
using namespace bgf;
using namespace std;

class FourByFourBoard : public Board <char>
{

    public:
        FourByFourBoard();
        bool update_board(const Move<char>& move);
        bool is_win(const Player<char>& player) const;
        bool is_draw(const Player<char>& player) const;
        bool undo_move(const Move<char>& move);
        unique_ptr<Board<char>> clone() const;
        vector<Move<char>> get_valid_moves(char symbol) const;

};

class FourByFourConsoleUI : public ConsoleUI<char>
{

    public:
    array<shared_ptr<Player<char>>, 2> setup_players();
    optional<Move<char>> get_human_move(const Player<char>& player);

};


#endif // FOURBYFOUR_XO_H