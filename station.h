#pragma once
#include<fstream>
#include<iostream>
#include<set>
#include<string>
#include<utility>
#include<vector>
using std::string;using std::vector;
using std::pair;using std::ostream;
using std::set;using std::to_string;
using std::ofstream;
#define IMPORTANT_STATION "[!]"
#define NOT_IMPORTANT_STATION ""

class Station {
public:
	Station() :stationKey_(-1), stationName_("") {}
	Station(int key, string name) :stationKey_(key), stationName_(name) {}
	virtual int stationIndicator() const { throw 0; }

	void setStationKey(int key);
	void setStationName(string name);
	void addNewConnection(string lineName, int station);
	//ovde nova komanda za rad sa stanicom

	set<string>& getLineSet();
	string getStationName()const;
	virtual string getIndicator()const;
	int getStationKey()const;
	vector<pair<string, int>>& getConnectedStations();

	bool operator<(const Station& oth) {
		return stationKey_<oth.stationKey_;
	}
	friend ofstream& operator<<(ofstream& os,const Station& st);
protected:
	int stationKey_;
	string stationName_;
	vector<pair<string, int>> connectedStations_;
	set<string> duplicateLineControlor_;
};


class ImportantStation:public Station {
public:
	ImportantStation(int key, string name) :Station(key,name),informations_("") {}
	int stationIndicator()const override { return stationKey_; }
	string getIndicator()const override;
private:
	string informations_;
};