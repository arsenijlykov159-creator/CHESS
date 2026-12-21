#include "Pawn.h"
#include "Board.h"




bool Pawn::isLegalMove(const Board& board, const Position::Coordinates& coordinates) const {
	if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

	auto diffX{ coordinates.first - Piece::getCoordinates().first };
	auto diffY{ coordinates.second - Piece::getCoordinates().second };

	if (diffX != 0 || diffY < 1 || diffY > 2) return false;
	if (diffY == 2 && m_hasMoved) return false;

	int i{ Piece::getCoordinates().first };
	int j{ Piece::getCoordinates().second };
	int sign_j{ diffY >= 0 ? 1 : -1 };

	if (board.hasPiece(Position::Coordinates{ i, j += sign_j })) return false;
	if (diffY == 2 && board.hasPiece(Position::Coordinates{ i, j += sign_j })) return false;

	return true;
}


void Pawn::makeAMove(const Position::Coordinates& new_coordinates) {
	Piece::makeAMove(new_coordinates);

	m_hasMoved = true;
}