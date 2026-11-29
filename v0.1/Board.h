#ifndef BOARD_H
#define BOARD_H

class Board{
public:
    static constexpr int ROWS=6;
    static constexpr int COLS=7;
    static constexpr int EMPTY=0;
    Board();
    void clear();
    bool validColumn(int column) const;
    bool canPlay(int column) const;
    bool dropPiece(int column,int player,int& row);
    int getCell(int row,int column) const;
    bool hasWon(int row,int column,int player) const;
    bool isFull() const;
private:
    int cells[ROWS*COLS];
    bool inBounds(int row,int column) const;
    int countRay(int row,int column,int player,int rowStep,int colStep) const;
};

#endif
