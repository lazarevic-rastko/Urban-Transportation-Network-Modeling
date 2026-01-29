#include"graph_system.h"
#include "interactiveConsole.h"
#include"newExceptions.h"
#include"simulations.h"

#include<iostream>
#include<string>
using namespace std;

InteractiveConsole::InteractiveConsole(){
	consoleComands_[1] = " Prikaz informacija o stajalistu";
	consoleComands_[2] =" Prikaz informacija o liniji gradskog prevoza";
	consoleComands_[3] = " Pronalazak putanje izmedju dva stajalista";
	consoleComands_[4] = "Obrisite stajaliste: ";
	//NOVA KOMANDA consoleComands_[4]=....
}

InteractiveConsole::~InteractiveConsole(){
	for (auto& it : consoleSimulations_) {
		delete it;
	}
}

void InteractiveConsole::startConsole() {
	//POCETAK RADA SA SISTEMOM
	string indicator;
	cout << "Dobro dosli u simulator mreze gradskog prevoza. Molimo Vas, ODABERITE OPCIJU: " << endl;
	cout << "1. Ucitavanje podataka o mrezi gradskog prevoza" << endl;
	cout << "0. Kraj rada" << endl;
	while (true) {
		getline(cin, indicator);
		if (indicator == "0")return;
		else if (indicator == "1")break;
		else { cout << "Neprihvatljiv unos! Unesite ponovo: "; }
	}

	//UNOS IMENA FAJLA SA STAJALISTIMA
	string filepathLines = "", filepathStations = "";
	bool loading = true;
	while (loading) {
		cout << "Molim Vas, unesite putanju do fajla sa stajalistima ili kliknite ENTER za ucitavanje" << endl;
		cout << "podrazumevanog fajla (ulazi/stajalista.txt): ";
		getline(cin, filepathStations);
		if (filepathStations.size() == 0)filepathStations = "stajalista.txt";
		try { consoleGraph_.loadStations(filepathStations); loading = false; }
		catch (NoStationFile* e) {
			cout << e->what() << endl;
		}
		//UNOS IMENA FAJLA SA LINIJAMA
		loading = true;
		while (loading) {
			cout << "Molimo Vas, unesite putanju do fajla sa linijama gradskog prevoza ili kliknite ENTER za" << endl;
			cout << "ucitavanje podrazumevanog fajla(ulazi / linije.txt) :";
			getline(cin, filepathLines);
			if (filepathLines.size() == 0)filepathLines = "linije.txt";
			try { consoleGraph_.loadLines(filepathLines);loading = false; }
			catch (NoLineFile* e) { cout << e->what() << endl; }
		}

		//KREIRANJE GRAFA
		cout << "Loading..." << endl;
		consoleGraph_.createGraphs();

		//ucitavanje simulacija
		auto tmp1 = new SimulationOne(consoleGraph_);
		auto tmp2 = new SimulationTwo(consoleGraph_);
		auto tmp3 = new SimulationThree(consoleGraph_);
		//auto tmp4= new SimulationFour(consoleGraph_), ako se bude dodavala neka nova simulacija
		consoleSimulations_.push_back(tmp1);
		consoleSimulations_.push_back(tmp2);
		consoleSimulations_.push_back(tmp3);
		cout << "Mreza gradskog prevoza je uspesno ucitana!" << endl;


		while (true) {
			cout << "Odaberite vasu opciju: " << endl;
			//ispis opcija
			cout << "0. Kraj rada" << endl;
			for (auto& it : consoleComands_) {
				cout << it.first << ". " << it.second << endl;
			}
			//unos opcije
			getline(cin, indicator);
			if (indicator == "0")break;
			if (indicator == "1")consoleGraph_.showStation();
			else if (indicator == "2")consoleGraph_.showLine();
			else if (indicator == "3") {
				string start, end;
				cout << "Unesite pocetno stajaliste: ";getline(cin, start);
				cout << "Unesite krajnje stajaliste: ";getline(cin, end);
				try {
					for (auto& it : consoleSimulations_) {
						it->startSimulation(stoi(start), stoi(end));
					}
				}
				catch (const out_of_range& e) {}
			}
			else if (indicator == "4") {
				cout << "Unesite ime stanice koju zelite da obrsite: ";
				string stationName;
				getline(cin, stationName);
				consoleGraph_.deleteStation(stoi(stationName));

			}
			else { cout << "Nevazeca opcija!" << endl; }
		}
		cout << "Rad sa servisom gradskog prevoza je zavrsen!" << endl;
	}
}