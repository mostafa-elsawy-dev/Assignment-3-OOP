#pragma once
#include <string>

class Board {
public:
    virtual void display() const = 0;
    virtual bool isFull() const = 0;
    virtual ~Board() = default;
};

class Player {
    std::string name;
    char mark;
public:
    Player(const std::string& name, char mark);
    std::string getName() const;
    char getMark() const;
};

class FourInARowBoard : public Board {
    static const int ROWS = 6, COLS = 7;
    char cells[ROWS][COLS];
    bool checkDirection(int row, int col, int dr, int dc, char mark) const;
public:
    FourInARowBoard();
    bool isColumnValid(int col) const;
    bool isColumnFull(int col) const;
    int dropMark(int col, char mark);
    bool checkWin(int row, int col, char mark) const;
    void display() const override;
    bool isFull() const override;
};

class FourInARowGame {
    FourInARowBoard board;
    Board& boardView;
    Player player1;
    Player player2;
public:
    FourInARowGame();
    void play();
};
