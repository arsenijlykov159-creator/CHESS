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


	int getComplexity() {
		while (true) {
			std::cout << "Choose the difficulty level:\n";
			std::cout << "1) Beginner\n2) Middle\n3) High\n\nChoice (enter only 1, 2 or 3): ";
			int c{};
			std::cin >> c;

			bool success{ std::cin };
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			if (success && (c >= 1) && (c <= 3)) return c;
			else std::cerr << "Choose only 1, 2 or 3!\n";
		}
	}


	bool wannaAgain() {
		while (true) {
			std::cout << "Wanna again?\n";
			std::cout << "1) Yes\n2) No\n\nChoice (enter only 1 or 2): ";
			int c{};
			std::cin >> c;

			bool success{ std::cin };
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			if (success && (c >= 1) && (c <= 3)) return c;
			else std::cerr << "Choose only 1 or 2!\n";
		}
	}


}