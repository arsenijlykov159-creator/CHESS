#if !defined(QUEEN_H)
#define QUEEN_H

#include "Piece.h"
#include "Board.h"
#include <cmath>



class Queen final : public Piece {
public:

	Queen(Position pos, Color color) : Piece(pos, color) {}

	~Queen() override = default;

	std::string_view getType() const override { return strType(PieceType::queen); }

	bool isLegalMove(const Board& board, const Position::Coordinates& coordinates) const override {
		if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

		auto diffX{ coordinates.first - Piece::getCoordinates().first };
		auto diffY{ coordinates.second - Piece::getCoordinates().second };

		if (diffX == 0 && diffY == 0) return false;
		if (diffX != 0 && diffY != 0 && std::abs(diffX) != std::abs(diffY)) return false;

		int i{ Piece::getCoordinates().first };
		int j{ Piece::getCoordinates().second };
		int i_sign{ diffX >= 0 ? (diffX == 0 ? 0 : 1) : -1 };
		int j_sign{ diffY >= 0 ? (diffY == 0 ? 0 : 1) : -1 };

		int diff{ diffY == 0 ? diffX : diffY };
		int sign{ diff == diffX ? i_sign : j_sign };

		while (std::abs(diff) > 1) {
			i += i_sign;
			j += j_sign;

			if (board.hasPiece(Position::Coordinates{ i, j })) return false;
			diff -= sign;
		}

		return true;
	}

};





#endif // QUEEN_H