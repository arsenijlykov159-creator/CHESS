#include "../Pieces_declaration/King.h"
#include "../Board.h"


bool King::isLegalMove(const Board& board, const Position::Coordinates& coordinates) const {
	if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

	auto diffX{ coordinates.X - Piece::getCoordinates().X };
	auto diffY{ coordinates.Y - Piece::getCoordinates().Y };

	if (diffX == 0 && diffY == 0) return false;

	return (std::abs(diffX) <= 1 && std::abs(diffY) <= 1);
}



