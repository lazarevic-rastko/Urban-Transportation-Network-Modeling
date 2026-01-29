#pragma once
#include"graph_system.h"
#include"simulations.h"

class InteractiveConsole {
public:
	InteractiveConsole();
	~InteractiveConsole();
	void startConsole();
private:
	vector<Simulation*> consoleSimulations_;//vektor simulacija, koji koristi polimorfizam
	map<int, string> consoleComands_;//mapa tekstualnih podatak o mogucim komandama 
	TransitNetworkGraph consoleGraph_; //graf za rad sa podacima
};
