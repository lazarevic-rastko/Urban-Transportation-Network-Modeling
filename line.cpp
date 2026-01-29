#include "line.h"
#include<string>
#include<exception>
using namespace std;

Line::Line(string line){
	setInformations(line);
}

void Line::setInformations(string line){
	//na osnovu datog reda, cita parametre stanice
	istringstream iss(line);
	getline(iss, lineName_,' ');
	string tmp;
	while (getline(iss, tmp,' ')) {
		lineStations_.push_back(stoi(tmp));
	}
}

string Line::getLineName()const{
	return lineName_;
}

vector<int>& Line::getLineStations() {
	return lineStations_;
}

void Line::addLine(string con){
	connectedLines_.push_back(con);
}

vector<string>& Line::getConnectedLines(){
	return connectedLines_;
}

ofstream& operator<<(ofstream& os, const Line& line){
	os << line.lineName_ << (string)" ";
	//os << line.lineStations_.size();
	for (auto& it : line.lineStations_) {
		os << to_string(it) << (string)" ";
	}
	return os;
}
