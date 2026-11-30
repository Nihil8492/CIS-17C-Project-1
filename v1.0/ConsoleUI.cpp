#include "ConsoleUI.h"
#include <iostream>
#include <algorithm>
#include <sstream>

using namespace std;

bool ConsoleUI::readLine(const string& prompt,string& line) const{
    cout<<prompt;
    return static_cast<bool>(getline(cin,line));
}

string ConsoleUI::trim(const string& line) const{
    size_t first=line.find_first_not_of(" \t\r\n");
    if(first==string::npos){
        return "";
    }
    size_t last=line.find_last_not_of(" \t\r\n");
    return line.substr(first,last-first+1);
}

bool ConsoleUI::readPlayers(){
    string first;
    string second;
    while(true){
        if(!readLine("Player 1 name: ",first)||!readLine("Player 2 name: ",second)){
            return false;
        }
        if(game.startMatch(trim(first),trim(second))){
            return true;
        }
        cout<<"Enter two distinct, nonempty names.\n";
    }
}

bool ConsoleUI::parseColumn(const string& line,int& column) const{
    istringstream input(line);
    int number;
    char extra;
    if(!(input>>number)||(input>>extra)){
        return false;
    }
    if(number<1||number>Board::COLS){
        return false;
    }
    column=number-1;
    return true;
}

void ConsoleUI::showBoard(const Board& board) const{
    cout<<"  1 2 3 4 5 6 7\n";
    for(int row=0;row<Board::ROWS;row++){
        cout<<"| ";
        for(int column=0;column<Board::COLS;column++){
            int cell=board.getCell(row,column);
            char disc='.';
            if(cell==1){
                disc='X';
            } else if(cell==2){
                disc='O';
            }
            cout<<disc<<' ';
        }
        cout<<"|\n";
    }
    cout<<"+---------------+\n";
}

void ConsoleUI::showMoveResult(MoveResult result) const{
    if(result==MoveResult::InvalidColumn){
        cout<<"Invalid column.\n";
    } else if(result==MoveResult::ColumnFull){
        cout<<"Column is full.\n";
    } else if(result==MoveResult::GameFinished){
        cout<<"The match is finished.\n";
    }
}

void ConsoleUI::showOutcome() const{
    if(game.getStatus()==GameStatus::Won){
        cout<<game.getPlayerName(game.getWinner())<<" wins!\n";
    } else if(game.getStatus()==GameStatus::Drawn){
        cout<<"Draw!\n";
    } else if(game.getStatus()==GameStatus::Abandoned){
        cout<<"Match abandoned. No result recorded.\n";
    }
}

bool ConsoleUI::playMatch(){
    while(game.getStatus()==GameStatus::Ongoing){
        showBoard(game.getBoard());
        cout<<game.getPlayerName(game.getCurrentPlayer())<<" to move.\n";
        string line;
        if(!readLine("Column (1-7), ? for commands, q to quit: ",line)||trim(line)=="q"){
            return false;
        }
        if(trim(line)=="a"){
            if(confirmAbandon()){
                game.abandonMatch();
                break;
            }
            continue;
        }
        if(handleFeature(trim(line))){
            continue;
        }
        int column;
        if(!parseColumn(line,column)){
            cout<<"Enter a column from 1 to 7.\n";
            continue;
        }
        showMoveResult(game.playMove(column));
    }
    showBoard(game.getBoard());
    showOutcome();
    return true;
}

bool ConsoleUI::anotherMatch(){
    string answer;
    while(readLine("New match? (y/n; h/r/s for review): ",answer)){
        answer=trim(answer);
        if(answer=="y"||answer=="Y"){
            return true;
        }
        if(answer=="n"||answer=="N"||answer=="q"){
            return false;
        }
        if(handleFeature(answer)){
            continue;
        }
        cout<<"Enter y or n.\n";
    }
    return false;
}

bool ConsoleUI::runRound(){
    if(!readPlayers()||!playMatch()){
        return false;
    }
    return anotherMatch();
}

bool ConsoleUI::handleFeature(const string& command){
    if(command=="h"){
        showHistory();
    } else if(command=="u"){
        showUndoResult(game.undoMove());
    } else if(command=="r"){
        showReplay(false);
    } else if(command=="p"){
        showReplay(true);
    } else if(command=="?"){
        showHelp();
    } else if(command=="m"){
        showMatchSummary();
    } else if(command=="f"){
        findPlayer();
    } else if(command=="l"){
        showLegalColumns();
    } else if(command=="s"){
        showStatistics();
    } else{
        return false;
    }
    return true;
}

void ConsoleUI::showHistory() const{
    const list<Move>& history=game.getHistory();
    cout<<"Move history ("<<history.size()<<"):\n";
    int number=0;
    for_each(history.begin(),history.end(),[this,&number](const Move& move){
        number++;
        cout<<number<<". "<<game.getPlayerName(move.player)
             <<": column "<<move.column+1<<'\n';
    });
}

void ConsoleUI::showLegalColumns() const{
    if(game.getStatus()!=GameStatus::Ongoing){
        cout<<"No legal moves: the match is finished.\n";
        return;
    }
    const Board& board=game.getBoard();
    set<int> columns=board.legalColumns();
    cout<<"Legal columns:";
    for(set<int>::const_iterator it=columns.begin();it!=columns.end();++it){
        cout<<' '<<*it+1;
    }
    cout<<'\n';
    cout<<"Spaces remaining by column:";
    for(set<int>::const_iterator it=columns.begin();it!=columns.end();++it){
        cout<<' '<<*it+1<<'='<<board.columnSpace(*it);
    }
    cout<<'\n';
}

void ConsoleUI::showReplay(bool stepByStep) const{
    list<Board> snapshots=game.replaySnapshots();
    const list<Move>& history=game.getHistory();
    list<Move>::const_iterator move=history.begin();
    int number=0;
    for(list<Board>::const_iterator it=snapshots.begin();it!=snapshots.end();++it){
        cout<<"Replay frame "<<number<<":\n";
        if(number>0){
            cout<<game.getPlayerName(move->player)<<" played column "<<move->column+1<<'\n';
            ++move;
        }
        showBoard(*it);
        number++;
        if(stepByStep&&number<static_cast<int>(snapshots.size())&&!nextReplayFrame()){
            cout<<"Replay stopped. Live match unchanged.\n";
            return;
        }
    }
}

void ConsoleUI::showStatistics() const{
    const Statistics& stats=game.getStatistics();
    const map<string,PlayerStats>& records=stats.getAllStats();
    cout<<"Session statistics:\n";
    for(map<string,PlayerStats>::const_iterator it=records.begin();it!=records.end();++it){
        showPlayerRecord(it->first,it->second);
    }
    string leader=stats.getLeader();
    if(leader.empty()){
        cout<<"No registered players.\n";
    } else{
        cout<<"Leader (wins; alphabetical tie): "<<leader<<'\n';
    }
}

void ConsoleUI::showUndoResult(UndoResult result) const{
    switch(result){
        case UndoResult::Undone:
            cout<<"Last move undone.\n";
            break;
        case UndoResult::NoMoves:
            cout<<"No moves to undo.\n";
            break;
        case UndoResult::GameFinished:
            cout<<"Undo is unavailable after the match ends.\n";
            break;
        case UndoResult::InconsistentHistory:
            cout<<"Undo rejected: history mismatch.\n";
            break;
    }
}

bool ConsoleUI::nextReplayFrame() const{
    string answer;
    while(readLine("Enter for next frame, b to return: ",answer)){
        answer=trim(answer);
        if(answer.empty()){
            return true;
        }
        if(answer=="b"){
            return false;
        }
        cout<<"Press Enter or type b.\n";
    }
    return false;
}

void ConsoleUI::showHelp() const{
    cout<<"Commands during a match:\n";
    cout<<"  1-7  Drop a disc in the indicated column\n";
    cout<<"  h    Show chronological move history\n";
    cout<<"  u    Undo the most recent move (active match only)\n";
    cout<<"  r    Replay all board positions\n";
    cout<<"  p    Replay one board position at a time\n";
    cout<<"  l    Show available columns and remaining spaces\n";
    cout<<"  m    Show the current match summary\n";
    cout<<"  s    Show all player records and the session leader\n";
    cout<<"  f    Find an individual player record\n";
    cout<<"  a    Abandon this match without recording a result\n";
    cout<<"  ?    Show this command guide\n";
    cout<<"  q    Exit the program\n";
    cout<<"After a match, y starts a new one and n exits.\n";
    cout<<"Review commands remain available until a new match starts.\n";
}

void ConsoleUI::showMatchSummary() const{
    const Board& board=game.getBoard();
    cout<<"Match summary:\n";
    for(int player=1;player<=2;player++){
        int used=board.countDiscs(player);
        cout<<game.getPlayerName(player)<<(player==1 ? " (X)" : " (O)");
        cout<<": "<<used<<" placed, "<<21-used<<" remaining.\n";
    }
    cout<<"Recorded moves: "<<game.getHistory().size()<<'\n';
    switch(game.getStatus()){
        case GameStatus::NotStarted:
            cout<<"No match started.\n";
            break;
        case GameStatus::Ongoing:
            cout<<game.getPlayerName(game.getCurrentPlayer())<<" to move.\n";
            break;
        case GameStatus::Won:
        case GameStatus::Drawn:
        case GameStatus::Abandoned:
            showOutcome();
            break;
    }
}

void ConsoleUI::showPlayerRecord(const string& name,const PlayerStats& record) const{
    cout<<name<<": W="<<record.wins<<" L="<<record.losses<<" D="<<record.draws;
    int completed=record.wins+record.losses+record.draws;
    cout<<" ("<<completed<<" completed matches)\n";
}

void ConsoleUI::findPlayer() const{
    string name;
    if(!readLine("Name to find (exact spelling): ",name)){
        return;
    }
    name=trim(name);
    PlayerStats record;
    if(game.getStatistics().getPlayerStats(name,record)){
        showPlayerRecord(name,record);
    } else{
        cout<<"No record found for "<<name<<".\n";
    }
}

bool ConsoleUI::confirmAbandon() const{
    string answer;
    while(readLine("Abandon without recording a win, loss or draw? (y/n): ",answer)){
        answer=trim(answer);
        if(answer=="y"||answer=="Y"){
            return true;
        }
        if(answer=="n"||answer=="N"){
            return false;
        }
        cout<<"Enter y or n.\n";
    }
    return false;
}
