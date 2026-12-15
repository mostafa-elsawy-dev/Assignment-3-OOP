#include <iostream>
#include <limits>
using namespace std;

const int SIZE = 3;

char board[SIZE][SIZE];

void initializeBoard() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            board[row][col] = ' ';
        }
    }
}

void displayBoard() {
    cout << "\n";
    for (int row = 0; row < SIZE; row++) {
        cout << " ";
        for (int col = 0; col < SIZE; col++) {
            cout << (board[row][col] == ' ' ? char('1' + row * SIZE + col)
                                            : board[row][col]);
            if (col < SIZE - 1) cout << " | ";
        }
        cout << "\n";
        if (row < SIZE - 1) cout << "---+---+---\n";
    }
    cout << "\n";
}

// Counts every S-U-S sequence currently present on the board.
// A sequence may be horizontal, vertical, or diagonal.
int countSUSSequences() {
    int count = 0;

    // Horizontal
    for (int row = 0; row < SIZE; row++) {
        if (board[row][0] == 'S' &&
            board[row][1] == 'U' &&
            board[row][2] == 'S') {
            count++;
        }
    }

    // Vertical
    for (int col = 0; col < SIZE; col++) {
        if (board[0][col] == 'S' &&
            board[1][col] == 'U' &&
            board[2][col] == 'S') {
            count++;
        }
    }

    // Main diagonal
    if (board[0][0] == 'S' &&
        board[1][1] == 'U' &&
        board[2][2] == 'S') {
        count++;
    }

    // Other diagonal
    if (board[0][2] == 'S' &&
        board[1][1] == 'U' &&
        board[2][0] == 'S') {
        count++;
    }

    return count;
}

int main() {
    initializeBoard();

    char player1Letter;
    char player2Letter;
    int player1Score = 0;
    int player2Score = 0;

    cout << "========== SUS GAME ==========\n";
    cout << "Player 1, choose your letter (S or U): ";
    cin >> player1Letter;

    while (player1Letter != 'S' && player1Letter != 'U') {
        cout << "Invalid choice. Enter S or U: ";
        cin >> player1Letter;
    }

    player2Letter = (player1Letter == 'S') ? 'U' : 'S';

    cout << "\nPlayer 1 uses: " << player1Letter << '\n';
    cout << "Player 2 uses: " << player2Letter << '\n';
    cout << "\nChoose a cell by entering its number (1-9).\n";
    cout << "The board is displayed before each turn.\n";

    int previousSequenceCount = 0;

    // The board has 9 cells, so there are exactly 9 successful moves.
    for (int turn = 1; turn <= 9; ) {
        displayBoard();

        int currentPlayer;
        char currentLetter;

        if (turn % 2 == 1) {
            currentPlayer = 1;
            currentLetter = player1Letter;
        } else {
            currentPlayer = 2;
            currentLetter = player2Letter;
        }

        cout << "Player " << currentPlayer << " (" << currentLetter
             << "), enter an empty cell number (1-9): ";

        int cell;
        if (!(cin >> cell)) {
            cout << "Invalid input. Please enter a number from 1 to 9.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (cell < 1 || cell > 9) {
            cout << "Invalid cell. Choose a number from 1 to 9.\n";
            continue;
        }

        int row = (cell - 1) / SIZE;
        int col = (cell - 1) % SIZE;

        if (board[row][col] != ' ') {
            cout << "That cell is already occupied. Try again.\n";
            continue;
        }

        board[row][col] = currentLetter;

        // Any SUS sequence created by this move is credited to the player
        // who made the move that completed that sequence.
        int currentSequenceCount = countSUSSequences();
        int newlyCreated = currentSequenceCount - previousSequenceCount;

        if (newlyCreated > 0) {
            if (currentPlayer == 1) {
                player1Score += newlyCreated;
            } else {
                player2Score += newlyCreated;
            }

            cout << "Player " << currentPlayer << " created "
                 << newlyCreated << " new SUS sequence(s)!\n";
        }

        previousSequenceCount = currentSequenceCount;
        turn++;
    }

    displayBoard();

    cout << "========== GAME OVER ==========\n";
    cout << "Player 1 (" << player1Letter << ") score: "
         << player1Score << '\n';
    cout << "Player 2 (" << player2Letter << ") score: "
         << player2Score << '\n';

    if (player1Score > player2Score) {
        cout << "Player 1 wins!\n";
    } else if (player2Score > player1Score) {
        cout << "Player 2 wins!\n";
    } else {
        cout << "The game is a draw!\n";
    }

    return 0;
}
