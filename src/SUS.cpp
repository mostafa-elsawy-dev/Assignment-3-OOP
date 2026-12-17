#include "SUS.h"

namespace sus {

    const char EMPTY = '.';

    static char other(char symbol) { return symbol == 'S' ? 'U' : 'S'; }

    SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, EMPTY) {}

    int SUSBoard::count_sequences() const {
        auto is_sus = [](char a, char b, char c) { return a == 'S' && b == 'U' && c == 'S'; };
        int n = 0;
        for (int i = 0; i < 3; ++i) {
            n += is_sus(board[i][0], board[i][1], board[i][2]);
            n += is_sus(board[0][i], board[1][i], board[2][i]);
        }
        n += is_sus(board[0][0], board[1][1], board[2][2]);
        n += is_sus(board[0][2], board[1][1], board[2][0]);
        return n;
    }

    bool SUSBoard::update_board(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char s = move.get_symbol();
        if (!in_bounds(x, y) || board[x][y] != EMPTY) return false;

        int before = count_sequences();
        board[x][y] = s;
        n_moves++;

        // new sequences go to the player who made this move
        (s == 'S' ? s_score : u_score) += count_sequences() - before;
        return true;
    }

    int SUSBoard::get_score(char symbol) const { return symbol == 'S' ? s_score : u_score; }

    bool SUSBoard::is_win(const bgf::Player<char>& player) const {
        char s = player.get_symbol();
        return n_moves == 9 && get_score(s) > get_score(other(s));
    }

    bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
        char s = player.get_symbol();
        return n_moves == 9 && get_score(s) < get_score(other(s));
    }

    bool SUSBoard::is_draw(const bgf::Player<char>&) const {
        return n_moves == 9 && s_score == u_score;
    }

    std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == EMPTY) moves.emplace_back(i, j, symbol);
            }
        }
        return moves;
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
        auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
            std::string name = prompt_player_name(label);
            // no Smart AI here, so choice 3 plays as Random Computer
            if (prompt_player_type(label) == bgf::PlayerType::HUMAN) {
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            }
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        };

        char mark = ' ';
        std::cout << "Player 1, choose S or U: ";
        while (std::cin >> mark && mark != 'S' && mark != 'U') {
            std::cout << "Please enter S or U: ";
        }
        if (mark != 'U') mark = 'S';

        auto first = create("Player 1", mark);
        auto second = create("Player 2", other(mark));
        return { first, second };
    }

    std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int x, y;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-2): ";
        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(x, y, player.get_symbol());
    }

    void play_game() {
        auto ui = std::make_shared<SUSConsoleUI>();
        auto board = std::make_shared<SUSBoard>();
        auto players = ui->setup_players();

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();

        ui->display_message("Final scores: S = " + std::to_string(board->get_score('S')) +
                            ", U = " + std::to_string(board->get_score('U')));
    }

} // namespace sus
