#pragma once
#include<exception>
using std::exception;

class NoStationFile :public exception {
public:
	NoStationFile() : exception("Fajl sa stanicama nije pronadjen!") {}


};
class NoLineFile :public exception {
public:
	NoLineFile() : exception("Fajl sa linijama nije pronadjen!") {}
};
