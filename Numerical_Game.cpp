#include "Numerical_Game.h"
#include <iostream>
#include <limits>

NumericalBoard::NumericalBoard():Board<int>(3, 3, BLANK){}
bool NumericalBoard::update_board(const bgf:: Move<int>& move){
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if(!in_bounds(x,y) || board[x][y] != BLANK) return false;
    if(num<1 || num>9 || used[num]) return false;
    if(n_moves%2==0 && num%2==0) return false;
    if(n_moves%2==1 && num%2!=0) return false;

    board[x][y] = num;
    used[num] = true;
    n_moves++;
    return true;
}

bool NumericalBoard::is_line_15(int a, int b, int c) const{
    return(a!=BLANK && b!=BLANK && c!=BLANK && (a+b+c==15));
}

bool NumericalBoard::is_win(const bgf:: Player<int>& player) const{
    for(int i=0; i<3; i++){
        if(is_line_15(board[i][0], board[i][1], board[i][2])) return true;
        if(is_line_15(board[0][i], board[1][i], board[2][i])) return true;
    }
    if(is_line_15(board[0][2], board[1][1], board[2][0])) return true;
    if(is_line_15(board[0][0], board[1][1], board[2][2])) return true;
    return false;
}

bool NumericalBoard::is_draw(const bgf:: Player<int>& player) const{
    return(n_moves==9 && !is_win(player));
}

bool NumericalBoard::undo_move(const bgf:: Move<int>& move){
    int x = move.get_x();
    int y = move.get_y();
    if(!in_bounds(x, y) || board[x][y]==BLANK) return false;
    used[board[x][y]] = false;
    board[x][y] = BLANK;
    n_moves--;
    return true;
}
std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const{
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const{
    std::vector<bgf::Move<int>> moves;
    bool need_odd = (n_moves%2==0);
    for(int i=0; i<3; i++){
        for(int j=0; j<3; j++){
            for(int num=1; num<10; num++){
                if(board[i][j]==BLANK && !used[num] &&((need_odd && num%2==1) || (!need_odd && num%2==0))){
                    moves.emplace_back(i, j, num);
                }
            }
        }
    }
    return moves;
}
NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3){}
std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players(){
    std::string name1 = prompt_player_name("player 1 (Odd: 1,3,5,7,9)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    std::shared_ptr<bgf::Player<int>> p1;
    if(type1 == bgf::PlayerType::RANDOM){
        p1 = std::make_shared<bgf::RandomPlayer<int>>(name1, 1);
    } 
    else{
        p1 = std::make_shared<bgf::Player<int>>(name1, 1, bgf::PlayerType::HUMAN);
    }
    std::string name2 = prompt_player_name("player 2 (Even: 2,4,6,8)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");
    std::shared_ptr<bgf::Player<int>> p2;
    if(type2 == bgf::PlayerType::RANDOM){
        p2 = std::make_shared<bgf::RandomPlayer<int>>(name2, 2);
    } 
    else{
        p2 = std::make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);
    }
    return {p1, p2};
}
std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player){
    std::cout<< player.get_name() <<  "(" << (player.get_symbol()==1 ? "Odd" : "Even")<< "), enter row col number: ";
    int x, y, num;
    if(!(std::cin>> x >> y >> num)){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        return std::nullopt;
    }
    return bgf::Move<int>(x, y, num);
}
