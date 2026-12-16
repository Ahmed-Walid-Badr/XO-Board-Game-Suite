#include "StandardConsoleUI.h"
#include "MinMaxPlayer.h"

StandardConsoleUI::StandardConsoleUI(int rows, int cols, char s1, char s2) : rows(rows), cols(cols), sym1(s1), sym2(s2){}



array<shared_ptr<Player<char>>, 2> StandardConsoleUI::setup_players()
{
    array<shared_ptr<Player<char>>, 2> players;
    
    auto create_players_lambda = [this](string label, char symbol) -> shared_ptr<Player<char>>
    {
        PlayerType type = prompt_player_type(label);
        string name = prompt_player_name(label);

        switch(type)
        {
            case PlayerType::HUMAN:
            {
                return make_shared<Player<char>> (name, symbol, type);
            }
            

            case PlayerType::RANDOM:
            {
                return make_shared<RandomPlayer<char>> (name, symbol);
            }
            

            case PlayerType::AI:
            {
                char opp_symbol = (symbol == sym1) ? sym2 : sym1;
                return make_shared<MinMaxPlayer<char>>(name, symbol, opp_symbol, 4);
            }
            
        }
    };

    string player_n1 = "Player ";
    player_n1 += sym1;
    string player_n2 = "Player ";
    player_n2 += sym2;

    players[0] = create_players_lambda(player_n1, sym1);
    players[1] = create_players_lambda(player_n2, sym2);

    return players;
}



optional<Move<char>> StandardConsoleUI::get_human_move(const Player<char>& player)
{
    int x, y;
    cout<<'\n'<<player.get_name()<<" ("<<player.get_symbol()<<")'s turn. Enter the target row (x) and column (y): ";
    while (!(std::cin >> x >> y) || x < 0 || x > rows || y < 0 || y > cols) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter row number between 0 and "<<rows<<" & column number between 0 and "<<cols<<" : ";
    }
    return Move<char> (x, y, player.get_symbol());
}