#include "Memory_Game.h"

namespace mem {

    const char EMPTY = '.';          
    const char SHOW_EMPTY = ' ';     
    const char SHOW_TAKEN = '#';     

    // ======================= MemoryBoard =======================

    MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, EMPTY) {}

    bool MemoryBoard::update_board(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();

        // outside the board
        if (!in_bounds(x, y)) {
            return false;
        }

        // cell is already taken
        if (board[x][y] != EMPTY) {
            return false;
        }

        board[x][y] = move.get_symbol();
        n_moves++;
        return true;
    }

    bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
        char s = player.get_symbol();

        // check rows and columns
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == s && board[i][1] == s && board[i][2] == s) {
                return true;
            }
            if (board[0][i] == s && board[1][i] == s && board[2][i] == s) {
                return true;
            }
        }

        // check the two diagonals
        if (board[0][0] == s && board[1][1] == s && board[2][2] == s) {
            return true;
        }
        if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
            return true;
        }

        return false;
    }

    bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
        return n_moves == 9 && !is_win(player);
    }

    std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    moves.push_back(bgf::Move<char>(i, j, symbol));
                }
            }
        }

        return moves;
    }

    std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
        std::vector<std::vector<char>> screen(3, std::vector<char>(3, SHOW_EMPTY));

        // put a mark on every taken cell (without showing X or O)
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] != EMPTY) {
                    screen[i][j] = SHOW_TAKEN;
                }
            }
        }

        return screen;
    }

    // ===================== MemoryConsoleUI =====================

    MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::shared_ptr<bgf::Player<char>> MemoryConsoleUI::create_player(std::string label, char symbol) {
        std::string name = prompt_player_name(label);
        int choice = 0;

        std::cout << "Choose " << label << " type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n> ";

        // repeat until the user enters 1 or 2
        while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 1) {
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }

        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

        players[0] = create_player("Player 1 (X)", 'X');
        players[1] = create_player("Player 2 (O)", 'O');

        return players;
    }

    std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int x, y;

        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0-2): ";

        // the user typed something that is not a number
        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;     // the engine prints "Invalid move"
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }

    // ============================ play_game ============================
    void play_game() {
        auto ui = std::make_shared<MemoryConsoleUI>();
        auto board = std::make_shared<MemoryBoard>();
        auto players = ui->setup_players();

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    }

}
