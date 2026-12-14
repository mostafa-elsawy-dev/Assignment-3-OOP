#include "Pyramid Tic-Tac-Toe.h"

namespace pyr {

    const char EMPTY = '.';      
    const char INVALID = ' '; 

    // ======================= PyramidBoard =======================

    PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, INVALID) {
        // top row: 1 cell
        board[0][2] = EMPTY;

        // middle row: 3 cells
        for (int j = 1; j <= 3; j++) {
            board[1][j] = EMPTY;
        }

        // base row: 5 cells
        for (int j = 0; j <= 4; j++) {
            board[2][j] = EMPTY;
        }
    }

    bool PyramidBoard::update_board(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();

        // outside the grid
        if (!in_bounds(x, y)) {
            return false;
        }

        // outside the pyramid or already taken
        if (board[x][y] != EMPTY) {
            return false;
        }

        board[x][y] = move.get_symbol();
        n_moves++;
        return true;
    }

    bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
        char s = player.get_symbol();

        // directions: right, down, diagonal down-right, diagonal down-left
        const int dr[4] = { 0, 1, 1, 1 };
        const int dc[4] = { 1, 0, 1, -1 };

        // Invalid cells never equal a player symbol, so every line of
        // 3 cells that really exists inside the pyramid is checked.
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                for (int d = 0; d < 4; d++) {
                    int endR = i + 2 * dr[d];
                    int endC = j + 2 * dc[d];
                    if (!in_bounds(endR, endC)) {
                        continue;
                    }
                    if (board[i][j] == s &&
                        board[i + dr[d]][j + dc[d]] == s &&
                        board[endR][endC] == s) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
        // Draw: all 9 cells are full and nobody won
        return n_moves == 9 && !is_win(player);
    }

    std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                if (board[i][j] == EMPTY) {
                    moves.push_back(bgf::Move<char>(i, j, symbol));
                }
            }
        }
        return moves;
    }

    // ===================== PyramidConsoleUI =====================

    PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::shared_ptr<bgf::Player<char>> PyramidConsoleUI::create_player(std::string label, char symbol) {
        std::string name = prompt_player_name(label);
        int choice = 0;

        std::cout << "Choose " << label << " type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n> ";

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

    std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

        players[0] = create_player("Player 1 (X)", 'X');   // X moves first
        players[1] = create_player("Player 2 (O)", 'O');

        return players;
    }

    std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int x, y;

        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column: ";

        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;     // prints "Invalid move"
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }

    // ============================ play_game ============================
    void play_game() {
        auto ui = std::make_shared<PyramidConsoleUI>();
        auto board = std::make_shared<PyramidBoard>();
        auto players = ui->setup_players();

        ui->display_message("Playable cells: top = (0,2), middle = (1,1) (1,2) (1,3), base = (2,0) to (2,4)");

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    }

} 

// ============================ main ============================
int main() {
    pyr::play_game();
    return 0;
}