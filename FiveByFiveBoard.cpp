#include "FiveByFiveBoard.h"

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, ' ') {}

int FiveByFiveBoard::count_three_in_row(char sym) const {
    int count = 0;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym) {
                ++count;
            }
        }
    }
    for (int c = 0; c < 5; ++c) {
        for (int r = 0; r <= 2; ++r) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym) {
                ++count;
            }
        }
    }
    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym) {
                ++count;
            }
            if (board[r][c + 2] == sym && board[r + 1][c + 1] == sym && board[r + 2][c] == sym) {
                ++count;
            }
        }
    }
    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (n_moves >= 24 || !in_bounds(r, c) || board[r][c] != ' ') {
        return false;
    }

    board[r][c] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (n_moves <= 0 || !in_bounds(r, c) || board[r][c] == ' ') {
        return false;
    }

    board[r][c] = ' ';
    --n_moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';
    return count_three_in_row(my_sym) > count_three_in_row(opp_sym);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';
    return count_three_in_row(opp_sym) > count_three_in_row(my_sym);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';
    return count_three_in_row(my_sym) == count_three_in_row(opp_sym);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == ' ') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}