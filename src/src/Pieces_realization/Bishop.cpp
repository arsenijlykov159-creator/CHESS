#include "../Pieces_declaration/Bishop.h"
#include "../Board.h"



bool Bishop::isLegalMove(const Board& board, const Position::Coordinates& coordinates) const {
	if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

	auto diffX{ coordinates.X - Piece::getCoordinates().X };
	auto diffY{ coordinates.Y - Piece::getCoordinates().Y };

	if (std::abs(diffX) != std::abs(diffY)) return false;
	if (diffX == 0) return false;

	int i{ Piece::getCoordinates().X };
	int i_sign{ diffX >= 0 ? 1 : -1 };
	int j{ Piece::getCoordinates().Y };
	int j_sign{ diffY >= 0 ? 1 : -1 };

	while (std::abs(diffX) > 1) {
		i += i_sign;
		j += j_sign;

		if (board.hasPiece(Position::Coordinates{ i, j })) return false;
		diffX -= i_sign;
	}

	return true;
}