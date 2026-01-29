#pragma once
#include"station.h"
#include<map>
using std::map;

class StationBase {
public:
	StationBase() = default;
	virtual ~StationBase();
	StationBase(string filepath) { loadStationsFromFile(filepath); }

	void loadStationsFromFile(string filepath);
	//ovde nova komanda za rad sa bazom stanica

	map<int, Station*>& getStationBase();
	vector<int>&getImportantStation();

	friend ofstream& operator<<(ofstream& os,const StationBase& oth);
private:
	void addStation(int stationKey, string stationName,string indicator);
	map<int, Station*> stations_;
	vector<int>importantStationKeys_;
};