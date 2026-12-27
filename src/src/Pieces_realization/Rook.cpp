#include "../Pieces_declaration/Rook.h"
#include "../Board.h"



bool Rook::isLegalMove(const Board& board, const Position::Coordinates& coordinates) const {
	if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

	auto diffX{ coordinates.X - Piece::getCoordinates().X };
	auto diffY{ coordinates.Y - Piece::getCoordinates().Y };

	if (diffX == 0 && diffY == 0) return false;
	if (diffX != 0 && diffY != 0) return false;

	int i{ Piece::getCoordinates().X };
	int i_sign{ diffX >= 0 ? (diffX == 0 ? 0 : 1) : -1 };
	int j{ Piece::getCoordinates().Y };
	int j_sign{ diffY >= 0 ? (diffY == 0 ? 0 : 1) : -1 };

	while (std::abs(diffX + diffY) > 1) {
		i += i_sign;
		j += j_sign;

		if (board.hasPiece(Position::Coordinates{ i, j })) return false;
		diffX -= i_sign;
		diffY -= j_sign;
	}

	return true;
}


//void Rook::makeAMove(const Position::Coordinates& new_coordinates) {
//	Piece::makeAMove(new_coordinates);
//
//	Piece::set_hasMoved(true);
//}