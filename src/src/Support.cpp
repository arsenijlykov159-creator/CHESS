#include "Support.h"




namespace Support {

	void ignoreLine() {
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}


	std::string getMoveFromUser() {
		while (true) {
			std::cout << "Enter a move: ";
			std::string move{};
			std::getline(std::cin >> std::ws, move);

			

			bool success{ std::cin };
			std::cin.clear();
			//ignoreLine();

			if (success) return move;
			else std::cerr << "Wrong move!\n";
		}
	}


}