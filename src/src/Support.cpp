#include "Support.h"




namespace Support {

	std::string getMoveFromUser() {
		while (true) {
			std::cout << "Enter a move: ";
			std::string move{};
			std::getline(std::cin >> std::ws, move);

			

			bool success{ std::cin };
			std::cin.clear();

			if (success) return move;
			else std::cerr << "Wrong move!\n";
		}
	}


	Choice getMode() {
		while (true) {
			std::cout << "Choose gamemode: \n";
			std::cout << "1) Against Bot\n2) Play with oneself\n\nChoice (enter only 1 or 2): ";
			
			char choice{};
			std::cin >> choice;

			bool success{ std::cin };
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			if (success && (choice == '1' || choice == '2')) {
				switch (choice) {
				case '1': return Choice::AgainstBot;
				case '2': return Choice::WithOneSelf;
				default: continue;
				}
			}
			else std::cerr << "Enter 1 or 2: ";
		}
	}


}