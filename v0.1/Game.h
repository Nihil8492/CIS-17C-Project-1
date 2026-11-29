#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include <string>

using namespace std;

enum class GameStatus{NotStarted,Ongoing,Won,Drawn};
enum class MoveResult{Played,InvalidColumn,ColumnFull,GameFinished};

class Game{
public:
    Game();
    bool startMatch(const string& playerA,const string& playerB);
    MoveResult playMove(int column);
    GameStatus getStatus() const;
    int getCurrentPlayer() const;
    int getWinner() const;
    const string& getPlayerName(int player) const;
    const Board& getBoard() const;
private:
    Board board;
    string names[2];
    int currentPlayer;
    int winner;
    GameStatus status;
};

#endif
