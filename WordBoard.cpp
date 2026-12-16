#include "WordBoard.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <string>

WordBoard::WordBoard(const std::string& dict_path)
    : bgf::Board<char>(3, 3), grid(3, std::vector<char>(3, ' ')), moves(0) {
    load_dict(dict_path);
}

void WordBoard::load_dict(const std::string& path) {
    std::ifstream file(path);
    std::string word;
    while (file >> word) {
        if (word.size() == 3) {
            for (char& ch : word) {
                ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            }
            dict.insert(word);
        }
    }
}

bool WordBoard::has_valid_word() const {
    auto check_line = [&](char a, char b, char c) -> bool {
        if (a == ' ' || b == ' ' || c == ' ') return false;
        std::string w = {a, b, c};
        return dict.find(w) != dict.end();
    };

    for (int i = 0; i < 3; ++i) {
        if (check_line(grid[i][0], grid[i][1], grid[i][2])) return true;
        if (check_line(grid[0][i], grid[1][i], grid[2][i])) return true;
    }
    if (check_line(grid[0][0], grid[1][1], grid[2][2])) return true;
    if (check_line(grid[0][2], grid[1][1], grid[2][0])) return true;

    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (r < 0 || r >= 3 || c < 0 || c >= 3 || grid[r][c] != ' ') {
        return false;
    }
    if (!std::isalpha(static_cast<unsigned char>(ch))) {
        return false;
    }

    grid[r][c] = ch;
    ++moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return has_valid_word();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return moves >= 9 && !has_valid_word();
}

std::vector<std::vector<char>> WordBoard::get_display_matrix() const {
    return grid;
}