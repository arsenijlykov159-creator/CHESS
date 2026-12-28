#include <iostream>

#include "Position.h"
#include "Support.h"
#include "Board.h"
#include "Render/ChessBoardRenderer.h"
#include "../src/Bot/Analyzer.h"





int main() {

	std::cout << "Write your move according to the tamplate:\n <letter + number  letter + number>.\n _____Let's start?_____\n";
	std::string continue_{};
	std::cin >> continue_;

	Board board{};
	board.setByDefault();

	CBRenderer CB_renderer{ board.get() };
	CB_renderer.print();

	Analyzer analyzer{};

	bool isCheckmate{ false };

	while (!isCheckmate) {

		Position::Move move{};

		if (board.currentColor() == Piece::Color::black) move = analyzer.getBestMove(board, board.currentColor(), 3);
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

		CB_renderer.print();

		

		switch (after_move.value()) {
		case Board::AfterMove::Check: {
			std::cout << "_____" << strColor(board.currentColor()) << " king is under Check!_____\n";
			break;
		}
		case Board::AfterMove::Mate: {
			std::cout << "\n                " << (board.currentColor() == Piece::Color::white ? strColor(Piece::Color::black) : strColor(Piece::Color::white)) << " is WINNING!                \n";
			isCheckmate = true;
			break;
		}
		case Board::AfterMove::Stalemate: {
			std::cout << "\n___Draw___\n";
			break;
		}
		}
	}


	return 0;
}