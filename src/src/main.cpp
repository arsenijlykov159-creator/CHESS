#include <iostream>

#include "Position.h"
#include "Support.h"
#include "Board.h"
#include "Render/ChessBoardRenderer.h"





int main() {

	Board board{};
	board.setByDefault();

	CBRenderer CB_renderer{ board.get() };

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

		auto after_move{ board.makeMove(move) };
		if (!after_move) {
			std::cout << "Ups!\n";
			continue;
		}

		CB_renderer.print();

		switch (after_move.value()) {
		case Board::AfterMove::Check: std::cout << "\nCheck!\n"; break;
		case Board::AfterMove::Mate: std::cout << "\nWIN!!!\n"; break;
		case Board::AfterMove::Stalemate: std::cout << "___Draw___\n"; break;
		}
	}

	return 0;
}