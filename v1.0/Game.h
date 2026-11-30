#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Move.h"
#include "Statistics.h"
#include <list>
#include <stack>
#include <string>

using namespace std;

enum class GameStatus{NotStarted,Ongoing,Won,Drawn,Abandoned};
enum class UndoResult{Undone,NoMoves,GameFinished,InconsistentHistory};

enum class MoveResult{Played,InvalidColumn,ColumnFull,GameFinished};

class Game{
public:
    Game();
    bool abandonMatch();
    bool startMatch(const string& playerA,const string& playerB);
    MoveResult playMove(int column);
    bool historyConsistent() const;
    GameStatus getStatus() const;
    int getCurrentPlayer() const;
    int getWinner() const;
    const string& getPlayerName(int player) const;
    const Board& getBoard() const;
    UndoResult undoMove();
    const list<Move>& getHistory() const;
    list<Board> replaySnapshots() const;
    const Statistics& getStatistics() const;
private:
    Board board;
    Statistics statistics;
    list<Move> history;
    stack<Move> undoLog;
    string names[2];
    int currentPlayer;
    int winner;
    GameStatus status;
};

#endif
