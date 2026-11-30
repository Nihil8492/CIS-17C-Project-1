#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "Game.h"
#include <string>

using namespace std;

class ConsoleUI{
public:
    bool runRound();
    void showHelp() const;
private:
    Game game;
    bool readPlayers();
    bool readLine(const string& prompt,string& line) const;
    string trim(const string& line) const;
    bool parseColumn(const string& line,int& column) const;
    void showBoard(const Board& board) const;
    void showOutcome() const;
    void showMoveResult(MoveResult result) const;
    bool playMatch();
    bool anotherMatch();
    bool handleFeature(const string& command);
    void showHistory() const;
    void showStatistics() const;
    void showReplay(bool stepByStep) const;
    bool nextReplayFrame() const;
    void showMatchSummary() const;
    void findPlayer() const;
    void showPlayerRecord(const string& name,const PlayerStats& record) const;
    bool confirmAbandon() const;
    void showLegalColumns() const;
    void showUndoResult(UndoResult result) const;
};

#endif
