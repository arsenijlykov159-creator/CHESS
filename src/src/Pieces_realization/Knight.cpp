#include "../Pieces_declaration/Knight.h"
#include "../Board.h"



bool Knight::isLegalMove(const Board&, const Position::Coordinates& coordinates) const {
	if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

	auto diffX{ std::abs(coordinates.X - Piece::getCoordinates().X) };
	auto diffY{ std::abs(coordinates.Y - Piece::getCoordinates().Y) };

	return (diffX == 1 && diffY == 2) || (diffX == 2 && diffY == 1);
}