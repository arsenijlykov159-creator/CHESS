#include <iostream>

#include "Position.h"
#include "Support.h"
#include "Board.h"
#include "Render/ChessBoardRenderer.h"
#include "../src/Bot/Analyzer.h"





int main() {

	std::cout << "Write your move according to the template:\n <letter + number  letter + number>.\n _____Let's start?_____\n\n";

	Support::Choice choice{ Support::getMode() };

	Board board{};
	board.setByDefault();

	CBRenderer CB_renderer{ board.get() };
	CB_renderer.print();

	Analyzer analyzer{};

	bool isStop{ false };

	while (!isStop) {

		Position::Move move{};

		if (choice == Support::Choice::AgainstBot && board.currentColor() == Piece::Color::black) move = analyzer.getBestMove(board, Piece::Color::black, 3);
		else {
			std::cout << '\n';

			std::string current_move{ Support::getMoveFromUser() };

			auto result{ Position::fromNotation(current_move) };

			if (!result && result.error() == Position::CoordinateError::NotACoordinate) {
				std::cout << "That's not a coordinate! Enter the coordinate according to the template: <letter + number  letter + number>.\n";
				continue;
			}
			else if (!result && result.error() == Position::CoordinateError::UndefinedError) {
				std::cout << "Something went wrong!\n";
				continue;
			}

			move = result.value();
		}

		auto after_move{ board.makeMove(move) };
		if (!after_move) {
			std::cout << "Incorrect move for this piece!\n";
			continue;
		}

		CB_renderer.print(board.lastMove());

		

		switch (after_move.value()) {
		case Board::AfterMove::Check: {
			std::cout << "_____" << strColor(board.currentColor()) << " king is under Check!_____\n";
			break;
		}
		case Board::AfterMove::Mate: {
			std::cout << "\n                " << (board.currentColor() == Piece::Color::white ? strColor(Piece::Color::black) : strColor(Piece::Color::white)) << " is WINNER!                \n";
			isStop = true;
			break;
		}
		case Board::AfterMove::Stalemate: {
			std::cout << "\n___Draw___\n";
			isStop = true;
			break;
		}
		}
	}


	return 0;
}