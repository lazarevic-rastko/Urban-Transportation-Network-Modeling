#pragma once
#include<list>
#include"graph_system.h"

#define NO_INFO 0
#define NO_PERV_ST -1
#define NO_PERV_LN "START"
using std::list;using std::hash;
using std::size_t;using std::string;

class Simulation {
public:
	virtual ~Simulation() = default;
	Simulation(TransitNetworkGraph& g) :graph_(g),simulationsLines_(g.getLinesFromGraph().getLineBase()),simulationsStations_(g.getStationsFromGraph().getStationBase()){}
	virtual void startSimulation(int start, int end) = 0;
	int createSequence(string& ofs, int start, int end, string line, string nextLine);
protected:
	void writeInFile();
	struct Triple {
		Triple(int curr= NO_INFO,int perv= NO_PERV_ST, string l="") :currStation(curr), pervStation(perv), conectionLine(l) {}

		int currStation;
		int pervStation;
		string conectionLine;
		bool operator == (const Triple& oth) const{ return currStation == oth.currStation && pervStation==oth.pervStation && conectionLine==oth.conectionLine ; }
	};
	struct TripleHasher {
		size_t operator()(const Triple& triple) const {
			size_t hash1 = hash<int>()(triple.currStation);
			size_t hash2 = hash<int>()(triple.pervStation);
			size_t hash3 = hash<string>()(triple.conectionLine);
			return hash1 ^ (hash2 << 1) ^ (hash3 << 2);
		}
	};
	TransitNetworkGraph& graph_;
	vector<string>startBfs(string line,int end);

	map<string, Line*>& simulationsLines_;//referenca na mapu linija
	map<int, Station*>& simulationsStations_;//referenca na mapu stanica

	vector<Triple> toFileWrite_;//pomoc za prvu simulaciju

	list<int>important_;//pomoc za drugu simulaciju, bitna stajalista i poslednje 
	set<int> visited_;// posecene stanice

	int startPos_=0;
	int endPos_=0;
};

class SimulationOne :public Simulation {
public:
	SimulationOne(TransitNetworkGraph& g) :Simulation(g) {}
	virtual void startSimulation(int start, int end)override;
};

class SimulationTwo :public Simulation {
public:
	SimulationTwo(TransitNetworkGraph& g) :Simulation(g) {}
	virtual void startSimulation(int start, int end)override;

};

class SimulationThree : public Simulation {
public:
	SimulationThree(TransitNetworkGraph& g) :Simulation(g) {}
	virtual void startSimulation(int start, int end)override;
};

//class SimulationFour: public Simulation{};.... voditi racuna o polimorfizmu