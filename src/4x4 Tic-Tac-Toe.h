#pragma once

#include "BoardGame_Framework.h"

namespace fbf {

    class FourByFourBoard : public bgf::Board<char> {
    public:
        FourByFourBoard();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        // Every legal token move for this symbol (used by the random player)
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };

    // ---------------------------------------------------------------
    // FourByFourConsoleUI: console input/output for the game.
    // ---------------------------------------------------------------
    class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
    public:
        FourByFourConsoleUI();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

    private:
        std::shared_ptr<bgf::Player<char>> create_player(std::string label, char symbol);
    };

    // Runs one full game 
    void play_game();

}
