#include "UltimateBoard.h"

UltimateBoard::UltimateBoard()
    : bgf::Board<char>(9, 9, ' ') {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            macro_board[r][c] = ' ';
        }
    }
}

bool UltimateBoard::check_subgrid_win(int sub_r, int sub_c, char sym) const {
    int base_r = sub_r * 3;
    int base_c = sub_c * 3;
    for (int i = 0; i < 3; ++i) {
        if (board[base_r + i][base_c] == sym &&
            board[base_r + i][base_c + 1] == sym &&
            board[base_r + i][base_c + 2] == sym) {
            return true;
        }
        if (board[base_r][base_c + i] == sym &&
            board[base_r + 1][base_c + i] == sym &&
            board[base_r + 2][base_c + i] == sym) {
            return true;
        }
    }
    if (board[base_r][base_c] == sym &&
        board[base_r + 1][base_c + 1] == sym &&
        board[base_r + 2][base_c + 2] == sym) {
        return true;
    }
    if (board[base_r][base_c + 2] == sym &&
        board[base_r + 1][base_c + 1] == sym &&
        board[base_r + 2][base_c] == sym) {
        return true;
    }
    return false;
}

bool UltimateBoard::check_subgrid_full(int sub_r, int sub_c) const {
    int base_r = sub_r * 3;
    int base_c = sub_c * 3;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[base_r + r][base_c + c] == ' ') return false;
        }
    }
    return true;
}

bool UltimateBoard::check_macro_win(char sym) const {
    for (int i = 0; i < 3; ++i) {
        if (macro_board[i][0] == sym && macro_board[i][1] == sym && macro_board[i][2] == sym) return true;
        if (macro_board[0][i] == sym && macro_board[1][i] == sym && macro_board[2][i] == sym) return true;
    }
    if (macro_board[0][0] == sym && macro_board[1][1] == sym && macro_board[2][2] == sym) return true;
    if (macro_board[0][2] == sym && macro_board[1][1] == sym && macro_board[2][0] == sym) return true;
    return false;
}

void UltimateBoard::refresh_macro_state() {
    for (int sr = 0; sr < 3; ++sr) {
        for (int sc = 0; sc < 3; ++sc) {
            if (check_subgrid_win(sr, sc, 'X')) {
                macro_board[sr][sc] = 'X';
            } else if (check_subgrid_win(sr, sc, 'O')) {
                macro_board[sr][sc] = 'O';
            } else if (check_subgrid_full(sr, sc)) {
                macro_board[sr][sc] = 'D';
            } else {
                macro_board[sr][sc] = ' ';
            }
        }
    }
}

bool UltimateBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != ' ') {
        return false;
    }

    int sr = r / 3;
    int sc = c / 3;
    if (macro_board[sr][sc] != ' ') {
        return false;
    }

    board[r][c] = sym;
    ++n_moves;
    refresh_macro_state();
    return true;
}

bool UltimateBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (n_moves <= 0 || !in_bounds(r, c) || board[r][c] == ' ') {
        return false;
    }

    board[r][c] = ' ';
    --n_moves;
    refresh_macro_state();
    return true;
}

bool UltimateBoard::is_win(const bgf::Player<char>& player) const {
    return check_macro_win(player.get_symbol());
}

bool UltimateBoard::is_draw(const bgf::Player<char>& player) const {
    if (check_macro_win('X') || check_macro_win('O')) return false;
    for (int sr = 0; sr < 3; ++sr) {
        for (int sc = 0; sc < 3; ++sc) {
            if (macro_board[sr][sc] == ' ') return false;
        }
    }
    (void)player;
    return true;
}

std::unique_ptr<bgf::Board<char>> UltimateBoard::clone() const {
    return std::make_unique<UltimateBoard>(*this);
}

std::vector<bgf::Move<char>> UltimateBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == ' ' && macro_board[r / 3][c / 3] == ' ') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}