#pragma once

#include "BoardGame_Framework.h"

namespace obs {

    class ObstaclesBoard : public bgf::Board<char> {
    private:
        std::mt19937 rng;

        // turns two random empty cells into obstacles
        void add_obstacles(int count);
        int  count_empty() const;

    public:
        ObstaclesBoard();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        // Needed by the random player
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    };

    // ---------------------------------------------------------------
    // ObstaclesConsoleUI: console input/output for the game.
    // ---------------------------------------------------------------
    class ObstaclesConsoleUI : public bgf::ConsoleUI<char> {
    public:
        ObstaclesConsoleUI();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

    private:
        std::shared_ptr<bgf::Player<char>> create_player(std::string label, char symbol);
    };

    // Runs one full game 
    void play_game();

} 