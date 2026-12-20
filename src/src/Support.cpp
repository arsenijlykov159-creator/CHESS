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


}