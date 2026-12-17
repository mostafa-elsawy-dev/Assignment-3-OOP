#include "word_tic_tac_toe.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

WordBoard::WordBoard(const std::string& dict_path):bgf::Board<char>(3, 3, BLANK){
    load_dictionary(dict_path);
}

std::string WordBoard::to_upper(std::string s){
    for(char& ch: s){
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return s;
}

void WordBoard::load_dictionary(const std::string& dict_path){
    dictionary.clear();
    std::ifstream file(dict_path);
    if(!file.is_open()){
        std::cerr << "Warning: Could no open dictionary file: " << dict_path << "\n";
        return;
    }

    std::string word;
    while(file>>word){
        word = to_upper(word);
        if(word.size()==3){
            dictionary.insert(word);
        }
    }
}

bool WordBoard::is_valid_three_letter_word(char a, char b, char c) const{
    if(a == BLANK || b == BLANK || c == BLANK) return false;
    std::string word = {a, b, c};
    return dictionary.find(word) != dictionary.end();
}

bool WordBoard::has_any_valid_word() const {
    for(int r=0; r<3; r++){
        if(is_valid_three_letter_word(board[r][0], board[r][1], board[r][2])){
            return true;
        }
    }
    for(int c=0; c<columns; c++){
        if(is_valid_three_letter_word(board[0][c], board[1][c], board[2][c])){
            return true;
        }
    }
    if(is_valid_three_letter_word(board[0][0], board[1][1], board[2][2])){
        return true;
    }
    if(is_valid_three_letter_word(board[0][2], board[1][1], board[2][0])){
        return true;
    }
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if(!in_bounds(x, y)) return false;
    if(board[x][y] != BLANK) return false;
    if(ch< 'A' || ch> 'Z') return false;

    board[x][y] = ch;
    ++n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>&) const{
    return has_any_valid_word();
}

bool WordBoard::is_draw(const bgf::Player<char>&) const{
    return (n_moves >= 9) && !has_any_valid_word();
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const{
    std::vector<bgf::Move<char>> moves;
    for(int r=0; r<3; r++){
        for(int c=0; c<3; c++){
            if(board[r][c] == BLANK){
                for(char ch='A'; ch<='Z'; ch++){
                    moves.emplace_back(r, c, ch);
                }
            }
        }
    }
    return moves;
}

WordConsoleUI::WordConsoleUI():bgf::ConsoleUI<char>(1){}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players(){
    std::string n1 = prompt_player_name("Player 1");
    bgf::PlayerType t1 = prompt_player_type("Player 1");

    std::string n2 = prompt_player_name("Player 2");
    bgf::PlayerType t2 = prompt_player_type("Player 2");

    // Smart AI is not implemented for this game: play it as Random Computer
    if(t1 == bgf::PlayerType::AI) t1 = bgf::PlayerType::RANDOM;
    if(t2 == bgf::PlayerType::AI) t2 = bgf::PlayerType::RANDOM;

    auto make_player = [](const std::string& name, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>>{
        if(type == bgf::PlayerType::RANDOM){
            return std::make_shared<bgf::RandomPlayer<char>>(name, 'A');
        }
        return std::make_shared<bgf::Player<char>>(name, 'A', type);
    };
    return { make_player(n1, t1), make_player(n2, t2)};
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player){
    int r = -1, c = -1;
    char letter = ' ';
    std::cout<< player.get_name() << "enter row, col [0..2] and letter [A-Z]: ";

    if(!(std::cin>>r>>c>>letter)){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, letter);
}
