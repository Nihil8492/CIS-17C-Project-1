#include "ConsoleUI.h"
#include <iostream>

using namespace std;

void runSession(ConsoleUI& app);

int main(){
    ConsoleUI app;
    runSession(app);
    return 0;
}

void runSession(ConsoleUI& app){
    cout<<"Classic Connect Four\nX: Player 1; O: Player 2\nh: history, u: undo, r: replay, l: legal columns, s: statistics\n";
    // Each round owns its input and match progression through ConsoleUI.
    bool keepPlaying=true;
    while(keepPlaying){
        keepPlaying=app.runRound();
    }
    cout<<"Goodbye.\n";
}
