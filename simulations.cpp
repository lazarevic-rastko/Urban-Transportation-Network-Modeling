#include "simulations.h"
#include<algorithm>
#include<exception>
#include<list>
#include<queue>
#include<sstream>
#include <unordered_map>
using namespace std;

void SimulationOne::startSimulation(int start, int end){
	startPos_ = start;endPos_ = end;
	if (start == end) { std::cout << "Na datoj ste stanici.\n"; return; }

	bool found = false;
	try {
		auto a=simulationsStations_.at(start);//test pristutnosti stajalista
		auto b=simulationsStations_.at(end);

		unordered_map<Triple, Triple, TripleHasher>savingStructure;//struktura za cuvanje
		queue<Triple> searchQueue; //red za rad sa stanicama
		set<pair<string, int>> visited;//indikator posecenosti prilikom pretrage

		//obrada prve stanice,ubacivanjem u odg. strukture
		Triple startSt(start, NO_PERV_ST, NO_PERV_LN);//kreiramo pocetnu stanicu
		for (auto& it : simulationsStations_.at(startSt.currStation)->getLineSet()) {
			visited.insert({ it,startSt.currStation });
		}
		searchQueue.push(startSt);
		savingStructure[startSt] = startSt;

		Triple curr;
		while (!searchQueue.empty()) {
			curr = searchQueue.front();
			if (curr.currStation == end) { found = true;break; }
			searchQueue.pop();

			for (auto& it : simulationsStations_.at(curr.currStation)->getConnectedStations()) {
				if (visited.insert(it).second) {
					Triple tmp(it.second, curr.currStation, it.first);
					for (auto& jt : simulationsStations_.at(tmp.currStation)->getLineSet()) {
						visited.insert({ jt,tmp.currStation });
					}
					//mapiranje trenutni-prethodni
					searchQueue.push(tmp);
					savingStructure[tmp] = curr;
				}
			}
		}
		if (!found) { cout << "Put nije pronadjen!" << endl;return; }

		//prepakivanje strukture koja je cuvala u vektor za ispis
		toFileWrite_.push_back(curr);
		while (true) {
			auto tmp = savingStructure.at(curr);
			if (tmp.conectionLine == NO_PERV_LN)break;
			toFileWrite_.push_back(tmp);
			curr = tmp;
		}
		writeInFile();
	}
	catch (const std::out_of_range& e) { cout << "Unos stajalista nije ispravan! - proverite: " << "start: " << start << ", end: " << end << endl;throw; }
	return;
}

void SimulationTwo::startSimulation(int start, int end){
	startPos_ = start;endPos_ = end;
	if (start == end) { std::cout << "Na datoj ste stanici.\n"; return; }
	try {

		auto a=simulationsStations_.at(start);//samo provera da li postoje stanice
		auto b=simulationsStations_.at(end);

		vector<string> linesPath, tmpVec;
		ofstream shoortPath;
		string shoortPathFinal = "";
		string fileName = "putanja_" + to_string(start) + "_" + to_string(end) + "_kratka" + ".txt";
		size_t size = 10000;

		//bfs pretraga za linije iz pocetnog stajalista
		auto& startNode = simulationsStations_.at(start);
		for (auto& lines : startNode->getLineSet()) {
			tmpVec = startBfs(lines, end);
			if (tmpVec.size() == 1) { linesPath = tmpVec;break; }
			else if (tmpVec.size() == 0) { if(linesPath.size()==0)linesPath = tmpVec;}
			else if (tmpVec.size() <= size) { linesPath = tmpVec;size = tmpVec.size(); }
		}
		if (linesPath.size() == 0) { cout << "Put nije pronadjen!" << endl;return; }

		//pretraga stajalista prema datom izboru poveznih stajalista
		string startInd = "";
		int tmp = start;
		for (int i = 0;i < linesPath.size();i++) {
			shoortPathFinal+= startInd + "->" + linesPath[i] +"\n";
			string nextSt = (i + 1 >= linesPath.size()) ? "nothing" : linesPath[i + 1];
			tmp = createSequence(shoortPathFinal, tmp, end, linesPath[i], nextSt);
			startInd = linesPath[i];
		}
		//upis u fajl
		shoortPath.open(fileName);
		shoortPath << shoortPathFinal;
		cout << "Izgenerisan fajl putanje kretanja " << fileName << "." << endl;
	}
	catch (const std::out_of_range& e) { cout << "Unos stajalista nije ispravan! - proverite: " << "start: "<<start<<", end: "<<end << endl; }
	return;
}

void SimulationThree::startSimulation(int start, int end) {
	try {
		startPos_ = start;endPos_ = end;
		auto a = simulationsStations_.at(start);//provera prisutnosti u grafu stajalista
		auto b = simulationsStations_.at(end);

		vector<string> linesPath, tmpVec;
		ofstream shoortPath;stringstream edit;
		string shoortPathFinal = "";
		size_t size = 10000;

		string fileName = "putanja_" + to_string(start) + "_" + to_string(end)+"_bitna_stajalista" + ".txt";
		shoortPath.open(fileName);

		//nalazenje svih bitnih stajalista i ciljnog stajalista
		auto startNode = simulationsStations_.at(start);
		for (auto it : graph_.getStationsFromGraph().getImportantStation()) {
			important_.push_back(it);
		}
		string startInd = "";
		important_.push_back(end);
		int i = 0;
		//proveravamo za sva bitna stajalista
		for (auto& it : important_) {
			i++;//indikator duzine
			if (visited_.find(it) != visited_.end())continue;
			//BFS za graf linija
			for (auto lines : startNode->getLineSet()) {
				tmpVec = startBfs(lines, it);
				if (tmpVec.size() == 1) { linesPath = tmpVec;break; }
				if (tmpVec.size() <= size) { linesPath = tmpVec;size = tmpVec.size(); }
			}

			int tmp = startNode->getStationKey();
			for (int i = 0;i < linesPath.size();i++) {
				if (startInd == linesPath[i]);
				else {
					//upis prelaska linija
					shoortPathFinal+= startInd + "->" + linesPath[i] + "\n";
				}
				string nextSt = ((i + 1) >= linesPath.size()) ? "nothing" : linesPath[i + 1];
				//kreira sekvencu stanica
				tmp = createSequence(shoortPathFinal, tmp, it, linesPath[i], nextSt);
				startInd = linesPath[i];
			}
			if (tmp == end && i==important_.size()-1)break;//kriticna linija
			//restartovanje resursa, za narednu pretragu
			startNode = simulationsStations_.at(it);
			linesPath.clear();
			tmpVec.clear();
		}
		//upis u fajl
		shoortPath << shoortPathFinal;
		important_.clear();
		cout << "Izgenerisan fajl putanje kretanja " << fileName << "." << endl;
	}
	catch (const out_of_range& e) { cout << "Unos stajalista nije ispravan! - proverite: " << "start: " << start << ", end: " << end << endl; }
	return;
}

void Simulation::writeInFile(){
	//za ispis u fajl prve strategije
	ofstream OutputFile;
	string fileName = "putanja_" + to_string(startPos_) + "_" + to_string(endPos_)+"_normalna" + ".txt";
	OutputFile.open(fileName);

	string helpString = "";
	int newLineIndikator = 0;
	int firstStationIndikator = 1;

	for (auto it = toFileWrite_.rbegin();it != toFileWrite_.rend();++it) {
		if (it->conectionLine != helpString) {
			if (newLineIndikator) { OutputFile << std::endl; }
			OutputFile << helpString<<"->"<< it->conectionLine << std::endl; 
			helpString = it->conectionLine; 
			++newLineIndikator;
		}
		if (firstStationIndikator) { OutputFile << it->pervStation << " ";firstStationIndikator=0 ; }
		OutputFile<<it->currStation<<" ";
	}
	toFileWrite_.clear();
	cout << "Izgenerisan fajl putanje kretanja " << fileName <<"." << endl;
}

int Simulation::createSequence(string& ofs,int start,int end, string currLine,string nextLine){
	auto& stations = simulationsLines_.at(currLine)->getLineStations();
	int pos=0;
	string format = "";
	//pozicionoranje u stanicama date linije
	for (int i = 0;i < stations.size();i++) {
		if (stations[i] == start) {
			pos = i;
			break;
		}
	}

	//pretraga u levo
	for (int i = pos;i >= 0;i--) {
		if (stations[i] != endPos_) {
			auto it = find(important_.begin(), important_.end(), stations[i]);
			if (it != important_.end())visited_.insert(stations[i]);
		}
		format += to_string(stations[i])+" ";
		//nalazenje prve stanice koja sadrzi naredno stajaliste, ili da smo dosli do krajnje
		if (simulationsStations_.at(stations[i])->getLineSet().find(nextLine) != simulationsStations_.at(stations[i])->getLineSet().end() || stations[i] == end) {
			//uslov za formatiranje reda u fajlu bitnih stajalista
			if (ofs.substr(ofs.size() - to_string(start).size() - 2, to_string(start).size()) == to_string(start))ofs = ofs.substr(0, ofs.size() - to_string(start).size() - 2);
			ofs += format+"\n";
			return stations[i];
		}
	}

	visited_.clear();
	format = "";
	//pretraga u desno
	for (int i = pos;i<stations.size();i++) {
		if (stations[i] != endPos_) {
			auto it = find(important_.begin(), important_.end(), stations[i]);
			if (it != important_.end())visited_.insert(stations[i]);
		}
		format += to_string(stations[i]) + " ";
		if (simulationsStations_.at(stations[i])->getLineSet().find(nextLine) != simulationsStations_.at(stations[i])->getLineSet().end() || stations[i] == end) {
			if (ofs.substr(ofs.size()- to_string(start).size()-2, to_string(start).size())==to_string(start))ofs=ofs.substr(0,ofs.size()- to_string(start).size()-2);
			ofs += format + "\n";
			return stations[i];
		}
	}

	//nikad nece vratiti nulu, to obezbedjuje cinjenica povezanosti grafova linija
	return 0;
}

vector<string> Simulation::startBfs(string line,int end){
	//funkcija koja radi Bfs za graf linije
	//vraca vektor putanje linija
	set<string> visited;
	queue<string> searchQueue;
	map<string, string>savingStructure;
	bool found = false;
	simulationsLines_.at(line)->getConnectedLines();

	searchQueue.push(line);
	visited.insert(line);
	savingStructure[line] ="START";
	string curr;
	while (!searchQueue.empty()) {

		curr = searchQueue.front();
	
		for (auto& it : simulationsLines_.at(curr)->getLineStations()) {
			if (it == end) { found = true; break; }
		}
		if (found)break;

		searchQueue.pop();

		for (auto& it : simulationsLines_.at(line)->getConnectedLines()) {
			if (visited.insert(it).second) { 
				searchQueue.push(it);
				savingStructure[it] =curr ;
			}
		}

	}
	vector<string> ret;
	//ovde se mozda bude trebalo pobrisati ovaj ispis
	if (!found) { cout << "Put nije pronadjen!";return ret; }
	ret.push_back(curr);
	while (true) {
		if (savingStructure[curr] == "START")break;
		auto tmp = savingStructure[curr];
		ret.push_back(tmp);
		curr = tmp;
	}
	reverse(ret.begin(), ret.end());
	return ret;
}

