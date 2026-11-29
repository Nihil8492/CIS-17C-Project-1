#include "ConsoleUI.h"
#include <iostream>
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
    }
}

bool ConsoleUI::playMatch(){
    while(game.getStatus()==GameStatus::Ongoing){
        showBoard(game.getBoard());
        cout<<game.getPlayerName(game.getCurrentPlayer())<<" to move.\n";
        string line;
        if(!readLine("Column (1-7), or q to quit: ",line)||trim(line)=="q"){
            return false;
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

bool ConsoleUI::anotherMatch() const{
    string answer;
    while(readLine("New match? (y/n): ",answer)){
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

bool ConsoleUI::runRound(){
    if(!readPlayers()||!playMatch()){
        return false;
    }
    return anotherMatch();
}
