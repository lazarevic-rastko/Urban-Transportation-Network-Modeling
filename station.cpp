#include "station.h"
#include<exception>
#include<set>
using namespace std;
set<string>& Station::getLineSet(){
    return duplicateLineControlor_;
}

string Station::getStationName()const{
    return stationName_;
}

string Station::getIndicator()const{
    return NOT_IMPORTANT_STATION;
}

int Station::getStationKey()const{
    return stationKey_;
}

vector<pair<string, int>>& Station::getConnectedStations(){
    return connectedStations_;
}

void Station::addNewConnection(string lineName, int station){
    //dodaje konekciiju datom stajalistu, onih koja su mu susedna <linija preko koje se dolazi, sifra te povezane stanice>
    pair<string, int> tmp(lineName, station);
    duplicateLineControlor_.insert(lineName);
    connectedStations_.push_back(tmp);
}

void Station::setStationKey(int key){
    stationKey_ = key;
}

void Station::setStationName(string name){
    stationName_ = name;
}

ofstream& operator<<(ofstream& os, const Station& st){
    os << st.getStationKey() << " " << st.getStationName() <<" [";
    auto limit = --st.duplicateLineControlor_.end();
    for (auto it = st.duplicateLineControlor_.begin();it != st.duplicateLineControlor_.end();it++) { 
        if (it != limit)os << *it << " ";
        else os << *it;
    }
    os << "] ";
    return os;
}

string ImportantStation::getIndicator() const{
    return IMPORTANT_STATION;
}
