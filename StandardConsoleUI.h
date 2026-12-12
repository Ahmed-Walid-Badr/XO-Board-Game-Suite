#ifndef STANDARDCONSOLEUI_H
#define STANDARDCONSOLEUI_H
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class StandardConsoleUI : public ConsoleUI<char>
{
    int rows;
    int cols;
    char sym1;
    char sym2;

    public:
    StandardConsoleUI(int rows, int cols, char s1 = 'X', char s2 = 'O');
    array<shared_ptr<Player<char>>, 2> setup_players();
    optional<Move<char>> get_human_move(const Player<char>& player);
};

#endif