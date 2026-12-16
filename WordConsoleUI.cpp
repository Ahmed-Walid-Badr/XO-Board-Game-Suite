#include "WordConsoleUI.h"
#include <cctype>
#include <iostream>
#include <limits>

WordConsoleUI::WordConsoleUI(int width)
    : StandardConsoleUI(width) {}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = -1, c = -1;
    char ch = ' ';
    std::cout << player.get_name() << " enter row, col, and letter: ";
    if (!(std::cin >> r >> c >> ch)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    return bgf::Move<char>(r, c, ch);
}