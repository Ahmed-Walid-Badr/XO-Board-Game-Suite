#include "Games.h"
#include <iostream>
#include <memory>

int main() {
    int choice;
    std::cout << "1. SUS\n2. Four-in-a-row\n3. Obstacles Tic-Tac-Toe\n4. Memory Tic-Tac-Toe\nChoose a game: ";
    if (!(std::cin >> choice)) return 0;

    if (choice == 1) {
        auto board = std::make_shared<SUSBoard>();
        auto ui = std::make_shared<SUSConsoleUI>();
        auto players = ui->setup_players();
        bgf::GameEngine<char> game(board, players, ui);
        game.run();
        std::cout << "S score: " << board->get_score('S') << "\n";
        std::cout << "U score: " << board->get_score('U') << "\n";
    } else if (choice == 2) {
        auto board = std::make_shared<FourBoard>();
        auto ui = std::make_shared<FourConsoleUI>();
        auto players = ui->setup_players();
        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    } else if (choice == 3) {
        auto board = std::make_shared<ObstaclesBoard>();
        auto ui = std::make_shared<ObstaclesConsoleUI>();
        auto players = ui->setup_players();
        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    } else if (choice == 4) {
        auto board = std::make_shared<MemoryBoard>();
        auto ui = std::make_shared<MemoryConsoleUI>();
        auto players = ui->setup_players();
        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    } else {
        std::cout << "Invalid choice.\n";
    }
    return 0;
}
