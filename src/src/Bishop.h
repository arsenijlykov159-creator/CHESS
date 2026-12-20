#if !defined(BISHOP_H)
#define BISHOP_H

#include "Piece.h"
#include <cmath>
#include "Board.h"

class Board;


class Bishop final : public Piece {
public:

	Bishop(Position pos, Color color) : Piece(pos, color) {}

	~Bishop() override = default;

	std::string_view getType() const override { return strType(PieceType::bishop); }

	bool isLegalMove(const Board& board, const Position::Coordinates& coordinates) const override {
		if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

		auto diffX{ coordinates.first - Piece::getCoordinates().first };
		auto diffY{ coordinates.second - Piece::getCoordinates().second };

		if (std::abs(diffX) != std::abs(diffY)) return false;
		else if (diffX == 0) return false;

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

};







#endif // BISHOP_H