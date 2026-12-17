#include "InfinityBoard.h"

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, ' ') {}

bool InfinityBoard::check_three_in_row(char sym) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) return true;
        if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym) return true;
    }
    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) return true;
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) return true;
    return false;
}

void InfinityBoard::remove_oldest_move() {
    if (move_history.empty()) return;
    auto oldest = move_history.front();
    move_history.pop_front();
    if (in_bounds(oldest.first, oldest.second)) {
        board[oldest.first][oldest.second] = ' ';
    }
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != ' ') {
        return false;
    }

    board[r][c] = sym;
    move_history.push_back({r, c});
    ++n_moves;

    if (n_moves % 3 == 0) {
        remove_oldest_move();
    }
    return true;
}

bool InfinityBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (n_moves <= 0 || !in_bounds(r, c) || move_history.empty()) {
        return false;
    }

    if (move_history.back().first != r || move_history.back().second != c) {
        return false;
    }

    board[r][c] = ' ';
    move_history.pop_back();
    --n_moves;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return check_three_in_row(player.get_symbol());
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == ' ') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}