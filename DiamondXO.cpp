#include "DiamondXO.h"
#include <cstdlib>
#include "BoardGame_Framework.h"
#include <algorithm>
#include <iostream>
#include <limits>

DiamondBoard::DiamondBoard() : bgf::Board <char> ( 7 , 7 , BLANK )
{
    for ( int i = 0 ; i < 7 ; i++ )
    {
        for ( int j = 0 ; j < 7 ; j++ )
        {
            if ( std:: abs ( i - 3 ) + std::abs ( j - 3 ) > 3 )
            {
                board [i][j] = INVALID ;
            }
                
        }
    }
}

bool DiamondBoard::is_valid_cell(int Row , int Colm ) const
{
    return in_bounds ( Row , Colm ) && board [Row][Colm] != INVALID ;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x () ;
    int y = move.get_y () ;

    if ( ! is_valid_cell ( x , y ) or board [x][y] != BLANK )
    {
        return false ;
    }

    board [x][y] = move.get_symbol () ;
    ++n_moves ;
    return true ;
}








DiamondUI::DiamondUI ()
    : bgf::ConsoleUI <char> (3) {
}

bgf:: PlayerType DiamondUI :: promot_type ( const std:: string & label )
{
    std::cout << "Choose " << label << " type : " << std::endl
    << "1. Human" << std::endl
    << "2. Random Computer" << std::endl ;

    int choice = 1 ;

    while ( ! ( std::cin >> choice ) or choice < 1 or choice > 2 )
    {
        std::cin.clear () ;
        std::cin.ignore ( std:: numeric_limits < std:: streamsize> :: max () , '\n' ) ;
        std::cout << "Invalid input. Please enter 1 or 2 : ";
    }
    return ( choice == 2 ) ? bgf::PlayerType::RANDOM : bgf:: PlayerType::HUMAN ;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players() {
    auto create_player = [ this ] ( const std::string & label , char symbol ) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name ( label ) ;
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}



std::optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char>& player)
{
    int x, y ;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 )
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6 : ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}