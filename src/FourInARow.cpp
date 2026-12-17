#include "FourInARow.h"

namespace fiar {

    const char EMPTY = '.';

    FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, EMPTY) {}

    bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
        int col = move.get_y();
        if (col < 0 || col >= columns) return false;

        for (int r = rows - 1; r >= 0; --r) {
            if (board[r][col] == EMPTY) {
                board[r][col] = move.get_symbol();
                n_moves++;
                return true;
            }
        }
        return false;   // column is full
    }

    bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
        char s = player.get_symbol();
        const int dr[4] = { 0, 1, 1, 1 };
        const int dc[4] = { 1, 0, 1, -1 };

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < columns; c++) {
                for (int d = 0; d < 4; d++) {
                    int count = 0;
                    while (count < 4 && in_bounds(r + count * dr[d], c + count * dc[d]) &&
                           board[r + count * dr[d]][c + count * dc[d]] == s) {
                        count++;
                    }
                    if (count == 4) return true;
                }
            }
        }
        return false;
    }

    bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
        return n_moves == rows * columns && !is_win(player);
    }

    std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int c = 0; c < columns; c++) {
            if (board[0][c] == EMPTY) moves.emplace_back(0, c, symbol);
        }
        return moves;
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
        auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
            std::string name = prompt_player_name(label);
            // no Smart AI here, so choice 3 plays as Random Computer
            if (prompt_player_type(label) == bgf::PlayerType::HUMAN) {
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            }
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        };
        auto first = create("Player 1 (X)", 'X');
        auto second = create("Player 2 (O)", 'O');
        return { first, second };
    }

    std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int col;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), choose column (0-6): ";
        if (!(std::cin >> col)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(0, col, player.get_symbol());
    }

    void play_game() {
        auto ui = std::make_shared<FourInARowConsoleUI>();
        auto board = std::make_shared<FourInARowBoard>();
        auto players = ui->setup_players();

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    }

} // namespace fiar
