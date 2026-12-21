#include "Knight.h"
#include "Board.h"



bool Knight::isLegalMove(const Board&, const Position::Coordinates& coordinates) const {
	if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

	auto diffX{ std::abs(coordinates.first - Piece::getCoordinates().first) };
	auto diffY{ std::abs(coordinates.second - Piece::getCoordinates().second) };

	return (diffX == 1 && diffY == 2) || (diffX == 2 && diffY == 1);
}