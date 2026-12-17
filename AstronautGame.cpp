#include "AstronautGame.h"
#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <random>
#include "puzzles.h"
#include <limits>
#include "clrscr.hpp"

using namespace std;

struct Astronaut {
	string name;
	//мб добавлю профессию но пока хз
	int health;
	int food;
	int drink;
};

vector <Astronaut> firstCrew = {
	{"Alex", 100, 100, 100},
	{"Harvey", 100, 100, 100},
	{"Janet", 100, 100, 100},
	{"Roberta", 100, 100, 100}
};
int getRandom(int casse) {
	static random_device rd;
	static mt19937 gen(rd());
	switch (casse) {
		case 0:
			return uniform_int_distribution<>(0, 224)(gen);
		case 1:
			return uniform_int_distribution<>(0, 20)(gen);
		case 2:
			return uniform_int_distribution<>(15, 30)(gen);
		case 3:
			return uniform_int_distribution<>(20, 40)(gen);
		default:
			return -1;
	}
}
int gen_health = 100;
int gas = 100;
int supplies = 100;
int kd = 0;
int oxy = 100;
string commands = "List of available commands: \
	\nstatus - check the crew and equipment indicators. \
	\nmap - draw the station map. \
	\nwait - skip one day. \
	\nfeed <name> - feed this astronaut' \
	\ndrink <name> - give water to this astronaut. \
	\nfix generator - start repairing the generator. \
	\nsupply - replenish the station’s supplies.";
int day_count = 1;
int actions = 0;
char map[17][96] = {
"........................................................................................",
"............... O .................... O ................. O .........................",
"........................................................................................",
".....................############################################################.......",
".....................#       GENERATOR       #       CREW       #      SUPPLIES    #.......",
".....................#                     G #                  #                  #.......",
".................O...#                       #        *         #       [S] [S]    #.......",
".....................#                       #                  #       [S] [S]    #.......",
".....................#                       #        *         #                  #.......",
".....................#                       #                  #                  #.......",
".....................#                       #        *         #                  #.......",
".....................#                       #                  #                  #.......",
".....................#                       #        *         #                  #.......",
"............... O ...#                       #                  #                  #.......",
".....................############################################################.......",
"........................................................................................",
"......................... O ......................... O ..............................."
};
bool game_is_running = true;
string command;
string answer;
int cd_gen;
int cd_sup;



int main()
{
	cout << "Enter 'help' to see the list of commands.\n";
	cin.ignore(numeric_limits<streamsize>::max(), '\n'); //хз че это надо чтоб не ломалось на cin
	while (game_is_running) { // основной цикл игры начинается тут
		cout << "\n>";
		getline(cin, command);

		if (command.empty()) {
			continue;
		}

		if (command == "help") {
			cout << commands;
		}

		if (command == "map") {
			for (int i = 0; i < 17; i++) {
				cout << map[i] << '\n';
			}
		}

		if (command == "wait") {
			day_count += 1;
			actions = 4;
			if (gas < 10 && gas != 0) {
				gen_health -= 24;
			}
			else {
				gen_health -= 6;
			}
			if (gen_health < 30) {
				oxy -= 12;
			}
			else if (gen_health == 0) {
				oxy -= 26;
			}
			if (gas != 0) {
				gas -= getRandom(1);
				if (gas < 0) {
					gas = 0;
				}
			}
			if (cd_gen != 0) {
				cd_gen -= 1;
				continue;
			}
			if (cd_sup != 0) {
				cd_sup -= 1;
				continue;
			}
			for (int i = 0; i < firstCrew.size(); i++) {
				if (firstCrew[i].food <= 10 || firstCrew[i].drink <= 40) {
					firstCrew[i].health -= getRandom(1);
				}
				if (oxy <= 50) {
					firstCrew[i].health -= 24;
				}
				if (firstCrew[i].food != 0 || firstCrew[i].drink != 0) {
					firstCrew[i].food -= getRandom(1);
					firstCrew[i].drink -= getRandom(1);
					if (firstCrew[i].food < 0 || firstCrew[i].drink < 0) {
						firstCrew[i].health -= getRandom(2);
						firstCrew[i].food = 0;
						firstCrew[i].drink = 0;
						if (firstCrew[i].health < 0) {
							firstCrew[i].health = 0;
						}
					}
				}
			}
			clrscr(2);
			cout << "You skipped one day.";
			//for (int i = 0; i < firstCrew.size(); i++) {
				// ещё вставить иф на проверку кислорода если он <= 50% то хп уменьшается у всех на 10
			//}
			//стирает всё что в консоли чтоб не засорялось
		}

		if (command == "status") {
			cout << "               DAY " << day_count;
			cout << "\n        >>STATION STATUS<<\n";
			cout << "\nGenerator: " << gen_health << "%";
			cout << "\nSupplies: " << supplies << "%";
			cout << "\nGas: " << gas << "%\n";
			if (kd != 0) {
				cout << "\nДней осталось до того как можно будет починить генератор: " << kd;
				continue;
			}
			cout << "\n         >>CREW STATUS<<\n";
			for (int i = 0; i < firstCrew.size(); i++) {
				cout << "\n   >Astronaut " << firstCrew[i].name;
				cout << "\nHealth: " << firstCrew[i].health;
				cout << "\nFood: " << firstCrew[i].food;
				cout << "\nDrink: " << firstCrew[i].drink;
			}
		}

		//попозже еда и водаsS

		if (command == "fix generator") {
			if (actions != 0) {
				if (cd_gen == 0) {
					int i = getRandom(0);
					cout << '\n' << puzzles[i].question << "\nYour answer: ";
					cin >> answer;
					if (answer == puzzles[i].answer) {
						cd_gen += 1;
						gen_health += 8;
						cout << "Successfully!";
					}
					else if (answer != puzzles[i].answer) {
						cd_gen += 2;
						gen_health -= 3;
						cout << "False";
					}
					actions -= 1;
				}
				else if (cd_gen != 0) {
					cout << "Generator is on cooldown.";
				}
			else if (actions == 0) {
				cout << "\nYou don't have actions for today.";
				}
			}

			if (command == "supply") {
				if (actions != 0) {
					if (cd_sup == 0) {
						int i = getRandom(0);
						cout << '\n' << puzzles[i].question << "\nYour answer: ";
						cin >> answer;
						if (answer == puzzles[i].answer) {
							cd_sup += 1;
							gen_health += 8;
							cout << "Successfully!";
						}
						else if (answer != puzzles[i].answer) {
							cd_sup += 2;
							gen_health -= 3;
							cout << "False";
						}
						actions -= 1;
					}
					else if (cd_sup != 0){
						cout << "Supplies is on cooldown.";
					}
				else if (actions == 0) {
					cout << "\nYou don't have actions for today.";
					}
				}
			else {
				cout << "Please enter correct command.";
				}
			}
		}
	}
}