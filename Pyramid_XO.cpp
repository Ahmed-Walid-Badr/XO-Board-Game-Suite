#include "Pyramid_XO.h"

PyramidBoard::PyramidBoard() : Board (3,5,' ')
{
    board[0][0] = board[1][0] = board[0][4] = board [1][4] = '#'; // outer columns blocked
    board[0][1] = board[0][3] = '#'; // inner columns blocked
}

bool PyramidBoard::update_board(const Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    board[x][y] = symbol;
    n_moves++;
    
    return true;
}

bool PyramidBoard::undo_move(const Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    
    if (n_moves < 1) return false;

    board[x][y] = ' ';
    n_moves--;

    return true;
}

bool PyramidBoard::is_win(const Player<char>& player) const
{
    char symbol = player.get_symbol();

    for (int i = 0; i < 3; i++)
    {
        if (board[2][i] == symbol && board[2][i+1] == symbol && board[2][i+2] == symbol) return true;
    }

    if (board[0][2] == symbol && board[1][2] == symbol && board[2][2] == symbol) return true;

    if (board[1][1] == symbol && board[1][2] == symbol && board[1][3] == symbol) return true;

    if ((board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) || (board[0][2] == symbol && board[1][3] == symbol && board[2][4] == symbol)) return true;

    return false;
}

bool PyramidBoard::is_draw(const Player<char>& player) const
{
    char symbol = player.get_symbol();

    if (n_moves >= 9) return true;
    else return false;
}

unique_ptr<Board<char>> PyramidBoard::clone() const
{
    return make_unique<PyramidBoard> (*this);
}

vector<Move<char>> PyramidBoard::get_valid_moves(char symbol) const
{
    vector<Move<char>> valid_moves;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == ' ') valid_moves.emplace_back(i, j, symbol);
        }
    }
    return valid_moves;
}