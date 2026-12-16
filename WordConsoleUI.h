#ifndef WORD_CONSOLE_UI_H
#define WORD_CONSOLE_UI_H

#include "StandardConsoleUI.h"
#include <optional>

class WordConsoleUI : public StandardConsoleUI {
public:
    explicit WordConsoleUI(int width = 3);

    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif