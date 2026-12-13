#ifndef MINMAXPLAYER_H
#define MINMAXPLAYER_H
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

template <typename T>
class MinMaxPlayer : public Player <T>
{
    protected:
    T opp_symbol;
    int max_depth;
    int alphabeta (Board<T>& board, int depth, int alpha, int beta, bool is_maximizing)
    {
        Player<T> opp("opp", opp_symbol, PlayerType::HUMAN); //Human is a placeholder but the AI anyways treats the opp as a smart player
        if (board.is_win(*this) || board.is_lose(opp)) return 1000 - depth;
        else if (board.is_win(opp) || board.is_lose(*this)) return -1000 + depth;
        else if (board.is_draw(*this) || board.is_draw(opp)) return 0;

        if (depth >= max_depth) return evaluate(board);

        if (is_maximizing)
        {
            for (const auto& move : board.get_valid_moves(this -> symbol))
            {
                board.update_board(move);
                alpha = max(alpha, alphabeta(board, depth + 1, alpha, beta, false));
                board.undo_move(move);
                if (alpha >= beta) break;
            }
            return alpha;
        }

        else{
            for (const auto& move : board.get_valid_moves(opp_symbol))
            {
                board.update_board(move);
                beta = min(beta, alphabeta(board, depth + 1, alpha, beta, true));
                board.undo_move(move);
                if (alpha >= beta) break;
            }
            return beta;
        }



    }

    int evaluate (const Board<char>& board)
    {
        return 0; //This means evaluation will make this move look neutral "For now to submit the assignemnt on time"
    }

    public:
    MinMaxPlayer (string name, T symbol, T opp_symbol, int max_depth = 9) : Player<T>(name, symbol, PlayerType::AI), opp_symbol(opp_symbol), max_depth(max_depth){}

    optional<Move<T>> choose_move()
    {
        if (!this -> boardPtr) return nullopt;

        auto copy = this -> boardPtr -> clone();
        auto moves = copy -> get_valid_moves(this -> symbol);
        if (moves.empty()) return nullopt;

        int alpha = INT_MIN;
        int beta = INT_MAX;
        Move<T> best_move = moves[0];

        for (const auto& move : moves)
        {
            copy -> update_board(move);
            int score = alphabeta (*copy, 1, alpha, beta, false);
            copy->undo_move(move);
            if (score > alpha)
            {
                alpha = score;
                best_move = move;
            }
        }
        return best_move;
    }
};

#endif