#include "Game.h"
#include <stdexcept>
#include <queue>

using namespace std;

Game::Game():currentPlayer(1),winner(0),status(GameStatus::NotStarted){
}

bool Game::startMatch(const string& playerA,const string& playerB){
    if(status==GameStatus::Ongoing){
        return false;
    }
    if(playerA.find_first_not_of(" \t\r\n")==string::npos ||
        playerB.find_first_not_of(" \t\r\n")==string::npos||playerA==playerB){
        return false;
    }
    names[0]=playerA;
    names[1]=playerB;
    board.clear();
    history.clear();
    while(!undoLog.empty()){
        undoLog.pop();
    }
    statistics.registerPlayer(playerA);
    statistics.registerPlayer(playerB);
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
    Move move={row,column,currentPlayer};
    history.push_back(move);
    undoLog.push(move);
    if(board.hasWon(row,column,currentPlayer)){
        winner=currentPlayer;
        status=GameStatus::Won;
        statistics.recordWin(names[winner-1],names[2-winner]);
    } else if(board.isFull()){
        status=GameStatus::Drawn;
        statistics.recordDraw(names[0],names[1]);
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

UndoResult Game::undoMove(){
    if(status!=GameStatus::Ongoing){
        return UndoResult::GameFinished;
    }
    if(undoLog.empty()&&history.empty()){
        return UndoResult::NoMoves;
    }
    if(undoLog.empty()||history.empty()||undoLog.size()!=history.size()){
        return UndoResult::InconsistentHistory;
    }
    const Move move=undoLog.top();
    const Move last=history.back();
    if(move.row!=last.row||move.column!=last.column||move.player!=last.player){
        return UndoResult::InconsistentHistory;
    }
    if(!board.removeTopPiece(move.row,move.column,move.player)){
        return UndoResult::InconsistentHistory;
    }
    undoLog.pop();
    history.pop_back();
    currentPlayer=move.player;
    return UndoResult::Undone;
}

const list<Move>& Game::getHistory() const{
    return history;
}

list<Board> Game::replaySnapshots() const{
    if(!historyConsistent()){
        throw logic_error("Live board and move history disagree");
    }
    queue<Move> pending;
    for(list<Move>::const_iterator it=history.begin();it!=history.end();++it){
        pending.push(*it);
    }
    Board snapshot;
    list<Board> snapshots;
    snapshots.push_back(snapshot);
    while(!pending.empty()){
        Move move=pending.front();
        pending.pop();
        int row=0;
        if(!snapshot.dropPiece(move.column,move.player,row)||row!=move.row){
            throw logic_error("Move history cannot be replayed");
        }
        snapshots.push_back(snapshot);
    }
    return snapshots;
}

const Statistics& Game::getStatistics() const{
    return statistics;
}

bool Game::abandonMatch(){
    if(status!=GameStatus::Ongoing){
        return false;
    }
    // An explicitly abandoned match is not credited to either player.
    status=GameStatus::Abandoned;
    return true;
}

bool Game::historyConsistent() const{
    if(history.size()!=undoLog.size()){
        return false;
    }
    stack<Move> reverseLog=undoLog;
    for(list<Move>::const_reverse_iterator it=history.rbegin();it!=history.rend();++it){
        const Move& move=reverseLog.top();
        if(move.row!=it->row||move.column!=it->column||move.player!=it->player){
            return false;
        }
        reverseLog.pop();
    }
    Board rebuilt;
    int expectedPlayer=1;
    GameStatus expectedStatus=GameStatus::Ongoing;
    int expectedWinner=0;
    for(list<Move>::const_iterator it=history.begin();it!=history.end();++it){
        if(expectedStatus!=GameStatus::Ongoing||it->player!=expectedPlayer){
            return false;
        }
        int row=0;
        if(!rebuilt.dropPiece(it->column,it->player,row)||row!=it->row){
            return false;
        }
        if(rebuilt.hasWon(row,it->column,it->player)){
            expectedStatus=GameStatus::Won;
            expectedWinner=it->player;
        } else if(rebuilt.isFull()){
            expectedStatus=GameStatus::Drawn;
        } else{
            expectedPlayer=3-expectedPlayer;
        }
    }
    if(status==GameStatus::NotStarted||status==GameStatus::Abandoned){
        if(expectedStatus!=GameStatus::Ongoing){
            return false;
        }
        expectedStatus=status;
    }
    return rebuilt.samePosition(board)&&expectedStatus==status &&
           expectedWinner==winner&&expectedPlayer==currentPlayer;
}
