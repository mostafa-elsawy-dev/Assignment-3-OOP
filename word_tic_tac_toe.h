#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <optional>
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

class WordBoard : public bgf::Board<char> {
    private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;
    static std::string to_upper(std::string s);
    bool is_valid_three_letter_word(char a, char b, char c)const;
    bool has_any_valid_word() const;

    public:
    explicit WordBoard(const std::string& dict_path = "dic.txt");
    void load_dictionary(const std::string& dict_path);
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordConsoleUI : public bgf::ConsoleUI<char>{
    public:
    WordConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
