#include "UltimateBoard.h"

UltimateBoard::UltimateBoard()
    : bgf::Board<char>(9, 9),
      boards(3, std::vector<SubBoard>(3)),
      active_board_r(-1),
      active_board_c(-1) {}

bool UltimateBoard::check_subboard_win(const SubBoard& sb, char sym) const {
    const auto& g = sb.cells;
    for (int i = 0; i < 3; ++i) {
        if (g[i][0] == sym && g[i][1] == sym && g[i][2] == sym) return true;
        if (g[0][i] == sym && g[1][i] == sym && g[2][i] == sym) return true;
    }
    if (g[0][0] == sym && g[1][1] == sym && g[2][2] == sym) return true;
    if (g[0][2] == sym && g[1][1] == sym && g[2][0] == sym) return true;
    return false;
}

bool UltimateBoard::is_subboard_full(const SubBoard& sb) const {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (sb.cells[r][c] == ' ') return false;
        }
    }
    return true;
}

bool UltimateBoard::check_main_board_win(char sym) const {
    for (int i = 0; i < 3; ++i) {
        if (boards[i][0].winner == sym && boards[i][1].winner == sym && boards[i][2].winner == sym) return true;
        if (boards[0][i].winner == sym && boards[1][i].winner == sym && boards[2][i].winner == sym) return true;
    }
    if (boards[0][0].winner == sym && boards[1][1].winner == sym && boards[2][2].winner == sym) return true;
    if (boards[0][2].winner == sym && boards[1][1].winner == sym && boards[2][0].winner == sym) return true;
    return false;
}

bool UltimateBoard::are_all_boards_closed() const {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (!boards[r][c].closed) return false;
        }
    }
    return true;
}

void UltimateBoard::update_active_board_after_move(int next_r, int next_c) {
    if (next_r >= 0 && next_r < 3 && next_c >= 0 && next_c < 3 && !boards[next_r][next_c].closed) {
        active_board_r = next_r;
        active_board_c = next_c;
    } else {
        active_board_r = -1;
        active_board_c = -1;
    }
}

bool UltimateBoard::update_board(const bgf::Move<char>& move) {
    int gr = move.get_x();
    int gc = move.get_y();
    char sym = move.get_symbol();

    if (gr < 0 || gr >= 9 || gc < 0 || gc >= 9) {
        return false;
    }

    int br = gr / 3;
    int bc = gc / 3;
    int lr = gr % 3;
    int lc = gc % 3;

    if (active_board_r != -1 && active_board_c != -1) {
        if (br != active_board_r || bc != active_board_c) {
            return false;
        }
    }

    SubBoard& target = boards[br][bc];

    if (target.closed || target.cells[lr][lc] != ' ') {
        return false;
    }

    target.cells[lr][lc] = sym;

    if (check_subboard_win(target, sym)) {
        target.winner = sym;
        target.closed = true;
    } else if (is_subboard_full(target)) {
        target.winner = 'D';
        target.closed = true;
    }

    update_active_board_after_move(lr, lc);

    return true;
}

bool UltimateBoard::is_win(const bgf::Player<char>& player) const {
    return check_main_board_win(player.get_symbol());
}

bool UltimateBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    if (check_main_board_win('X') || check_main_board_win('O')) {
        return false;
    }
    return are_all_boards_closed();
}

std::vector<std::vector<char>> UltimateBoard::get_display_matrix() const {
    std::vector<std::vector<char>> matrix(9, std::vector<char>(9, ' '));
    for (int br = 0; br < 3; ++br) {
        for (int bc = 0; bc < 3; ++bc) {
            for (int lr = 0; lr < 3; ++lr) {
                for (int lc = 0; lc < 3; ++lc) {
                    matrix[br * 3 + lr][bc * 3 + lc] = boards[br][bc].cells[lr][lc];
                }
            }
        }
    }
    return matrix;
}

int UltimateBoard::get_active_board_row() const {
    return active_board_r;
}

int UltimateBoard::get_active_board_col() const {
    return active_board_c;
}