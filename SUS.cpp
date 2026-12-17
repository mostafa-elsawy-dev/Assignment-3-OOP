#include "SUS.h"
#include <iostream>
#include <limits>

// Player implementation
Player::Player(const std::string& n, char m) : name(n), mark(m), score(0) {}
std::string Player::getName() const { return name; }
char Player::getMark() const { return mark; }
int Player::getScore() const { return score; }
void Player::addPoints(int p) { score += p; }

// SUSBoard implementation
SUSBoard::SUSBoard() {
    for (auto& row : cells)
        for (char& cell : row) cell = ' ';
}

bool SUSBoard::isValidCell(int r, int c) const {
    return r >= 0 && r < 3 && c >= 0 && c < 3 && cells[r][c] == ' ';
}

void SUSBoard::placeMark(int r, int c, char m) { cells[r][c] = m; }

void SUSBoard::display() const {
    std::cout << "\n";
    for (int r = 0; r < 3; ++r) {
        std::cout << " ";
        for (int c = 0; c < 3; ++c) {
            std::cout << (cells[r][c] == ' ' ? '.' : cells[r][c]);
            if (c < 2) std::cout << " | ";
        }
        std::cout << "\n";
        if (r < 2) std::cout << "---+---+---\n";
    }
    std::cout << "\n";
}

int SUSBoard::countSequences() const {
    int n = 0;
    for (int i = 0; i < 3; ++i) {
        if (cells[i][0] == 'S' && cells[i][1] == 'U' && cells[i][2] == 'S') ++n;
        if (cells[0][i] == 'S' && cells[1][i] == 'U' && cells[2][i] == 'S') ++n;
    }
    if (cells[0][0] == 'S' && cells[1][1] == 'U' && cells[2][2] == 'S') ++n;
    if (cells[0][2] == 'S' && cells[1][1] == 'U' && cells[2][0] == 'S') ++n;
    return n;
}

bool SUSBoard::isFull() const {
    for (const auto& row : cells)
        for (char cell : row)
            if (cell == ' ') return false;
    return true;
}

// SUSGame implementation
SUSGame::SUSGame(char m)
    : boardView(board), player1("Player 1", m),
      player2("Player 2", m == 'S' ? 'U' : 'S') {}

void SUSGame::play() {
    int previous = 0, turn = 0;
    std::cout << "\nSUS GAME\n" << player1.getName() << " uses " << player1.getMark()
              << ", " << player2.getName() << " uses " << player2.getMark() << "\n";

    while (!boardView.isFull()) {
        boardView.display();
        Player& p = (turn % 2 == 0) ? player1 : player2;
        int r, c;
        std::cout << p.getName() << " (" << p.getMark()
                  << "), enter row and column (1-3): ";
        if (!(std::cin >> r >> c)) {
            std::cout << "Invalid input.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        --r; --c;
        if (!board.isValidCell(r, c)) {
            std::cout << "Invalid move. Try again.\n";
            continue;
        }
        board.placeMark(r, c, p.getMark());
        int now = board.countSequences();
        int earned = now - previous;
        if (earned > 0) {
            p.addPoints(earned);
            std::cout << p.getName() << " created " << earned << " SUS sequence(s).\n";
        }
        previous = now;
        ++turn;
    }

    boardView.display();
    std::cout << "Final scores: Player 1 = " << player1.getScore()
              << ", Player 2 = " << player2.getScore() << "\n";
    if (player1.getScore() > player2.getScore()) std::cout << "Player 1 wins!\n";
    else if (player2.getScore() > player1.getScore()) std::cout << "Player 2 wins!\n";
    else std::cout << "Draw!\n";
}

// Program entry point
int main() {
    char mark;
    std::cout << "Player 1, choose S or U: ";
    std::cin >> mark;
    while (mark != 'S' && mark != 'U') {
        std::cout << "Please enter S or U: ";
        std::cin >> mark;
    }
    SUSGame game(mark);
    game.play();
    return 0;
}
