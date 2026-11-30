#ifndef STATISTICS_H
#define STATISTICS_H

#include <map>
#include <string>

using namespace std;

struct PlayerStats{
    int wins=0;
    int losses=0;
    int draws=0;
};

class Statistics{
public:
    void registerPlayer(const string& name);
    void recordWin(const string& winner,const string& loser);
    void recordDraw(const string& first,const string& second);
    bool getPlayerStats(const string& name,PlayerStats& result) const;
    string getLeader() const;
    const map<string,PlayerStats>& getAllStats() const;
private:
    map<string,PlayerStats> records;
};

#endif
