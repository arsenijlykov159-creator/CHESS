#include "../Pieces_declaration/Pawn.h"
#include "../Board.h"



// взятие (обычное и на проходе) будем проверять в классе Board, здесь же проверим легальность обычного хода со стороны самой пешки
bool Pawn::isLegalMove(const Board& board, const Position::Coordinates& coordinates) const {
	if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

	auto diffX{ coordinates.X - Piece::getCoordinates().X };
	auto diffY{ coordinates.Y - Piece::getCoordinates().Y };

	auto i{ Piece::getCoordinates().X };
	auto j{ Piece::getCoordinates().Y };

	if ((Piece::color() == Color::white && std::abs(diffX) == 1 && diffY == 1) || (Piece::color() == Color::black && std::abs(diffX) == 1 && diffY == -1)) return true;
	if (diffX != 0) return false;

	if (Piece::color() == Piece::Color::white) {
		if (!(diffY == 1 || diffY == 2)) return false;
		if (board.hasPiece(Position::Coordinates{ i, ++j })) return false;
		if (diffY == 2 && (board.hasPiece(Position::Coordinates{ i, ++j }) || Piece::hasMoved())) return false;
	}
	else {
		if (!(diffY == -1 || diffY == -2)) return false;
		if (board.hasPiece(Position::Coordinates{ i, --j })) return false;
		if (diffY == -2 && (board.hasPiece(Position::Coordinates{ i, --j }) || Piece::hasMoved())) return false;
	}

	return true;
}


//void Pawn::makeAMove(const Position::Coordinates& new_coordinates) {
//	Piece::makeAMove(new_coordinates);
//
//	Piece::set_hasMoved(true);
//}