#include "graph_system.h"
#include<exception>
#include<fstream>
#include<iostream>
#include<vector>
using namespace std;

void TransitNetworkGraph::loadStations(string filepath){
	//ucitavanje baze stanice na osnovu fajla, poziva funkciju iz lines
	stations_.loadStationsFromFile(filepath);
}

void TransitNetworkGraph::loadLines(string filepath){
	//ucitava linije, iz datog fajla
	lines_.loadLinesFromFile(filepath);
}

void TransitNetworkGraph::showStation(){
	//funkcija koja prikazuje stanicu
	try {
		string tmpIn;
		cout << "Unesite sifru trazenog stajalista: ";
		getline(cin,tmpIn);
		int stationKey=stoi(tmpIn);

		//uzimanje referenci mape linija i stanica
		auto& stationsMap = stations_.getStationBase();
		auto& lineMap = lines_.getLineBase();

		ofstream stationFileOutput;
		set<int> setToWrite;
		auto stationToFound = stationsMap.at(stationKey);

		string fileName = "stajaliste_" + to_string(stationKey) + ".txt";
		stationFileOutput.open(fileName);

		if (!stationFileOutput.is_open()) { cout << "GRESKA pri upisu - Izlazni fajl nije propisano otvoren!"<<endl;return; }

		//formatiranje izlaznog fajla
		stationFileOutput << *stationToFound << "{! ";
		for (auto& it : stationToFound->getConnectedStations()) {
			auto tmp = stationsMap.at(it.second);
			try {
				setToWrite.insert(tmp->stationIndicator());
			}
			catch (int) {}
		}
		for (auto& i : setToWrite)stationFileOutput << i << " ";

		stationFileOutput << "!}"<<endl;
		cout << "Izgenerisan fajl informacija za stajaliste " <<stationKey<<" " << fileName << "." << endl;
	}
	catch (out_of_range& e) { cout << "Trazeno stajaliste ne postoji u sistemu!" << endl; }
	return;
}

void TransitNetworkGraph::showLine() {
	//funkcija koja prikazuje liniju prema sifri linije
	try {
		auto& stationsMap = stations_.getStationBase();
		auto& lineMap = lines_.getLineBase();

		string lineName;
		cout << "Unesite ime trazene linije: ";
		getline(cin, lineName);
		auto& foundLine = lineMap.at(lineName);

		ofstream lineFileOutput;
		string fileName = "linija_" + lineName + ".txt";
		lineFileOutput.open(fileName);
		if (!lineFileOutput.is_open()) { cout << "GRESKA pri upisu - Fajl nije propisano otvoren!" << endl; return; }

		auto firistStation = foundLine->getLineStations().begin();
		auto lastStation = --foundLine->getLineStations().end();

		//na dole krece formatiranje ispisa
		lineFileOutput << foundLine->getLineName() << " ";
		lineFileOutput << stationsMap.at(*firistStation)->getStationName() << "->";
		lineFileOutput << stationsMap.at(*lastStation)->getStationName() << endl;

		for (auto& it : foundLine->getLineStations()) {
			lineFileOutput << it << " " << stationsMap.at(it)->getStationName() << " ";
			lineFileOutput << stationsMap.at(it)->getIndicator() << endl;
		}
		cout << "Izgenerisan fajl informacija za liniju " << lineName << " " << fileName << "." << endl;
	}
	catch (out_of_range& e) { std::cout << "Trazena linija ne postoji u sistemu!" << endl;}
}

void TransitNetworkGraph::deleteStation(int name){
	auto tmp=stations_.getStationBase().at(name);
	stations_.getStationBase().erase(name);
	for (auto it = lines_.getLineBase().begin();it != lines_.getLineBase().end();++it) {
		for (auto jt = it->second->getLineStations().begin();jt != it->second->getLineStations().end();) {
			cout << "Uradio" << endl;
			if (*jt == name) { jt=it->second->getLineStations().erase(jt); }
			jt++;
		}
	}
	delete tmp;
	cout << "Uradio"<<endl;
	createGraph();
}

Lines& TransitNetworkGraph::getLinesFromGraph(){
	return lines_;
}

StationBase& TransitNetworkGraph::getStationsFromGraph(){
	return stations_;
}

void TransitNetworkGraph::createGraphs(){
	createGraph();
	createLineGraph();
	cout << "Sistem je ucitan i spreman za rad!"<<endl;
}

void TransitNetworkGraph::createGraph(){
	auto& stationsMap = stations_.getStationBase();
	//prvo brisemo stare konekcije
	for (auto& it : stationsMap) {
		cout << it.first << endl;
		it.second->getConnectedStations().clear();
	}
	//zatim formiramo novi graf, spajamo stanice
	for (auto& line : lines_.getLineBase()) {
		string lineName = line.first;
		
		auto begin = line.second->getLineStations().begin();
		auto end= line.second->getLineStations().end();
		cout << "uradio1" << endl;
		for (auto it = begin;it != end;it++) {
			auto curr = stationsMap.at(*it);
			int currStat = *it;
			++it;
			if (it != end) { 
				curr->addNewConnection(lineName, *it);
				auto next = stationsMap.at(*it);
				next->addNewConnection(lineName, currStat);
			}
			--it;
		}
	}
}

void TransitNetworkGraph::createLineGraph(){
	//prvo ocistimo postojece konekcije izmedju linija
	for (auto& it : lines_.getLineBase()) {
		it.second->getConnectedLines().clear();
	}
	//pa kreiramo nove, tj. graf linija
	for (auto& it : lines_.getLineBase()) {
		for (auto& jt : lines_.getLineBase()) {
			bool connected = false;
			for (auto& c : it.second->getLineStations()) {
				for (auto& k : jt.second->getLineStations()) {
					if (c == k) { connected = true; break; }
				}
				if (connected)break;
			}
			if (connected) {
				it.second->addLine(jt.first);
			}
		}
	}
}

ofstream& operator<<(ofstream& os, const TransitNetworkGraph& oth){
	os << oth.lines_ << oth.stations_;
	return os;
}
