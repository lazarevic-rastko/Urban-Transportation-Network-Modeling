#pragma once
#include"line.h"
#include<map>
using std::map;

class Lines {
public:
	Lines()=default;
	~Lines();
	Lines(string filepath) { loadLinesFromFile(filepath); }

	void loadLinesFromFile(string filepath);
	//nova komanda za rad sa bazom linija

	map<string, Line*>& getLineBase();
	friend ofstream& operator<<(ofstream& os,const Lines& oth);
private:
	map<string, Line*> lines_;
};