#include <iostream>
#include <sstream>
#include "Position.h"
#include "Support.h"
#include "Knight.h"
#include "Board.h"






//std::ostream& operator<<(std::ostream& out, const Position::Move& pair) {
//	out << pair.first << '\n' << pair.second;
//
//	return out;
//}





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

	//std::cout << "\033[107m__\033[0m\n";

	//std::stringstream sstr{"e2e4 e7e6 d2d4 d8e7 d4d5 h7h6 d5e6 e7e6 e4e5 f7f5 e5f6"};

	Board board{};

	board.setByDefault();

	board.draw();

	while (true) {
		std::cout << "\n\n";

		std::string current_move{ Support::getMoveFromUser() };

		auto result{ Position::fromNotation(current_move) };

		if (!result && result.error() == Position::CoordinateError::NotACoordinate) {
			std::cout << "NotACoordinate\n";
			continue;
		}
		else if (!result && result.error() == Position::CoordinateError::UndefinedError) {
			std::cout << "UndefinedError\n";
			continue;
		}

		Position::Move move{ result.value() };

		std::cout << move << '\n';

		//std::cout << board.str(board.isInSameEmptyLineWithKing(move.from)) << '\n';

		if (!board.makeMove(move)) std::cout << "Ups!\n";

		board.draw();

		//std::cout << move.from << '\n';

		//std::cout << std::boolalpha << board.getPiecePtr(move.to)->hasMoved() << '\n';

		

	}

	


	return 0;
}