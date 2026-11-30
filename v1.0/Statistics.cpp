#include "Statistics.h"
#include <algorithm>

using namespace std;

void Statistics::registerPlayer(const string& name){
    records.emplace(name,PlayerStats());
}

void Statistics::recordWin(const string& winner,const string& loser){
    records[winner].wins++;
    records[loser].losses++;
}

void Statistics::recordDraw(const string& first,const string& second){
    records[first].draws++;
    records[second].draws++;
}

bool Statistics::getPlayerStats(const string& name,PlayerStats& result) const{
    map<string,PlayerStats>::const_iterator found=records.find(name);
    if(found==records.end()){
        return false;
    }
    result=found->second;
    return true;
}

string Statistics::getLeader() const{
    // Equal win totals retain the first name in map order.
    map<string,PlayerStats>::const_iterator leader=max_element(
        records.begin(),records.end(),
        [](const pair<const string,PlayerStats>& first,
           const pair<const string,PlayerStats>& second){
            return first.second.wins<second.second.wins;
        });
    if(leader==records.end()){
        return "";
    }
    return leader->first;
}

const map<string,PlayerStats>& Statistics::getAllStats() const{
    return records;
}
