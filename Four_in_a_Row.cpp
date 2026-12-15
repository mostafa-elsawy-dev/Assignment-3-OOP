#include <iostream>
#include <limits>
using namespace std;

const int ROWS = 6;
const int COLS = 7;

char board[ROWS][COLS];

void initializeBoard() {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            board[row][col] = ' ';
        }
    }
}

void displayBoard() {
    cout << "\n";
    cout << "    1   2   3   4   5   6   7\n";
    cout << "  +---+---+---+---+---+---+---+\n";

    for (int row = 0; row < ROWS; row++) {
        cout << "  |";
        for (int col = 0; col < COLS; col++) {
            cout << " " << board[row][col] << " |";
        }
        cout << "\n  +---+---+---+---+---+---+---+\n";
    }
    cout << "\n";
}

// Checks whether the last move created four identical marks
// horizontally, vertically, or diagonally.
bool checkDirection(int row, int col, int rowStep, int colStep,
                    char mark) {
    int count = 1;

    // Count matching marks in the positive direction.
    int r = row + rowStep;
    int c = col + colStep;

    while (r >= 0 && r < ROWS && c >= 0 && c < COLS &&
           board[r][c] == mark) {
        count++;
        r += rowStep;
        c += colStep;
    }

    // Count matching marks in the negative direction.
    r = row - rowStep;
    c = col - colStep;

    while (r >= 0 && r < ROWS && c >= 0 && c < COLS &&
           board[r][c] == mark) {
        count++;
        r -= rowStep;
        c -= colStep;
    }

    return count >= 4;
}

bool checkWin(int row, int col, char mark) {
    // Horizontal, vertical, and both diagonal directions.
    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < 4; i++) {
        if (checkDirection(row, col,
                           directions[i][0],
                           directions[i][1],
                           mark)) {
            return true;
        }
    }

    return false;
}

int main() {
    initializeBoard();

    cout << "========== FOUR-IN-A-ROW ==========\n";
    cout << "Player 1: X\n";
    cout << "Player 2: O\n";
    cout << "Choose a column from 1 to 7.\n";
    cout << "Your mark will be placed in the lowest available cell.\n";

    char currentPlayer = 'X';
    int moves = 0;

    while (moves < ROWS * COLS) {
        displayBoard();

        cout << "Player " << (currentPlayer == 'X' ? 1 : 2)
             << " (" << currentPlayer << "), choose a column (1-7): ";

        int column;
        if (!(cin >> column)) {
            cout << "Invalid input. Please enter a number from 1 to 7.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (column < 1 || column > COLS) {
            cout << "Invalid column. Choose a number from 1 to 7.\n";
            continue;
        }

        column--; // Convert to zero-based indexing.

        // Find the lowest available row in the selected column.
        int row = ROWS - 1;
        while (row >= 0 && board[row][column] != ' ') {
            row--;
        }

        if (row < 0) {
            cout << "That column is full. Choose another column.\n";
            continue;
        }

        // Place the player's mark.
        board[row][column] = currentPlayer;
        moves++;

        // Check whether this move wins the game.
        if (checkWin(row, column, currentPlayer)) {
            displayBoard();
            cout << "========== GAME OVER ==========\n";
            cout << "Player " << (currentPlayer == 'X' ? 1 : 2)
                 << " (" << currentPlayer << ") wins!\n";
            return 0;
        }

        // Switch to the other player.
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    displayBoard();
    cout << "========== GAME OVER ==========\n";
    cout << "The board is full. It's a draw!\n";

    return 0;
}
