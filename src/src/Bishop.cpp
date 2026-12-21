#include "Bishop.h"
#include "Board.h"



bool Bishop::isLegalMove(const Board& board, const Position::Coordinates& coordinates) const {
	if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

	auto diffX{ coordinates.first - Piece::getCoordinates().first };
	auto diffY{ coordinates.second - Piece::getCoordinates().second };

	if (std::abs(diffX) != std::abs(diffY)) return false;
	if (diffX == 0) return false;

	int i{ Piece::getCoordinates().first };
	int i_sign{ diffX >= 0 ? 1 : -1 };
	int j{ Piece::getCoordinates().second };
	int j_sign{ diffY >= 0 ? 1 : -1 };

	while (std::abs(diffX) > 1) {
		i += i_sign;
		j += j_sign;

		if (board.hasPiece(Position::Coordinates{ i, j })) return false;
		diffX -= i_sign;
	}

	return true;
}