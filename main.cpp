#include "BoardGame_Framework.h"
#include "FiveByFiveBoard.h"
#include "InfinityBoard.h"
#include "StandardConsoleUI.h"
#include "UltimateBoard.h"
#include "WordBoard.h"
#include "WordConsoleUI.h"
#include <iostream>
#include <limits>
#include <memory>

int main() {
    std::cout << "Choose game:\n"
              << "1. Infinity (3x3)\n"
              << "2. Five-by-Five (5x5)\n"
              << "3. Ultimate (9x9)\n"
              << "4. Word (3x3)\n> ";

    int choice = 1;
    while (!(std::cin >> choice) || choice < 1 || choice > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter 1 to 4: ";
    }

    std::shared_ptr<bgf::Board<char>> board;
    std::shared_ptr<bgf::UI<char>> ui;

    if (choice == 1) {
        board = std::make_shared<InfinityBoard>();
        ui = std::make_shared<StandardConsoleUI>(3);
    } else if (choice == 2) {
        board = std::make_shared<FiveByFiveBoard>();
        ui = std::make_shared<StandardConsoleUI>(3);
    } else if (choice == 3) {
        board = std::make_shared<UltimateBoard>();
        ui = std::make_shared<StandardConsoleUI>(3);
    } else {
        board = std::make_shared<WordBoard>("dic.txt");
        ui = std::make_shared<WordConsoleUI>(3);
    }

    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    return 0;
}