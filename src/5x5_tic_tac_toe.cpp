#include "5x5_tic_tac_toe.h"
#include <iostream>
#include <limits>

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK){}

char FiveByFiveBoard::opponent_symbol(char sym) { 
    return (sym == 'X' || sym == 'x')? 'O' : 'X';
}

int FiveByFiveBoard::count_three_in_a_row(char sym) const {
    int count =0;

    for(int r=0; r<rows; r++){
        for(int c=0; c<=columns-3; c++){
            if(board[r][c] == sym && board[r][c+1] == sym && board[r][c+2] == sym){
                count++;
            }
        }
    }
    for(int c=0; c<columns; c++){
        for(int r=0; r<=rows-3; r++){
            if(board[r][c] == sym && board[r+1][c] == sym && board[r+2][c] == sym){
                count++;
            }
        }
    }
    for(int r=0; r<=rows-3; r++){
        for(int c=0; c<=columns-3; c++){
            if(board[r][c] == sym && board[r+1][c+1] == sym && board[r+2][c+2] == sym){
                count++;
            }
        }
    }
    for(int r=0; r<=rows-3; r++){
        for(int c=2; c<columns; c++){
            if(board[r][c] == sym && board[r+1][c-1] == sym && board[r+2][c-2] == sym){
                count++;
            }
        }
    }
    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if(n_moves > MAX_MOVES) return false;
    if(!in_bounds(x, y)) return false;
    if(board[x][y] != BLANK) return false;
    if(sym !='X' && sym !='O') return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const{
    if(n_moves < MAX_MOVES) return false;
    char me = player.get_symbol();
    return count_three_in_a_row(me) > count_three_in_a_row(opponent_symbol(me));
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const{
    if(n_moves < MAX_MOVES) return false;
    char me = player.get_symbol();
    return count_three_in_a_row(me) < count_three_in_a_row(opponent_symbol(me));
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const{
    if(n_moves < MAX_MOVES) return false;
    char me = player.get_symbol();
    return count_three_in_a_row(me) == count_three_in_a_row(opponent_symbol(me));
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    if(n_moves >= MAX_MOVES) return moves;

    for(int r=0; r<rows; r++){
        for(int c=0; c<columns; c++){
            if(board[r][c] == BLANK){
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

int FiveByFiveBoard::get_score(char sym) const{
    return count_three_in_a_row(sym);
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(1){}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players(){
    std::string n1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType t1 = prompt_player_type("Player 1 (X)");
    std::string n2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType t2 = prompt_player_type("Player 2 (O)");
    // Smart AI is not implemented for this game: play it as Random Computer
    if(t1 == bgf::PlayerType::AI) t1 = bgf::PlayerType::RANDOM;
    if(t2 == bgf::PlayerType::AI) t2 = bgf::PlayerType::RANDOM;

    auto make_player = [](const std::string& name, char sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>>{
        if(type == bgf::PlayerType::RANDOM){
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, type);
    };
    return {make_player(n1, 'X', t1), make_player(n2, 'O', t2)};
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player){
    int r = -1, c= -1;
    std::cout<< player.get_name() << " (" << player.get_symbol() << ") enter your row and col [0..4]";
    if(!(std::cin>> r >> c)){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
