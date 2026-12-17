#include <iostream>
#include <limits>
#include <memory>

#include "4x4 Tic-Tac-Toe.h"
#include "5x5_tic_tac_toe.h"
#include "Diamond_Game.h"
#include "FourInARow.h"
#include "Memory_Game.h"
#include "Misere_game.h"
#include "Numerical_Game.h"
#include "Obstacles Tic-Tac-Toe.h"
#include "Pyramid Tic-Tac-Toe.h"
#include "SUS.h"
#include "word_tic_tac_toe.h"
#include "XO_Game.h"

// For games that only provide a Board class and a UI class
template <typename BoardType, typename UIType, typename T = char>
void run_game() {
    auto ui = std::make_shared<UIType>();
    auto board = std::make_shared<BoardType>();
    auto players = ui->setup_players();

    bgf::GameEngine<T> engine(board, players, ui);
    engine.run();
}

struct Game {
    const char* name;
    void (*play)();
};

int main() {
    const Game games[] = {
        { "XO (3x3)",                run_game<XOBoard, XOConsoleUI> },
        { "Four-in-a-Row",           fiar::play_game },
        { "5x5 Tic-Tac-Toe",         run_game<FiveByFiveBoard, FiveByFiveConsoleUI> },
        { "Word Tic-Tac-Toe",        run_game<WordBoard, WordConsoleUI> },
        { "Misere Tic-Tac-Toe",      run_game<MisereBoard, MisereConsoleUI> },
        { "Diamond Tic-Tac-Toe",     run_game<DiamondBoard, DiamondConsoleUI> },
        { "4x4 Tic-Tac-Toe",         fbf::play_game },
        { "Pyramid Tic-Tac-Toe",     pyr::play_game },
        { "SUS",                     sus::play_game },
        { "Obstacles Tic-Tac-Toe",   obs::play_game },
        { "Memory Tic-Tac-Toe",      mem::play_game },
        { "Numerical Tic-Tac-Toe",   run_game<NumericalBoard, NumericalConsoleUI, int> },
    };
    const int count = static_cast<int>(sizeof(games) / sizeof(games[0]));

    while (true) {
        std::cout << "\n========== Board Games ==========\n";
        for (int i = 0; i < count; i++) {
            std::cout << i + 1 << ". " << games[i].name << "\n";
        }
        std::cout << "0. Exit\n> ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice.\n";
            continue;
        }

        if (choice == 0) break;
        if (choice < 1 || choice > count) {
            std::cout << "Invalid choice.\n";
            continue;
        }

        games[choice - 1].play();
    }

    return 0;
}
