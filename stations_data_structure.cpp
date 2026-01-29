#include"newExceptions.h"
#include "stations_data_structure.h"

#include<fstream>
#include<iostream>
#include<sstream>
using namespace std;

StationBase::~StationBase(){
	for (auto& it : stations_) {
		//cout << "Stanice su uklonjene iz sistema: " <<it.first<< endl;
		delete it.second;
	}
}

void StationBase::loadStationsFromFile(string filepath){
	//vrsi ucitvanje stanica iz fajla
	ifstream stationsFile;
	int stationKey;
	string stationName = "";
	string stationIndicator = NOT_IMPORTANT_STATION;
	string line;

	stationsFile.open(filepath);
	if (!stationsFile.is_open()) { throw new NoStationFile(); }

	while (getline(stationsFile, line)) {
		if (line.substr(line.size() - 3, 3) == IMPORTANT_STATION) { 
			line = line.substr(0, line.size() - 4);
			stationIndicator = IMPORTANT_STATION;
		}
		string tmp;
		istringstream iss(line);
		getline(iss, tmp, ' ');
		stationKey = stoi(tmp);
		getline(iss,stationName);

		addStation(stationKey, stationName, stationIndicator);
		stationIndicator = NOT_IMPORTANT_STATION;
	}
	cout << "Fajl: " << filepath << " je uspesno ucitan!" << endl;
}

map<int, Station*>& StationBase::getStationBase(){
	return stations_;
}

vector<int>& StationBase::getImportantStation(){
	return importantStationKeys_;
}

void StationBase::addStation(int stationKey, string stationName,string stationIndicator){
	if (stationIndicator == NOT_IMPORTANT_STATION) {
		Station* tmp = new Station(stationKey, stationName);
		stations_[stationKey] = tmp;
	}
	else if(stationIndicator==IMPORTANT_STATION){
		Station* tmp = new ImportantStation(stationKey, stationName);
		stations_[stationKey] = tmp;
		importantStationKeys_.push_back(stationKey);
	}
	else {
		cout << "Fajl nije ispravan!" << endl;
		cout << stationIndicator << " je nevazeci!" << endl;
		return;

	}
}

ofstream& operator<<(ofstream& os, const StationBase& oth){
	for (auto& it : oth.stations_) os << *it.second << endl;
	os << "IMPORTANT STATIONS: ";
	for (auto& it : oth.importantStationKeys_) os<< it << " ";
	os << endl;
	return os;
}
