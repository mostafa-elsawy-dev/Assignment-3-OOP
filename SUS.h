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
    int score;
public:
    Player(const std::string& name, char mark);
    std::string getName() const;
    char getMark() const;
    int getScore() const;
    void addPoints(int points);
};

class SUSBoard : public Board {
    char cells[3][3];
public:
    SUSBoard();
    bool isValidCell(int row, int col) const;
    void placeMark(int row, int col, char mark);
    int countSequences() const;
    void display() const override;
    bool isFull() const override;
};

class SUSGame {
    SUSBoard board;
    Board& boardView;
    Player player1;
    Player player2;
public:
    explicit SUSGame(char firstMark);
    void play();
};
