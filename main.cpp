#include "StandardConsoleUI.h"
#include "SUS_XO.h"
#include "Four_XO.h"
#include "Obstacle_XO.h"
#include "MisereXO.h"
#include "DiamondXO.h"
#include "FourByFour_XO.h"
#include "Memory_XO.h"
#include "Pyramid_XO.h"
#include "XO_Game.h"

template <typename T, typename M>
void play_game ()
{
    auto board = make_shared <T> ();
    auto ui = make_shared <M> ();
    auto players = ui -> setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}

template < typename T>
void play_game (int rows, int cols, char sym1, char sym2)
{
    auto board = make_shared <T> ();
    auto ui = make_shared <StandardConsoleUI> (rows, cols, sym1, sym2);
    auto players = ui -> setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}





int main ()
{
    while(true)
    {
        cout
        << "=======================================\n"
        << "||              STEAMOX              ||\n"
        << "=======================================\n"
        << "||     1.  SUS Tic-Tac-Toe           ||\n"           
        << "||                                   ||\n"
        << "||     2.  Four-in-a-Row Tic-Tac-Toe ||\n"
        << "||                                   ||\n"
        << "||     3.  Five-by-Five Tic-Tac-Toe  ||\n"
        << "||                                   ||\n"
        << "||     4.  Word Tic-Tac-Toe          ||\n"
        << "||                                   ||\n"
        << "||     5.  Misere Tic-Tac-Toe        ||\n"
        << "||                                   ||\n"
        << "||     6.  Diamond Tic-Tac-Toe       ||\n"
        << "||                                   ||\n"    
        << "||     7.  Four-by-Four Tic-Tac-Toe  ||\n"
        << "||                                   ||\n"
        << "||     8.  Pyramid Tic-Tac-Toe       ||\n"
        << "||                                   ||\n"
        << "||     9.  Numerical Tic-Tac-Toe     ||\n"
        << "||                                   ||\n"
        << "||     10. Obstacles Tic-Tac-Toe     ||\n"
        << "||                                   ||\n"
        << "||     11. Infinity Tic-Tac-Toe      ||\n"
        << "||                                   ||\n"
        << "||     12. Ultimate Tic-Tac-Toe      ||\n"
        << "||                                   ||\n"
        << "||     13. Memory Tic-Tac-Toe        ||\n"
        << "||                                   ||\n"
        << "||     14. Normal Tic-Tac-Toe        ||\n"
        << "||                                   ||\n"
        << "||     0.    Exit SteamOX            ||\n"
        << "=======================================\n\n"
        <<"Choose a game mode: ";
        int choice;
        cin >> choice;
        cout<<'\n';
        
        if (choice == 0)
        {
            cout << "Exiting SteamOX...Goodbye!\n";
            return 0;
        }

        switch (choice)
        {
            case 1:
            {
               play_game<SUSBoard> (3, 3, 'S', 'U');
               break;
            }

            case 2:
            {
               play_game<FourBoard, FourConsoleUI> ();
               break;
            }

            case 5:
            {
               play_game<XOBoard> (3, 3, 'X', 'O');
               break;
            }

            // case 6:
            // {
            //    play_game<DiamondBoard> (7, 7, 'X', 'O');
            //    break;
            // }

            case 7:
            {
                play_game<FourByFourBoard, FourByFourConsoleUI> ();
                break;
            }

            case 8:
            {
                play_game<PyramidBoard>(3, 5, 'X', 'O');
                break;
            }

            case 10:
            {
               play_game<ObstaclesBoard> (6, 6, 'X', 'O');
               break;
            }

            case 13:
            {
               play_game<MemoryBoard> (3, 3, 'X', 'O');
               break;
            }

            case 14:
            {
               play_game<XOBoard> (3, 3, 'X', 'O');
               break;
            }

            default:
            {
                cout << "Invalid Choice\n";
                continue;
            }
        }
    }
    


    
}