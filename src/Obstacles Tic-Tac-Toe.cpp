#include "Obstacles Tic-Tac-Toe.h"

namespace obs {

    const char EMPTY = '.';        
    const char OBSTACLE = '#';     
    const int  SIZE = 6;          
    const int  WIN_LENGTH = 4;     

    // ======================= ObstaclesBoard =======================

    ObstaclesBoard::ObstaclesBoard()
        : bgf::Board<char>(SIZE, SIZE, EMPTY), rng(std::random_device{}()) {}

    int ObstaclesBoard::count_empty() const {
        int count = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                if (board[i][j] == EMPTY) {
                    count++;
                }
            }
        }
        return count;
    }

    void ObstaclesBoard::add_obstacles(int count) {
        for (int k = 0; k < count; k++) {
            // collect the empty cells
            std::vector<std::pair<int, int>> empty_cells;
            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < columns; j++) {
                    if (board[i][j] == EMPTY) {
                        empty_cells.push_back({ i, j });
                    }
                }
            }

            // no empty cell is left
            if (empty_cells.empty()) {
                return;
            }

            // pick one randomly and block it
            std::uniform_int_distribution<int> dist(0, static_cast<int>(empty_cells.size()) - 1);
            std::pair<int, int> cell = empty_cells[dist(rng)];
            board[cell.first][cell.second] = OBSTACLE;
        }
    }

    bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();

        // outside the board
        if (!in_bounds(x, y)) {
            return false;
        }

        // taken cell or obstacle
        if (board[x][y] != EMPTY) {
            return false;
        }

        board[x][y] = move.get_symbol();
        n_moves++;

        // a round is finished after the second player's move
        if (n_moves % 2 == 0) {
            add_obstacles(2);
        }
        return true;
    }

    bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
        char s = player.get_symbol();

        // directions: right, down, diagonal down-right, diagonal down-left
        const int dr[4] = { 0, 1, 1, 1 };
        const int dc[4] = { 1, 0, 1, -1 };

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                for (int d = 0; d < 4; d++) {
                    int endR = i + (WIN_LENGTH - 1) * dr[d];
                    int endC = j + (WIN_LENGTH - 1) * dc[d];
                    if (!in_bounds(endR, endC)) {
                        continue;
                    }

                    bool all_same = true;
                    for (int k = 0; k < WIN_LENGTH; k++) {
                        if (board[i + k * dr[d]][j + k * dc[d]] != s) {
                            all_same = false;
                            break;
                        }
                    }
                    if (all_same) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
        // Draw: the board is filled (marks + obstacles) and nobody won
        return count_empty() == 0 && !is_win(player);
    }

    std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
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

    // ===================== ObstaclesConsoleUI =====================

    ObstaclesConsoleUI::ObstaclesConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::shared_ptr<bgf::Player<char>> ObstaclesConsoleUI::create_player(std::string label, char symbol) {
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

    std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

        players[0] = create_player("Player 1 (X)", 'X');   
        players[1] = create_player("Player 2 (O)", 'O');

        return players;
    }

    std::optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int x, y;

        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (0-5): ";

        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;     // prints "Invalid move"
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }

    // ============================ play_game ============================
    void play_game() {
        auto ui = std::make_shared<ObstaclesConsoleUI>();
        auto board = std::make_shared<ObstaclesBoard>();
        auto players = ui->setup_players();

        ui->display_message("'#' = obstacle. Two new obstacles appear after every round.");

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    }

} 

// ============================ main ============================
int main() {
    obs::play_game();
    return 0;
}