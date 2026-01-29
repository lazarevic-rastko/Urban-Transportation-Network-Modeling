#pragma once
#include "lines.h"
#include "stations_data_structure.h"

class TransitNetworkGraph {
public:
	TransitNetworkGraph() = default;
	TransitNetworkGraph(string filepathL, string filepathS) :stations_(filepathS), lines_(filepathL) {
		createGraph();
		createLineGraph();
	}

	void loadStations(string filepath);
	void loadLines(string filepath);

	void showStation();
	void showLine();
	void deleteStation(int name);
	//ovde dodajemo funkciju koja je u direktnoj vezi sa grafom

	Lines& getLinesFromGraph();
	StationBase& getStationsFromGraph();
	void createGraphs();

	friend ofstream& operator<<(ofstream& os, const TransitNetworkGraph& oth);
private:
	void createLineGraph();
	void createGraph();
	StationBase stations_;
	Lines lines_;
};




