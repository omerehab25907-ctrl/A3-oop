#include "4×4_Game.h"
#include <iostream>
#include <cstdlib>
#include <limits>
// ==================== 4×4 Board ====================
FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4,4,Blank) {
    board[0][0]='O';
    board[0][1]='X';
    board[0][2]='O';
    board[0][3]='X';
    board[3][0]='X';
    board[3][1]='O';
    board[3][2]='X';
    board[3][3]='O';
}
// Move player's piece
bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    int x=move.get_x();
    int y=move.get_y();
    char sym=move.get_symbol();
    if(!move.has_origin()||!in_bounds(x,y)) {
        return false;
    }
    auto origin=move.get_origin();
    int from_x=origin->first;
    int from_y=origin->second;
    if(!in_bounds(from_x,from_y)||board[from_x][from_y]!=sym||board[x][y]!=Blank) {
        return false;
    }
    if(std::abs(from_x-x)+std::abs(from_y-y)!=1) {
        return false;
    }
    board[from_x][from_y]=Blank;
    board[x][y]=sym;
    ++n_moves;
    return true;
}
// Undo the player's move
bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    int x=move.get_x();
    int y=move.get_y();
    char sym=move.get_symbol();
    if(!move.has_origin()||!in_bounds(x,y)) {
        return false;
    }
    auto origin=move.get_origin();
    int from_x=origin->first;
    int from_y=origin->second;
    if(!in_bounds(from_x,from_y)||board[x][y]!=sym||board[from_x][from_y]!=Blank) {
        return false;
    }
    board[x][y]=Blank;
    board[from_x][from_y]=sym;
    --n_moves;
    return true;
}
// Check if the player wins
bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char sym=player.get_symbol();
    // Check rows
    for(int i=0;i<4;i++) {
        for(int j=0;j<2;j++) {
            if(board[i][j]==sym&&board[i][j+1]==sym&&board[i][j+2]==sym)
                return true;
        }
    }
    // Check columns
    for(int i=0;i<2;i++) {
        for(int j=0;j<4;j++) {
            if(board[i][j]==sym&&board[i+1][j]==sym&&board[i+2][j]==sym)
                return true;
        }
    }
    // Check diagonal
    for(int i=0;i<2;i++) {
        for(int j=0;j<2;j++) {
            if(board[i][j]==sym&&board[i+1][j+1]==sym&&board[i+2][j+2]==sym)
                return true;
        }
    }
    for(int i=0;i<2;i++) {
        for(int j=2;j<4;j++) {
            if(board[i][j]==sym&&board[i+1][j-1]==sym&&board[i+2][j-2]==sym)
                return true;
        }
    }
    return false;
}
// Check if the game is a draw
bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    char opponent=(player.get_symbol()=='X')?'O':'X';
    return get_valid_moves(opponent).empty();
}
// Create a copy of the board
std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}
// Get all valid moves
std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    int dx[4]={-1,1,0,0};
    int dy[4]={0,0,-1,1};
    for(int i=0;i<rows;i++) {
        for(int j=0;j<columns;j++) {
            if(board[i][j]==symbol) {
                for(int k=0;k<4;k++) {
                    int new_x=i+dx[k];
                    int new_y=j+dy[k];
                    if(in_bounds(new_x,new_y)&&board[new_x][new_y]==Blank) {
                        moves.push_back(bgf::Move<char>(new_x,new_y,symbol,i,j));
                    }
                }
            }
        }
    }
    return moves;
}
// ==================== 4×4ConsoleUI ====================
FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {
}
// Setup the two players
std::array<std::shared_ptr<bgf::Player<char>>,2> FourByFourConsoleUI::setup_players() {
    auto create_player=[this](const std::string& label,char symbol)->std::shared_ptr<bgf::Player<char>> {
        std::string name=prompt_player_name(label);
        bgf::PlayerType type=prompt_player_type(label);
        switch(type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name,symbol);
        case bgf::PlayerType::AI:
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name,symbol,bgf::PlayerType::HUMAN);
        }
    };
    return {
        create_player("Player X",'X'),
        create_player("Player O",'O')
    };
}
// Get human player's move
std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_x,from_y,x,y;
    std::cout<<"\n"<<player.get_name()<<" ("<<player.get_symbol()<<"), enter source x and y, and destination x and y: ";
    while(!(std::cin>>from_x>>from_y>>x>>y)||from_x<0||from_x>3||from_y<0||from_y>3||x<0||x>3||y<0||y>3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        std::cout<<"Invalid input. please enter numbers between 0 and 3: ";
    }
    return bgf::Move<char>(x,y,player.get_symbol(),from_x,from_y);
}