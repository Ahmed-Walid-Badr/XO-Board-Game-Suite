#include "WordBoard.h"
#include <cctype>
#include <fstream>

WordBoard::WordBoard(const std::string& dict_path)
    : bgf::Board<char>(3, 3, ' ') {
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
        if (check_line(board[i][0], board[i][1], board[i][2])) return true;
        if (check_line(board[0][i], board[1][i], board[2][i])) return true;
    }
    if (check_line(board[0][0], board[1][1], board[2][2])) return true;
    if (check_line(board[0][2], board[1][1], board[2][0])) return true;

    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(r, c) || board[r][c] != ' ') {
        return false;
    }
    if (!std::isalpha(static_cast<unsigned char>(ch))) {
        return false;
    }

    board[r][c] = ch;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();

    if (n_moves <= 0 || !in_bounds(r, c) || board[r][c] == ' ') {
        return false;
    }

    board[r][c] = ' ';
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return has_valid_word();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves >= 9 && !has_valid_word();
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
    if (!std::isalpha(static_cast<unsigned char>(ch))) {
        ch = 'A';
    }
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == ' ') {
                moves.emplace_back(r, c, ch);
            }
        }
    }
    return moves;
}