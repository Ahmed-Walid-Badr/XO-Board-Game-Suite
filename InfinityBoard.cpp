#include "InfinityBoard.h"

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3), grid(3, std::vector<char>(3, ' ')), move_count(0) {}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (r < 0 || r >= 3 || c < 0 || c >= 3 || grid[r][c] != ' ') {
        return false;
    }

    grid[r][c] = move.get_symbol();
    move_history.push_back(std::make_pair(r, c));
    move_count++;

    if (check_win_for_symbol(move.get_symbol())) {
        return true;
    }

    if (move_history.size() > 6) {
        std::pair<int, int> oldest_pos = move_history.front();
        move_history.pop_front();
        grid[oldest_pos.first][oldest_pos.second] = ' ';
    }

    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return check_win_for_symbol(player.get_symbol());
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

bool InfinityBoard::check_win_for_symbol(char sym) const {
    for (int i = 0; i < 3; ++i) {
        if (grid[i][0] == sym && grid[i][1] == sym && grid[i][2] == sym) return true;
        if (grid[0][i] == sym && grid[1][i] == sym && grid[2][i] == sym) return true;
    }
    if (grid[0][0] == sym && grid[1][1] == sym && grid[2][2] == sym) return true;
    if (grid[0][2] == sym && grid[1][1] == sym && grid[2][0] == sym) return true;

    return false;
}

std::vector<std::vector<char>> InfinityBoard::get_display_matrix() const {
    return grid;
}