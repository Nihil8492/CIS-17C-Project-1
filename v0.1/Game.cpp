#include "Game.h"
#include <stdexcept>

using namespace std;

Game::Game():currentPlayer(1),winner(0),status(GameStatus::NotStarted){
}

bool Game::startMatch(const string& playerA,const string& playerB){
    if(playerA.empty()||playerB.empty()||playerA==playerB){
        return false;
    }
    names[0]=playerA;
    names[1]=playerB;
    board.clear();
    currentPlayer=1;
    winner=0;
    status=GameStatus::Ongoing;
    return true;
}

MoveResult Game::playMove(int column){
    if(status!=GameStatus::Ongoing){
        return MoveResult::GameFinished;
    }
    if(!board.validColumn(column)){
        return MoveResult::InvalidColumn;
    }
    if(!board.canPlay(column)){
        return MoveResult::ColumnFull;
    }
    int row=0;
    if(!board.dropPiece(column,currentPlayer,row)){
        return MoveResult::ColumnFull;
    }
    if(board.hasWon(row,column,currentPlayer)){
        winner=currentPlayer;
        status=GameStatus::Won;
    } else if(board.isFull()){
        status=GameStatus::Drawn;
    } else{
        currentPlayer=3-currentPlayer;
    }
    return MoveResult::Played;
}

GameStatus Game::getStatus() const{
    return status;
}

int Game::getCurrentPlayer() const{
    return currentPlayer;
}

int Game::getWinner() const{
    return winner;
}

const string& Game::getPlayerName(int player) const{
    if(player!=1&&player!=2){
        throw out_of_range("Invalid player identifier");
    }
    return names[player-1];
}

const Board& Game::getBoard() const{
    return board;
}
