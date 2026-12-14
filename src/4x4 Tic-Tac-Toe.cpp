#include "4x4 Tic-Tac-Toe.h"

namespace fbf {

    const char EMPTY = ' ';        
    const int  MAX_MOVES = 100;    // draw rule: 50 moves for each player

    // the 4 allowed directions: up, down, left, right
    const int DR[4] = { -1, 1, 0, 0 };
    const int DC[4] = { 0, 0, -1, 1 };

    // ======================= FourByFourBoard =======================

    FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, EMPTY) {
        // top row:    O X O X
        board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
        // bottom row: X O X O
        board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
    }

    bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
        // a move must say where the token comes from
        if (!move.has_origin()) {
            return false;
        }

        int fx = move.get_from_x().value();
        int fy = move.get_from_y().value();
        int tx = move.get_x();
        int ty = move.get_y();
        char s = move.get_symbol();

        // both cells must be inside the board
        if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) {
            return false;
        }

        // the token must belong to the player
        if (board[fx][fy] != s) {
            return false;
        }

        // the destination must be empty
        if (board[tx][ty] != EMPTY) {
            return false;
        }

        // exactly one step, horizontal or vertical
        int distance = abs(tx - fx) + abs(ty - fy);
        if (distance != 1) {
            return false;
        }

        board[fx][fy] = EMPTY;
        board[tx][ty] = s;
        n_moves++;
        return true;
    }

    bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
        char s = player.get_symbol();

        // directions: right, down, diagonal down-right, diagonal down-left
        const int wr[4] = { 0, 1, 1, 1 };
        const int wc[4] = { 1, 0, 1, -1 };

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                for (int d = 0; d < 4; d++) {
                    int endR = i + 2 * wr[d];
                    int endC = j + 2 * wc[d];
                    if (!in_bounds(endR, endC)) {
                        continue;
                    }
                    if (board[i][j] == s &&
                        board[i + wr[d]][j + wc[d]] == s &&
                        board[endR][endC] == s) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
        // Draw decision: the game is a draw if either
        // 1) the opponent has no legal move (blocked), or
        // 2) the game reached MAX_MOVES moves without a winner.
        char other = (player.get_symbol() == 'X') ? 'O' : 'X';

        if (get_valid_moves(other).empty()) {
            return true;
        }
        return n_moves >= MAX_MOVES && !is_win(player);
    }

    std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (board[i][j] != symbol) {
                    continue;
                }
                for (int d = 0; d < 4; d++) {
                    int nx = i + DR[d];
                    int ny = j + DC[d];
                    if (in_bounds(nx, ny) && board[nx][ny] == EMPTY) {
                        moves.push_back(bgf::Move<char>(nx, ny, symbol, i, j));
                    }
                }
            }
        }
        return moves;
    }

    // ===================== FourByFourConsoleUI =====================

    FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::shared_ptr<bgf::Player<char>> FourByFourConsoleUI::create_player(std::string label, char symbol) {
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

    std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

        players[0] = create_player("Player 1 (X)", 'X');   // X moves first
        players[1] = create_player("Player 2 (O)", 'O');

        return players;
    }

    std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int fx, fy, tx, ty;

        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter: from_row from_col to_row to_col (0-3): ";

        if (!(std::cin >> fx >> fy >> tx >> ty)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;     // prints "Invalid move"
        }

        return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
    }

    // ============================ play_game ============================
    void play_game() {
        auto ui = std::make_shared<FourByFourConsoleUI>();
        auto board = std::make_shared<FourByFourBoard>();
        auto players = ui->setup_players();

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    }

}

// ============================ main ============================
int main() {
    fbf::play_game();
    return 0;
}