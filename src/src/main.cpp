#include <iostream>
#include <sstream>
#include "Position.h"
#include "Support.h"


enum class Pieces {
	unknown, 
	pawn,
	rook,
	knight,
	bishop,
	queen,
	king,
	max_pieces,
};


std::ostream& operator<<(std::ostream& out, const Position::Coordinates& pair) {
	out << pair.first << ' ' << pair.second;

	return out;
}

std::ostream& operator<<(std::ostream& out, const std::pair<Position::Coordinates, Position::Coordinates>& pair) {
	out << pair.first << '\n' << pair.second;

	return out;
}





int main() {

	while (true) {
		std::string current_move{ Support::getMoveFromUser() };

		auto result{ Position::fromNotation(current_move) };

		if (!result && result.error() == Position::CoordinateError::NotACoordinate) std::cout << "NotACoordinate\n";
		else if (!result && result.error() == Position::CoordinateError::UndefinedError) std::cout << "UndefinedError\n";

		std::cout << result.value() << '\n';
		
		Position pos{ result.value().first };
		std::cout << pos << '\n';

		Position::Coordinates coordinates{ result.value().second };

		auto res{ pos.toNotation(coordinates) };

		if (!res) std::cout << "Error!\n";
		else std::cout << res.value() << '\n';
	}



	return 0;
}