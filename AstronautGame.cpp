#include "AstronautGame.h"
#include <string>
#include <vector>
#include <sstream>
#include "clrscr.hpp"


using namespace std;

struct Astronaut {
	string name;
	//мб добавлю профессию но пока хз
	int health;
	int food;
	int drink;
};

int main()
{
	vector <Astronaut> firstCrew = {
		{"Alex", 100, 100, 100},
		{"Harvey", 100, 100, 100},
		{"Janet", 100, 100, 100},
		{"Roberta", 100, 100, 100}
	};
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
	char map[9][32] = {
	".........#############.........",
	".........#       *   #.........",
	".........#           #.........",
	"##########  *        ##########",
	"#                 *       SSS #",
	"# G      *                SSS #",
	"###############################",
	"...............................",
	"..............................."
	};
	bool game_is_running = true;
	cout << "Enter 'help' to see the list of commands.\n";
	string command;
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
			for (int i = 0; i < 9; i++) {
				cout << map[i] << '\n';
			}
		}
		
		if (command == "wait") {
			day_count += 1;
			actions = 4;
			if (gas < 10 && gas !=0) {
				gen_health -= 24;
			}
			else {
				gen_health -= 6;
			}
			if (gen_health < 30) {
				oxy -= 12;
			}
			else if (gen_health == 0) {
				cout << "Reserve generator has been turned on. Fix the main generator."; //перефразировать!!! 
				oxy -=26;
			}
			gas -= 23;
			if (kd != 0) {
				kd -= 1;
				continue;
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
			//СТАТУС АСТРОНАВТОВ ПОТОМ ВСТАВИТЬ В ФОР
			//cout << "\n>>" << name; 
			//cout << "\nHealth: " << health << "%";
			//cout << "\nFood: " << food << "%";
			//cout << "\nDrink: " << drink << "%";
			//ПОПРАВИТЬ!!!!!!!!!!!
		}

		//попозже еда и вода
		
		if (command == "fix generator") {
			if (actions != 0) {


				////после попытки(удачной или нет не важно)
				actions -= 1;
			}
			else {
				cout << "\nYou don't have actions for today.";
			}
			//выкидываем головоломку 
			//если головоломка решена верно то gen_health += 15
			//если нет то -= 15 и кд двое суток
		}

		if (command == "supply") {
			if (actions != 0) {


				//после попытки(удачной или нет не важно)
				actions -= 1;
			}
			else {
				cout << "\nYou don't have actions for today.";
			}
			//выкидываем головоломку и т.д
		}
		else {
			cout << "Please enter correct command.";
		}
	}
}
