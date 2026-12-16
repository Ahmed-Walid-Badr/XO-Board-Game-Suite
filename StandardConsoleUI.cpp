#include "StandardConsoleUI.h"
#include <iostream>
#include <limits>

StandardConsoleUI::StandardConsoleUI(int width)
    : bgf::ConsoleUI<char>(width) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> StandardConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    auto make_p = [](const std::string& name, char sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>> {
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, type);
    };

    return { make_p(name1, 'X', type1), make_p(name2, 'O', type2) };
}

std::optional<bgf::Move<char>> StandardConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = -1, c = -1;
    std::cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col: ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}