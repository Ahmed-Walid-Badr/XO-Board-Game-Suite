#ifndef MINMAXPLAYER_H
#define MINMAXPLAYER_H
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

template <typename T>
class MinMaxPlayer : public Player <T>
{
    protected:
    int max_depth;
    int alphabeta (Board<T>& board, int depth, int alpha, int beta, bool is_max);
    int evaluate (const Board<T>& board);

    public:
    MinMaxPlayer (string name, T symbol, int max_depth = 9){}


    optional<Move<T>> choose_move();
};




#endif