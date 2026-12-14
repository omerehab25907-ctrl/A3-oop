#include "Pyramid_Game.h"
#include <iostream>
#include <limits>
// ==================== PyramidBoard ====================
PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, Invalid) {
    board[0][2] = Blank;
    board[1][1] = Blank;
    board[1][2] = Blank;
    board[1][3] = Blank;
    board[2][0] = Blank;
    board[2][1] = Blank;
    board[2][2] = Blank;
    board[2][3] = Blank;
    board[2][4] = Blank;
}
// Update the board with player's move
bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x=move.get_x();
    int y=move.get_y();
    char sym=move.get_symbol();
    if(!in_bounds(x, y)||board[x][y]!=Blank) { 
        return false;
    }
    board[x][y]=sym;
    ++n_moves;
    return true;
}
// Undo the player's move
bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x=move.get_x();
    int y=move.get_y();
    if(!in_bounds(x, y)||board[x][y]==Blank||board[x][y]==Invalid) {
        return false;
    }
    board[x][y] = Blank;
    --n_moves;
    return true;
}
// Check if the player wins
bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char sym=player.get_symbol();
    // Check middle row
    if (board[1][1]==sym&&board[1][2]==sym&&board[1][3]==sym)
        return true;
    // Check bottom row
    if (board[2][0]==sym&&board[2][1]==sym&&board[2][2]==sym)
        return true;
    if (board[2][1]==sym&&board[2][2]==sym&&board[2][3]==sym)
        return true;
    if (board[2][2]==sym&&board[2][3]==sym&&board[2][4]==sym)
        return true;
    // Check vertical line
    if (board[0][2]==sym&&board[1][2]==sym&&board[2][2]==sym)
        return true;
    // Check diagonals
    if (board[0][2]==sym&&board[1][1]==sym&&board[2][0]==sym)
        return true;
    if (board[0][2]==sym&&board[1][3]==sym&&board[2][4]==sym)
        return true;
    return false;
}
// Check if the game is a draw
bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves==9&&!is_win(player);
}
// Create a copy of the board
std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}
// Get all valid moves
std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for(int i=0;i<rows;i++) {
        for(int j=0;j<columns;j++) {
            if(board[i][j]==Blank) {
                moves.push_back(bgf::Move<char>(i,j,symbol));
            }
        }
    }
    return moves;
}
// ==================== PyramidConsoleUI ====================
PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {
}
// Setup the two players
std::array<std::shared_ptr<bgf::Player<char>>,2> PyramidConsoleUI::setup_players() {
    auto create_player=[this](const std::string& label,char symbol)->std::shared_ptr<bgf::Player<char>> {
        std::string name=prompt_player_name(label);
        bgf::PlayerType type=prompt_player_type(label);
        switch(type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name,symbol);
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
std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x,y;
    std::cout<<"\n"<<player.get_name()<<" ("<<player.get_symbol()<<"), enter x and y: ";
    while(!(std::cin>>x>>y)||x<0||x>2||y<0||y>4||(x==0&&y!=2)||(x==1&&(y<1||y>3))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        std::cout<<"Invalid input. Please enter a valid pyramid position: ";
    }
    return bgf::Move<char>(x,y,player.get_symbol());
}