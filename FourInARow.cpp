#include "FourInARow.h"
#include <iostream>
#include <limits>

// Player implementation
Player::Player(const std::string& n, char m) : name(n), mark(m) {}
std::string Player::getName() const { return name; }
char Player::getMark() const { return mark; }

// FourInARowBoard implementation
FourInARowBoard::FourInARowBoard() {
    for (auto& row : cells)
        for (char& cell : row) cell = ' ';
}

bool FourInARowBoard::isColumnValid(int c) const { return c >= 0 && c < COLS; }
bool FourInARowBoard::isColumnFull(int c) const { return cells[0][c] != ' '; }

int FourInARowBoard::dropMark(int c, char m) {
    for (int r = ROWS - 1; r >= 0; --r) {
        if (cells[r][c] == ' ') {
            cells[r][c] = m;
            return r;
        }
    }
    return -1;
}

void FourInARowBoard::display() const {
    std::cout << "\n  1   2   3   4   5   6   7\n+---+---+---+---+---+---+---+\n";
    for (int r = 0; r < ROWS; ++r) {
        std::cout << "|";
        for (int c = 0; c < COLS; ++c)
            std::cout << " " << (cells[r][c] == ' ' ? '.' : cells[r][c]) << " |";
        std::cout << "\n+---+---+---+---+---+---+---+\n";
    }
}

bool FourInARowBoard::checkDirection(int r, int c, int dr, int dc, char m) const {
    int count = 1;
    int rr = r + dr, cc = c + dc;
    while (rr >= 0 && rr < ROWS && cc >= 0 && cc < COLS && cells[rr][cc] == m) {
        ++count; rr += dr; cc += dc;
    }
    rr = r - dr; cc = c - dc;
    while (rr >= 0 && rr < ROWS && cc >= 0 && cc < COLS && cells[rr][cc] == m) {
        ++count; rr -= dr; cc -= dc;
    }
    return count >= 4;
}

bool FourInARowBoard::checkWin(int r, int c, char m) const {
    const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    for (const auto& d : dirs)
        if (checkDirection(r, c, d[0], d[1], m)) return true;
    return false;
}

bool FourInARowBoard::isFull() const {
    for (const auto& row : cells)
        for (char cell : row)
            if (cell == ' ') return false;
    return true;
}

// FourInARowGame implementation
FourInARowGame::FourInARowGame()
    : boardView(board), player1("Player 1", 'X'), player2("Player 2", 'O') {}

void FourInARowGame::play() {
    int moves = 0;
    std::cout << "\nFOUR-IN-A-ROW\nPlayer 1 = X, Player 2 = O\n";
    while (moves < 42) {
        boardView.display();
        Player& p = (moves % 2 == 0) ? player1 : player2;
        int col;
        std::cout << p.getName() << " (" << p.getMark() << "), choose column (1-7): ";
        if (!(std::cin >> col)) {
            std::cout << "Invalid input.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        --col;
        if (!board.isColumnValid(col)) {
            std::cout << "Invalid column. Choose 1-7.\n";
            continue;
        }
        if (board.isColumnFull(col)) {
            std::cout << "Column is full. Choose another.\n";
            continue;
        }
        int row = board.dropMark(col, p.getMark());
        ++moves;
        if (board.checkWin(row, col, p.getMark())) {
            boardView.display();
            std::cout << p.getName() << " (" << p.getMark() << ") wins!\n";
            return;
        }
        if (boardView.isFull()) break;
    }
    boardView.display();
    std::cout << "Draw! The board is full.\n";
}

// Program entry point
int main() {
    FourInARowGame game;
    game.play();
    return 0;
}
