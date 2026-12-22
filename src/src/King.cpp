#include "King.h"
#include "Board.h"


bool King::isLegalMove(const Board& board, const Position::Coordinates& coordinates) const {
	if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

	// рокировка - убрать в класс Board
	if (!m_hasMoved && (coordinates == Position::Coordinates{ 2, 0 } || coordinates == Position::Coordinates{ 6, 0 } || coordinates == Position::Coordinates{ 2, 7 } || coordinates == Position::Coordinates{ 6, 7 })) {
		if (Piece::getCoordinates().second != coordinates.second) return false;

		Position::Coordinates temp_pos{};
		if (coordinates.second == 0) temp_pos = (coordinates == Position::Coordinates{ 2, 0 } ? Board::Pieces_position::WHITE_ROOK_QS : Board::Pieces_position::WHITE_ROOK);
		else temp_pos = (coordinates == Position::Coordinates{ 2, 7 } ? Board::Pieces_position::BLACK_ROOK_QS : Board::Pieces_position::BLACK_ROOK);

		auto temp_ptr{ board.getPiecePtr(temp_pos) };
		if (!temp_ptr) return false;

		if (temp_ptr->getColor() != Piece::getColor() || temp_ptr->getType() != Piece::strType(Piece::PieceType::rook)) return false;

		if (temp_ptr->hasMoved()) return false;

		return (!temp_ptr->hasMoved() && temp_ptr->isLegalMove(board, Piece::getCoordinates()));
	}

	auto diffX{ coordinates.first - Piece::getCoordinates().first };
	auto diffY{ coordinates.second - Piece::getCoordinates().second };

	if (diffX == 0 && diffY == 0) return false;

	return (std::abs(diffX) <= 1 && std::abs(diffY) <= 1);
}



