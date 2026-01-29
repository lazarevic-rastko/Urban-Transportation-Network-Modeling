#include "lines.h"
#include"newExceptions.h"
#include<exception>
#include<fstream>
#include<iostream>
using namespace std;

Lines::~Lines(){
	for (auto& it : lines_) {
		//cout << "Linije su otklonjene iz sistema" << endl;
		delete it.second;
	}
}

void Lines::loadLinesFromFile(string filepath){
	ifstream linesFile;
	string line;
	linesFile.open(filepath);
	//cita liniju po liniju iz fajla i kreira linije u dinamickoj memoriji
	if (!linesFile.is_open()) { throw new NoLineFile(); }
	while (getline(linesFile, line)) {
		Line* tmp = new Line(line);
		lines_[tmp->getLineName()] = tmp;
	}
	linesFile.close();
	cout << "Fajl " << filepath << " je uspesno ucitan!" << endl;

}

map<string, Line*>& Lines::getLineBase(){
	return lines_;
}

ofstream& operator<<(ofstream& os, const Lines& oth){
	for (auto& it : oth.lines_) {
		os << *it.second<<endl;
	}
	return os;
}
