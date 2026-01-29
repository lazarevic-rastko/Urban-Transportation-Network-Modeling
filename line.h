#pragma once
#include<iostream>
#include<set>
#include<string>
#include<sstream>
#include<vector>
using std::set;using std::string;
using std::vector;using std::ostream;
using std::ofstream;

class Line {
public:
	Line() :lineName_("") {}
	Line(string line);

	void setInformations(string line);
	void addLine(string con);

	string getLineName()const;
	vector<int>& getLineStations();
	vector<string>& getConnectedLines();

	friend ofstream& operator << (ofstream& os,const Line& line);
	bool  operator<(const Line& oth) {
		return lineName_ < oth.lineName_;
	}
private:
	string lineName_;
	vector<int> lineStations_;//stanice koje pripadaju datoj liniji
	vector<string> connectedLines_;//linije koje su povezane sa datom linijom
};