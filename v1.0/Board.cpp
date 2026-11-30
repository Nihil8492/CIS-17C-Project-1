#include "Board.h"
#include <algorithm>

using namespace std;

Board::Board(){
    clear();
}

void Board::clear(){
    fill(cells,cells+ROWS*COLS,EMPTY);
}

bool Board::validColumn(int column) const{
    return column>=0&&column<COLS;
}

bool Board::inBounds(int row,int column) const{
    return row>=0&&row<ROWS&&validColumn(column);
}

int Board::getCell(int row,int column) const{
    if(!inBounds(row,column)){
        return EMPTY;
    }
    return cells[row*COLS+column];
}

bool Board::canPlay(int column) const{
    return validColumn(column)&&getCell(0,column)==EMPTY;
}

bool Board::dropPiece(int column,int player,int& row){
    if(!canPlay(column)||(player!=1&&player!=2)){
        return false;
    }
    for(int candidate=ROWS-1;candidate>=0;candidate--){
        if(getCell(candidate,column)==EMPTY){
            cells[candidate*COLS+column]=player;
            row=candidate;
            return true;
        }
    }
    return false;
}

int Board::countRay(int row,int column,int player,int rowStep,int colStep) const{
    int count=0;
    row+=rowStep;
    column+=colStep;
    while(inBounds(row,column)&&getCell(row,column)==player){
        count++;
        row+=rowStep;
        column+=colStep;
    }
    return count;
}

bool Board::hasWon(int row,int column,int player) const{
    if(!inBounds(row,column)||player==EMPTY||getCell(row,column)!=player){
        return false;
    }
    const int directions[4][2]={{0,1},{1,0},{1,1},{1,-1}};
    for(int axis=0;axis<4;axis++){
        int dr=directions[axis][0];
        int dc=directions[axis][1];
        int length=1+countRay(row,column,player,dr,dc)
                       +countRay(row,column,player,-dr,-dc);
        if(length>=4){
            return true;
        }
    }
    return false;
}

bool Board::isFull() const{
    for(int column=0;column<COLS;column++){
        if(canPlay(column)){
            return false;
        }
    }
    return true;
}

set<int> Board::legalColumns() const{
    set<int> columns;
    for(int column=0;column<COLS;column++){
        if(canPlay(column)){
            columns.insert(column);
        }
    }
    return columns;
}

bool Board::removeTopPiece(int row,int column,int player){
    if(!inBounds(row,column)||(player!=1&&player!=2)){
        return false;
    }
    for(int candidate=0;candidate<ROWS;candidate++){
        if(getCell(candidate,column)!=EMPTY){
            if(candidate!=row||getCell(row,column)!=player){
                return false;
            }
            cells[row*COLS+column]=EMPTY;
            return true;
        }
    }
    return false;
}

int Board::countDiscs(int player) const{
    if(player!=1&&player!=2){
        return 0;
    }
    int total=0;
    for(int row=0;row<ROWS;row++){
        for(int column=0;column<COLS;column++){
            if(getCell(row,column)==player){
                total++;
            }
        }
    }
    return total;
}

bool Board::samePosition(const Board& other) const{
    for(int row=0;row<ROWS;row++){
        for(int column=0;column<COLS;column++){
            if(getCell(row,column)!=other.getCell(row,column)){
                return false;
            }
        }
    }
    return true;
}

int Board::columnSpace(int column) const{
    if(!validColumn(column)){
        return 0;
    }
    int space=0;
    for(int row=0;row<ROWS;row++){
        if(getCell(row,column)!=EMPTY){
            break;
        }
        space++;
    }
    return space;
}
