#include <iostream>
#include <sstream>
#include "Position.h"
#include "Support.h"
#include "Knight.h"
#include "Board.h"






std::ostream& operator<<(std::ostream& out, const Position::Move& pair) {
	out << pair.first << '\n' << pair.second;

	return out;
}





int main() {

	//while (true) {
	//	std::string current_move{ Support::getMoveFromUser() };

	//	auto result{ Position::fromNotation(current_move) };

	//	if (!result && result.error() == Position::CoordinateError::NotACoordinate) {
	//		std::cout << "NotACoordinate\n"; 
	//		continue;
	//	}
	//	else if (!result && result.error() == Position::CoordinateError::UndefinedError) {
	//		std::cout << "UndefinedError\n"; 
	//		continue;
	//	}

	//	std::cout << result.value() << '\n';
	//	
	//	Position pos{ result.value().first };
	//	std::cout << pos << '\n';

	//	Position::Coordinates coordinates{ result.value().second };

	//	auto res{ pos.toNotation(coordinates) };

	//	if (!res) std::cout << "Error!\n";
	//	else std::cout << res.value() << '\n';
	//}

	Board board{};

	while (true) {
		Knight knight{ Position{ std::pair{ 4, 4 } }, Piece::Color::black };

		std::cout << knight.coord() << '\n';

		std::cout << "Enter a coordinate: ";

		int a{};
		int b{};
		std::cin >> a >> b;

		std::cout << knight.isLegalMove(board, Position::Coordinates{ a, b }) << '\n';
	}


	return 0;
}